#include "media_archive.h"
#include "file_queue.h"

extern "C" char *strcpy(char *dest, const char *src);
extern "C" unsigned strlen(const char *text);
extern "C" int _stricmp(const char *left, const char *right);

ArchiveIndex::ArchiveIndex()
{
    target = 0;
    header = 0;
}

TextureIndex::TextureIndex()
{
    target = 0;
    header = 0;
    next = -1;
}

void MediaDirectory::close()
{
    if (header)
        pool->release(&header);
}

// The texture and general loaders share the directory layout and decoding.
// The initial read covers the directory. Resize can move it.
#define READ_DIRECTORY()                                                 \
    close();                                                             \
    strcpy(filename, path);                                              \
    pool = memory;                                                       \
    pool->allocate(&header, 0x81400);                                     \
    fileQueue.transfer(ReadExisting, filename, &header, 0x81400, 0);       \
    int *p = (int *)header;                                              \
    int bytes = ~p[0] ^ p[6];                                            \
    pool->resize(&header, bytes);                                         \
    p = (int *)header;                                                   \
    int i, key = ~p[0];                                                  \
    for (i = 6; i < bytes / 4; ++i)                                      \
        p[i] ^= key;                                                     \
    p += 6;                                                              \
    bytes = *p++;                                                        \
    count = *p++;                                                        \
    sizes = (unsigned *)p;                                               \
    p += count;                                                          \
    offsets = (unsigned *)p;                                             \
    p += count;                                                          \
    names = (char (*)[44])p;                                             \
    p += count * sizeof(*names) / sizeof(*p);                            \
    dimensions = (unsigned *)p

int ArchiveIndex::loadIndex(const char *path, BlockPool *memory)
{
    READ_DIRECTORY();
    first = 0;
    return 1;
}

int TextureIndex::loadIndex(const char *path, BlockPool *memory)
{
    READ_DIRECTORY();
    return 1;
}

int MediaDirectory::find(const char *name)
{
    int length = strlen(name);
    int i, stored, skip;
    for (i = 0; i < count; ++i) {
        stored = strlen(names[i]);
        if (length < stored) {
            skip = stored - length;
            if (!_stricmp(name, (char *)names + (i * sizeof(*names) + skip)))
                return i;
        } else if (length > stored) {
            skip = length - stored;
            if (!_stricmp(name + skip, names[i]))
                return i;
        } else {
            if (!_stricmp(name, names[i]))
                return i;
        }
    }
    return -1;
}

unsigned MediaDirectory::size(int index)
{
    return sizes[index];
}

unsigned MediaDirectory::offset(int index)
{
    return offsets[index];
}

void MediaDirectory::getDimensions(const char *name, unsigned *width, unsigned *height)
{
    int index = find(name);
    if (index == -1)
        return;
    *width = (unsigned short)(dimensions[index] >> 16);
    *height = (unsigned short)(dimensions[index] & 0xffff);
}

ArchiveIndex::~ArchiveIndex()
{
}
