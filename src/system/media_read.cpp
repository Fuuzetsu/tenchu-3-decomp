#include "file_queue.h"
#include "media_archive.h"

void *MediaArchive::readNow(const char *name, unsigned *outputSize)
{
    return readNow(name, outputSize, 1);
}

void *MediaArchive::readNow(const char *name, unsigned *outputSize, int keep)
{
    int id = find(name);
    unsigned byteCount = size(id);
    unsigned pos = offset(id);
    unsigned *words;
    int k;
    if (outputSize)
        *outputSize = byteCount;
    if (keep) {
        fileQueue.transfer(AllocateReadExisting, path(), &retained, byteCount, pos);
        words = (unsigned *)retained;
        for (k = 0; k < (int)byteCount / 4; ++k)
            words[k] = ~byteCount ^ words[k];
        return retained;
    } else {
        if (buffer)
            resourcePool.release(&buffer);
        fileQueue.transfer(AllocateReadExisting, path(), &buffer, byteCount, pos);
        words = (unsigned *)buffer;
        for (k = 0; k < (int)byteCount / 4; ++k)
            words[k] = ~byteCount ^ words[k];
        return buffer;
    }
}
