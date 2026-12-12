#include "media_archive.h"
#include "file_queue.h"

enum { ChunkLimit = 2 * 1024 * 1024 };

MediaArchive::MediaArchive()
{
    buffer = 0;
    step = 0;
}

int MediaArchive::open(const char *path)
{
    return loadIndex(path, &resourcePool);
}

void *MediaArchive::readEntry(const char *name, unsigned *size)
{
    return pollEntry(name, size, 1);
}

void *MediaArchive::pollEntry(const char *name, unsigned *size, int keep)
{
    int id;
    unsigned length, offset;
    unsigned *data;
    int j;

    switch (step) {
    case 0:
        id = find(name);
        length = this->size(id);
        offset = this->offset(id);
        if (buffer)
            resourcePool.release(&buffer);
        if (keep)
            request = fileQueue.enqueue(AllocateReadExisting, path(), &retained, length, offset);
        else
            request = fileQueue.enqueue(AllocateReadExisting, path(), &buffer, length, offset);
        ++step;
        break;
    case 1:
        transferred = fileQueue.poll(request);
        if (transferred > 0) {
            if (keep)
                data = (unsigned *)retained;
            else
                data = (unsigned *)buffer;
            for (j = 0; j < (int)transferred / 4; ++j)
                data[j] = ~transferred ^ data[j];
            if (size)
                *size = transferred;
            step = 0;
            if (keep)
                return retained;
            return buffer;
        }
    }
    return 0;
}

int MediaArchive::extractFile(const char *name, const char *destination, unsigned offset)
{
    int index;
    unsigned *words;
    int j;
    switch (step) {
    case 0:
        index = find(name);
        if (index == -1)
            return 1;
        total = size(index);
        sourceOffset = this->offset(index);
        outputOffset = offset;
        if (total > ChunkLimit)
            chunkSize = ChunkLimit;
        else
            chunkSize = total;
        processed = 0;
        if (buffer)
            resourcePool.release(&buffer);
        request = fileQueue.enqueue(AllocateReadExisting, path(), &buffer,
                                    chunkSize, sourceOffset + processed);
        ++step;
        // Poll the first read immediately.
    case 1:
        transferred = fileQueue.poll(request);
        if (transferred > 0) {
            words = (unsigned *)buffer;
            for (j = 0; j < (int)transferred / 4; ++j)
                words[j] = ~total ^ words[j];
            request = fileQueue.enqueue(WriteData, destination, &buffer,
                                        chunkSize, outputOffset + processed);
            ++step;
        }
        break;
    case 2:
        transferred = fileQueue.poll(request);
        if (transferred > 0) {
            resourcePool.release(&buffer);
            processed += chunkSize;
            if (total <= processed) {
                step = 0;
                return 1;
            }
            if (total - processed > ChunkLimit)
                chunkSize = ChunkLimit;
            else
                chunkSize = total - processed;
            request = fileQueue.enqueue(AllocateReadExisting, path(), &buffer,
                                        chunkSize, sourceOffset + processed);
            step = 1;
        }
    }
    return 0;
}

MediaArchive::~MediaArchive()
{
}
