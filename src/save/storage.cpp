#include "block_pool.h"
#include "linkage.h"
#include "save_storage.h"
#include "save_task.h"

extern "C" char *strcat(char *out, const char *suffix);
extern "C" char *strcpy(char *out, const char *source);
extern "C" int memcmp(const void *a, const void *b, unsigned length);

DATA_SECTION const unsigned short *saveName = (const unsigned short *)L"Player&Option";
DATA_SECTION const char *saveSuffix = "\\saved game.dat";

int saveExists()
{
    char path[512];
    if (!XCreateSaveGame("U:\\", saveName, OpenExisting, 0, path, sizeof(path)))
        return 1;
    return 0;
}

int availableSaveBlocks(unsigned required)
{
    unsigned long long totalBytes, freeBytes, capacity;
    if (!GetDiskFreeSpaceExA("U:\\", &capacity, &totalBytes, &freeBytes))
        return 0;
    unsigned blocks = (unsigned)(capacity / 16384);
    if (blocks < required)
        return 0 - blocks;
    return blocks;
}

int writeGameSave(SaveData *data)
{
    unsigned operation;
    char path[512];
    if (!XCreateSaveGame("U:\\", saveName, OpenAlways, 0, path, sizeof(path))) {
        strcat(path, saveSuffix);
        int output = CreateFileA(path, 0x40000000, 0, 0, OpenAlways, 0x80, 0);
        if (output == InvalidHandle)
            return 0;
        int token = XCalculateSignatureBegin(0);
        if (token == InvalidHandle) {
            SetEndOfFile(output);
            CloseHandle(output);
            return 0;
        }
        unsigned headerSize = XCalculateSignatureGetSize(0);
        PoolAddress digest;
        resourcePool.allocate(&digest, headerSize);
        unsigned bytesWritten;
        // Reserve the header, then replace it after writing the payload.
        operation = WriteFile(output, digest, headerSize, &bytesWritten, 0);
        if (!operation || headerSize != bytesWritten) {
            resourcePool.release(&digest);
            XCalculateSignatureEnd(token, 0);
            SetEndOfFile(output);
            CloseHandle(output);
            return 0;
        }
        unsigned length = sizeof(SaveData);
        operation = WriteFile(output, data, length, &bytesWritten, 0);
        if (!operation || length != bytesWritten) {
            resourcePool.release(&digest);
            XCalculateSignatureEnd(token, 0);
            SetEndOfFile(output);
            CloseHandle(output);
            return 0;
        }
        operation = XCalculateSignatureUpdate(token, data, length);
        if (operation) {
            resourcePool.release(&digest);
            XCalculateSignatureEnd(token, 0);
            SetEndOfFile(output);
            CloseHandle(output);
            return 0;
        }
        operation = XCalculateSignatureEnd(token, digest);
        if (operation) {
            resourcePool.release(&digest);
            SetEndOfFile(output);
            CloseHandle(output);
            return 0;
        }
        SetEndOfFile(output);
        operation = SetFilePointer(output, 0, 0, FromStart);
        if (operation == -1) {
            resourcePool.release(&digest);
            SetEndOfFile(output);
            CloseHandle(output);
            return 0;
        }
        operation = WriteFile(output, digest, headerSize, &bytesWritten, 0);
        if (!operation || headerSize != bytesWritten) {
            operation = GetLastError();
            resourcePool.release(&digest);
            CloseHandle(output);
            return 0;
        }
        resourcePool.release(&digest);
        CloseHandle(output);
    }
    return 1;
}

int readGameSave(SaveData *data)
{
    unsigned operation;
    char filePath[512], folder[512];
    unsigned fileSize, saveBytes, readSignatureSize, bytesRead;
    int readFile, hashHandle;
    PoolAddress stored, localHashBytes;
    signed char language = data->voiceOption;
    if (!XCreateSaveGame("U:\\", saveName, OpenExisting, 0, filePath, sizeof(filePath))) {
        strcpy(folder, filePath);
        strcat(filePath, saveSuffix);
        readFile = CreateFileA(filePath, ReadAccess, 0, 0, OpenAlways, 0x80, 0);
        if (readFile == InvalidHandle)
            return 0;
        fileSize = GetFileSize(readFile, 0);
        saveBytes = sizeof(SaveData);
        readSignatureSize = XCalculateSignatureGetSize(0);
        // Retail returns here without closing the file on a size mismatch.
        if (fileSize != readSignatureSize + saveBytes)
            return 0;

        resourcePool.allocate(&stored, readSignatureSize);
        operation = ReadFile(readFile, stored, readSignatureSize, &bytesRead, 0);
        if (!operation || readSignatureSize != bytesRead) {
            resourcePool.release(&stored);
            CloseHandle(readFile);
            return 0;
        }
        hashHandle = XCalculateSignatureBegin(0);
        if (hashHandle == InvalidHandle) {
            resourcePool.release(&stored);
            CloseHandle(readFile);
            return 0;
        }
        operation = ReadFile(readFile, data, saveBytes, &bytesRead, 0);
        if (!operation || saveBytes != bytesRead) {
            resourcePool.release(&stored);
            XCalculateSignatureEnd(hashHandle, 0);
            CloseHandle(readFile);
            return 0;
        }
        operation = XCalculateSignatureUpdate(hashHandle, data, bytesRead);
        if (operation) {
            resourcePool.release(&stored);
            XCalculateSignatureEnd(hashHandle, 0);
            CloseHandle(readFile);
            return 0;
        }
        resourcePool.allocate(&localHashBytes, readSignatureSize);
        operation = XCalculateSignatureEnd(hashHandle, localHashBytes);
        if (operation) {
            resourcePool.release(&stored);
            resourcePool.release(&localHashBytes);
            CloseHandle(readFile);
            return 0;
        }
        if (memcmp(stored, localHashBytes, readSignatureSize)) {
            resourcePool.release(&stored);
            resourcePool.release(&localHashBytes);
            CloseHandle(readFile);
            return 0;
        }
        resourcePool.release(&stored);
        resourcePool.release(&localHashBytes);
        CloseHandle(readFile);
    }
    // Voice choice stays local after a successful load.
    data->voiceOption = language;
    return 1;
}
