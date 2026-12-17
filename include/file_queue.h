#pragma once

#include "block_pool.h"

enum FileOperation {
    FileIdle,
    ReadExisting,
    AllocateReadExisting,
    ReadOrCreate,
    AllocateReadOrCreate,
    WriteData,
    FileDone
};

struct FileRequest {
    FileRequest *next;
    int index;
    unsigned offset, size;
    void *data;
    FileOperation operation;
    char path[104];
};

struct FileQueue {
    int file, event, thread;
    int stopping, failed;
    BlockPool *pool;
    FileRequest requests[32];
    FileRequest *head, *tail;

    FileQueue();
    ~FileQueue();
    void init(BlockPool *memory);
    void shutdown();
    int enqueue(FileOperation operation, const char *path, void **buffer, unsigned size, unsigned offset);
    unsigned poll(int index);
    unsigned transfer(FileOperation operation, const char *path, void **buffer, unsigned size, unsigned offset);
    unsigned fileSize(const char *path);
};

extern FileQueue fileQueue;
void showDiscError(int error);
