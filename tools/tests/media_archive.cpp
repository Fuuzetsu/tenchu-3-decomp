// Host checks for the two directory readers and the entry transfer paths.
// Mock the pool and the asynchronous queue. Nothing is written to disk.
#include "media_archive.h"
#include "fixture_queue.h"
#include <cassert>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

TextureIndex::~TextureIndex() {}

FileQueue fileQueue;
BlockPool resourcePool;
static std::vector<unsigned char> directory(0x81400), source, destination;
static unsigned pending, base;
static bool busy;

const char *MediaDirectory::path()
{
    return filename;
}

void BlockPool::allocate(void **handle, unsigned size)
{
    assert(size > 0 && size <= 0x800000);
    *handle = std::malloc(size);
    assert(*handle);
}

void BlockPool::resize(void **handle, unsigned size)
{
    assert(size > 0 && size <= directory.size());
    *handle = std::realloc(*handle, size);
    assert(*handle);
}

void BlockPool::release(void **handle)
{
    std::free(*handle);
    *handle = 0;
}

unsigned FileQueue::transfer(FileOperation op, const char *, void **out,
                             unsigned size, unsigned offset)
{
    if (op == AllocateReadExisting) {
        assert(offset == base && size == source.size());
        resourcePool.allocate(out, size);
        std::memcpy(*out, source.data(), size);
        return size;
    }
    assert(op == ReadExisting && size == directory.size() && offset == 0);
    std::memcpy(*out, directory.data(), size);
    return size;
}

int FileQueue::enqueue(FileOperation op, const char *, void **handle,
                       unsigned size, unsigned offset)
{
    assert(!pending);
    if (op == WriteData) {
        assert(offset == destination.size() && offset + size <= source.size());
        unsigned char *p = (unsigned char *)*handle;
        destination.insert(destination.end(), p, p + size);
    } else {
        assert(op == AllocateReadExisting);
        assert(offset >= base && offset - base + size <= source.size());
        resourcePool.allocate(handle, size);
        std::memcpy(*handle, source.data() + offset - base, size);
    }
    busy = true;
    pending = size;
    return 17;
}

unsigned FileQueue::poll(int index)
{
    assert(index == 17 && pending);
    if (busy) {
        busy = false;
        return 0;
    }
    unsigned size = pending;
    pending = 0;
    return size;
}

int main(int argc, char **argv)
{
    assert(argc == 2);
    int index = std::atoi(argv[1]);
    assert(std::fread(directory.data(), 1, directory.size(), stdin) == directory.size());
    MediaArchive archive;
    TextureIndex textures;
    assert(archive.open("archive"));
    assert(textures.loadIndex("archive", &resourcePool));
    assert(archive.count == textures.count && archive.count > index && index >= 0);
    unsigned bytes = *(unsigned *)((char *)archive.header + 24);
    assert(bytes <= directory.size() && !std::memcmp(archive.header, textures.header, bytes));
    assert(std::fwrite(archive.header, 1, bytes, stdout) == bytes);

    const char *name = archive.names[index];
    assert(archive.find(name) == index);
    char alternate[44];
    std::strcpy(alternate, name);
    for (char *p = alternate; *p; ++p) {
        const unsigned char c = *p;
        *p = std::islower(c) ? std::toupper(c) : std::tolower(c);
    }
    assert(std::strcmp(name, alternate));
    assert(archive.find(alternate) == index && textures.find(alternate) == index);
    source.resize(archive.size(index));
    base = archive.offset(index);
    assert(std::fread(source.data(), 1, source.size(), stdin) == source.size());
    unsigned length = 0;
    void *entry = 0;
    for (int i = 0; !entry && i < 5; ++i)
        entry = archive.readEntry(name, &length);
    assert(entry && length == source.size());
    int done = 0;
    for (int i = 0; !done && i < 32; ++i)
        done = archive.extractFile(name, "output", 0);
    assert(done && destination.size() == length);
    assert(!std::memcmp(entry, destination.data(), length));
    assert(std::fwrite(entry, 1, length, stdout) == length);
    resourcePool.release(&archive.retained);
    entry = archive.readNow(name, nullptr);
    assert(entry && entry == archive.retained && !std::memcmp(entry, destination.data(), length));
    resourcePool.release(&archive.retained);
    for (int pass = 0; pass < 2; ++pass) {
        unsigned copied;
        entry = archive.readNow(name, &copied, 0);
        assert(entry && entry == archive.buffer && copied == length);
        assert(!std::memcmp(entry, destination.data(), copied));
    }
    resourcePool.release(&archive.buffer);
    archive.close();
    textures.close();
}
