#include "file_queue.h"
#include "media_archive.h"
#include "model_frame.h"

ArchiveIndex stageArchive;

int ArchiveIndex::pollRead(const char *name, void **output)
{
    unsigned id = find(name);
    unsigned *words;
    int k;
    if (id == -1) {
        output = 0;
        return 0;
    }
    if (!first) {
        target = output;
        if (id > (unsigned)(count - 1))
            id = count - 1;
        pool->allocate(target, sizes[id]);
        requestIndex = fileQueue.enqueue(ReadExisting, filename, target, sizes[id], offsets[id]);
        first = 1;
    } else {
        if (fileQueue.poll(requestIndex) > 0) {
            words = (unsigned *)*target;
            for (k = 0; k < (int)sizes[id] / 4; ++k)
                words[k] = ~sizes[id] ^ words[k];
            first = 0;
            return 1;
        }
    }
    return 0;
}
