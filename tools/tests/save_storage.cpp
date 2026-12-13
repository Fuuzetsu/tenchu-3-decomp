#include "block_pool.h"
#include "save_storage.h"
#include "save_task.h"
#include <cassert>
#include <cstring>

static_assert(sizeof(SaveData) == 0x434);
static_assert(sizeof(wchar_t) == 2);
static unsigned char disk[2048];
static unsigned size, position, transfer, shortAt, failedAt, errors;
static int openFiles, busy, allocations, blocks, folderError, seekError;
static int beginError, updateError, endError;
static unsigned char scratch[2][16];
BlockPool resourcePool;

void BlockPool::allocate(PoolAddress *p, unsigned n)
{
    assert(n == sizeof(scratch[0]) && allocations < 2);
    *p = scratch[allocations++];
}
void BlockPool::release(PoolAddress *p)
{
    assert(*p && allocations > 0);
    --allocations;
    *p = nullptr;
}

extern "C" unsigned XCreateSaveGame(const char *root, const unsigned short *name, unsigned mode,
                                    unsigned flags, char *path, unsigned n)
{
    assert(!std::strcmp(root, "U:\\") && mode >= OpenExisting && mode <= OpenAlways);
    assert(!flags && n == 512);
    assert(!std::memcmp(name, L"Player&Option", sizeof(L"Player&Option")));
    std::strcpy(path, "memory");
    return folderError;
}
extern "C" int GetDiskFreeSpaceExA(const char *, unsigned long long *available,
                                    unsigned long long *total, unsigned long long *free)
{
    *available = blocks * 16384 + 16383;
    *total = *free = 512 * 16384;
    return blocks >= 0;
}
extern "C" int CreateFileA(const char *path, unsigned access, unsigned, void *, unsigned mode,
                            unsigned flags, int)
{
    assert(!std::strcmp(path, "memory\\saved game.dat"));
    assert(access == ReadAccess || access == 0x40000000);
    assert(mode == OpenAlways && flags == 0x80 && !openFiles);
    position = transfer = 0;
    return ++openFiles;
}
extern "C" int CloseHandle(int file) { assert(file == 1 && openFiles == 1); --openFiles; return 1; }
extern "C" unsigned GetFileSize(int, unsigned *) { return size; }
extern "C" unsigned SetFilePointer(int, int delta, int *, unsigned origin)
{
    assert(!delta && !origin);
    return seekError ? -1u : (position = 0);
}
extern "C" int SetEndOfFile(int) { size = position; return 1; }
extern "C" unsigned GetLastError() { ++errors; return 0; }

static unsigned transferSize(unsigned requested)
{
    ++transfer;
    if (failedAt == transfer)
        return 0;
    return requested - (shortAt == transfer);
}
extern "C" int WriteFile(int, const void *p, unsigned n, unsigned *count, void *)
{
    assert(position + n <= sizeof(disk));
    *count = transferSize(n);
    std::memcpy(disk + position, p, *count);
    position += *count;
    return *count != 0;
}
extern "C" int ReadFile(int, void *p, unsigned n, unsigned *count, void *)
{
    assert(position + n <= size);
    *count = transferSize(n);
    std::memcpy(p, disk + position, *count);
    position += *count;
    return *count != 0;
}

// Opaque test token. The host test checks the game-side calls only.
extern "C" unsigned XCalculateSignatureGetSize(unsigned) { return 16; }
extern "C" int XCalculateSignatureBegin(unsigned)
{
    assert(!busy);
    if (beginError)
        return InvalidHandle;
    return ++busy;
}
extern "C" unsigned XCalculateSignatureUpdate(int, const void *, unsigned length)
{
    assert(busy && length == sizeof(SaveData));
    return updateError;
}
extern "C" unsigned XCalculateSignatureEnd(int, void *out)
{
    assert(busy);
    busy = 0;
    if (out)
        std::memset(out, 27, 16);
    return endError;
}

static void clean() { assert(!allocations && !busy && !openFiles); }

int main()
{
    SaveData saved = {}, loaded = {};
    saved.voiceOption = 1;
    saved.progress.unlocks = 91;
    saved.progress.inventory[1].funds = 300;
    for (blocks = -1; blocks <= 4; ++blocks)
        assert(availableSaveBlocks(3) == (blocks < 0 ? 0 : blocks < 3 ? -blocks : blocks));

    folderError = 1;
    assert(!saveExists() && writeGameSave(&saved) && readGameSave(&loaded) && !size);
    folderError = 0;
    assert(saveExists());
    for (unsigned i = 1; i <= 3; ++i) {
        shortAt = i;
        assert(!writeGameSave(&saved));
        clean();
        shortAt = 0;
        failedAt = i;
        assert(!writeGameSave(&saved));
        clean();
        failedAt = 0;
    }
    assert(errors == 2);
    int *failures[] = {&beginError, &updateError, &endError, &seekError};
    for (int *failure : failures) {
        *failure = 1;
        assert(!writeGameSave(&saved));
        clean();
        *failure = 0;
    }
    assert(writeGameSave(&saved) && size == sizeof(saved) + 16);
    assert(!std::memcmp(&saved, disk + 16, sizeof(saved)));
    clean();

    assert(readGameSave(&loaded) && !loaded.voiceOption && saved.voiceOption);
    assert(loaded.progress.unlocks == 91 && loaded.progress.inventory[1].funds == 300);
    clean();
    for (unsigned i = 1; i <= 2; ++i) {
        shortAt = i;
        assert(!readGameSave(&loaded));
        clean();
        shortAt = 0;
        failedAt = i;
        assert(!readGameSave(&loaded));
        clean();
        failedAt = 0;
    }
    for (int *failure : failures) {
        if (failure == &seekError)
            continue;
        *failure = 1;
        assert(!readGameSave(&loaded));
        clean();
        *failure = 0;
    }
    disk[0] = 0;
    assert(!readGameSave(&loaded));
    clean();
    --size;
    assert(!readGameSave(&loaded) && openFiles == 1 && !allocations);
}
