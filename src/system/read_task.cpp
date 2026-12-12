#include "resource.h"
#include "block_pool.h"
#include "task.h"
#include "linkage.h"

struct FileReadTask : Task {
    short number;
    signed char ready, step;
    int length;
    unsigned char *done;
    void *buffer;
    char path[48];
};

DATA_SECTION int pendingFileReads = 0;

extern "C" char *strcpy(char *dest, const char *src);
void updateFileRead(void *data);

FileReadTask *startFileRead(const char *path, void *buffer, int size, unsigned char *done)
{
    FileReadTask *request;
    ++pendingFileReads;
    *done = 0;
    request = (FileReadTask *)createTask(updateFileRead, 0x1001, sizeof(FileReadTask), "F_Read");
    request->step = 0;
    request->ready = 0;
    request->number = (short)pendingFileReads;
    strcpy(request->path, path);
    request->length = size;
    request->done = done;
    request->buffer = buffer;
    return request;
}

void updateFileRead(void *data)
{
    FileReadTask *request = (FileReadTask *)data;
    switch (request->step) {
    case 0:
        prepareResource(0);
        if (readResourceFile(request->path, request->buffer, request->length, &request->ready) <= 0)
            return;
        ++request->step;
        // fall through
    case 1:
        if (!request->ready)
            return;
        *request->done = 1;
        destroyTask(request);
        --pendingFileReads;
        break;
    }
}

void *allocateFileBuffer(int alignment, unsigned size)
{
    void *buffer;
    resourcePool.allocate(&buffer, size);
    return buffer;
}

void freeFileBuffer(void *buffer)
{
    resourcePool.release(&buffer);
}
