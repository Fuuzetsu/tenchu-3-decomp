#include "file_queue.h"
#include "file_api.h"

FileQueue fileQueue;

FileQueue::FileQueue()
{
    thread = 0;
    failed = 0;
}

FileQueue::~FileQueue()
{
    shutdown();
}

extern "C" char *strcpy(char *dest, const char *src);

enum { SectorBytes = 2048, Read = 0, Write = 1, ReadOnly = 0, ReadWrite = 1 };

int FileQueue::enqueue(FileOperation operation, const char *path, void **buffer,
                       unsigned size, unsigned offset)
{
    int i;
    for (i = 0; i < 32; ++i) {
        if (requests[i].operation == FileIdle)
            break;
    }
    if (failed)
        showDiscError(1);
    if (!head) {
        head = &requests[i];
        head->next = 0;
        tail = head;
    } else {
        tail->next = &requests[i];
        tail = tail->next;
        tail->next = 0;
    }

    if (!size)
        size = fileSize(path);
    if (operation == AllocateReadExisting || operation == AllocateReadOrCreate)
        pool->allocate(buffer, size);
    tail->index = i;
    tail->offset = offset;
    tail->size = size;
    tail->operation = operation;
    strcpy(tail->path, path);
    tail->data = *buffer;
    if (tail == head)
        SetEvent(event);
    return tail->index;
}

unsigned FileQueue::poll(int index)
{
    unsigned size;
    if (failed)
        showDiscError(1);
    if (head->index != index)
        return 0;
    if (head->operation != FileDone)
        return 0;
    size = head->size;
    head->operation = FileIdle;
    head = head->next;
    if (head)
        SetEvent(event);
    return size;
}

unsigned FileQueue::transfer(FileOperation operation, const char *path, void **buffer,
                             unsigned size, unsigned offset)
{
    unsigned count, length, expected;
    int isWriting, file, valid, readWrite;

    if (failed)
        showDiscError(1);
    switch (operation) {
    case ReadExisting:
    case AllocateReadExisting:
        readWrite = ReadOnly;
        isWriting = Read;
        break;
    case ReadOrCreate:
    case AllocateReadOrCreate:
        readWrite = ReadWrite;
        isWriting = Read;
        break;
    case WriteData:
        readWrite = ReadWrite;
        isWriting = Write;
        break;
    }
    switch (readWrite) {
    case ReadOnly:
        file = CreateFileA(path, ReadAccess, ShareRead, 0, OpenExisting, SequentialScan, 0);
        break;
    case ReadWrite:
        file = CreateFileA(path, ReadWriteAccess, ShareAll, 0, OpenAlways, SequentialScan, 0);
        break;
    }
    if (file == InvalidHandle)
        showDiscError(1);
    length = GetFileSize(file, 0);
    if (length == (unsigned)-1)
        showDiscError(1);
    if (!size)
        size = length;
    if (isWriting == Read && offset + size > length)
        expected = length - offset;
    else
        expected = size;

    if (operation == AllocateReadExisting || operation == AllocateReadOrCreate)
        pool->allocate(buffer, size);
    if (isWriting == Write) {
        if (SetFilePointer(file, offset, 0, FromStart) == (unsigned)-1)
            showDiscError(1);
        if (!SetEndOfFile(file))
            showDiscError(1);
    }

    if (SetFilePointer(file, offset, 0, FromStart) == (unsigned)-1)
        showDiscError(1);
    switch (isWriting) {
    case Read:
        valid = ReadFile(file, *buffer, size, &count, 0);
        break;
    case Write:
        valid = WriteFile(file, *buffer, size, &count, 0);
        break;
    }
    if (!valid)
        showDiscError(1);

    // Retry once from the original offset if a whole sector is missing.
    if (expected - count >= SectorBytes) {
        if (SetFilePointer(file, offset, 0, FromStart) == (unsigned)-1)
            showDiscError(1);
        switch (isWriting) {
        case Read:
            valid = ReadFile(file, *buffer, size, &count, 0);
            break;
        case Write:
            valid = WriteFile(file, *buffer, size, &count, 0);
            break;
        }
        if (!valid)
            showDiscError(1);
        if (expected - count >= SectorBytes)
            showDiscError(1);
    }
    if (file != InvalidHandle) {
        CloseHandle(file);
        file = InvalidHandle;
    }
    return size;
}

unsigned FileQueue::fileSize(const char *path)
{
    int stream;
    unsigned length;
    if (failed)
        showDiscError(1);
    stream = CreateFileA(path, ReadAccess, ShareRead, 0, OpenExisting, SequentialScan, 0);
    if (stream == InvalidHandle) {
        showDiscError(1);
        return -1;
    }
    length = GetFileSize(stream, 0);
    if (length == (unsigned)-1) {
        showDiscError(1);
        return -1;
    }
    if (stream != InvalidHandle) {
        CloseHandle(stream);
        stream = InvalidHandle;
    }
    return length;
}

int openQueuedFile(FileQueue *queue, FileRequest *request, int mode);
int transferQueuedFile(FileQueue *queue, FileRequest *request, int direction);

#define CLOSE_IF_OPEN(handle)                 \
    if ((handle) != InvalidHandle) {          \
        CloseHandle(handle);                  \
        (handle) = InvalidHandle;             \
    }

unsigned __stdcall fileWorker(void *data)
{
    FileQueue *queue = (FileQueue *)data;
    while (1) {
        WaitForSingleObject(queue->event, WaitForever);
        if (queue->stopping) {
            for (int i = 0; i < 32; ++i) {
                if (queue->requests[i].operation == AllocateReadExisting ||
                    queue->requests[i].operation == AllocateReadOrCreate)
                    queue->pool->release(&queue->requests[i].data);
            }
            CLOSE_IF_OPEN(queue->file);
            ExitThread(0);
        }
        switch (queue->head->operation) {
        case ReadExisting:
        case AllocateReadExisting:
            openQueuedFile(queue, queue->head, ReadOnly);
            transferQueuedFile(queue, queue->head, Read);
            break;
        case ReadOrCreate:
        case AllocateReadOrCreate:
            openQueuedFile(queue, queue->head, ReadWrite);
            transferQueuedFile(queue, queue->head, Read);
            break;
        case WriteData:
            openQueuedFile(queue, queue->head, ReadWrite);
            transferQueuedFile(queue, queue->head, Write);
            break;
        }
        queue->head->operation = FileDone;
        if (!queue->stopping)
            ResetEvent(queue->event);
    }
}

int openQueuedFile(FileQueue *queue, FileRequest *request, int mode)
{
    if (queue->failed)
        return 0;
    switch (mode) {
    case ReadOnly:
        queue->file = CreateFileA(request->path, ReadAccess, ShareRead, 0, OpenExisting, SequentialScan, 0);
        break;
    case ReadWrite:
        queue->file = CreateFileA(request->path, ReadWriteAccess, ShareAll, 0, OpenAlways, SequentialScan, 0);
        break;
    }
    if (queue->file == InvalidHandle) {
        queue->failed = 1;
        return 0;
    }
    return 1;
}

#define FAIL_TRANSFER()                       \
    {                                         \
        queue->failed = 1;                    \
        CLOSE_IF_OPEN(queue->file)            \
        return 0;                             \
    }

int transferQueuedFile(FileQueue *queue, FileRequest *request, int direction)
{
    unsigned count, length, expected;
    int success;
    if (queue->failed)
        return 0;
    length = GetFileSize(queue->file, 0);
    if (length == (unsigned)-1)
        FAIL_TRANSFER();
    if (direction == Read && request->offset + request->size > length)
        expected = length - request->offset;
    else
        expected = request->size;
    if (direction == Write) {
        if (SetFilePointer(queue->file, request->offset + request->size, 0, FromStart) == (unsigned)-1)
            FAIL_TRANSFER();
        if (!SetEndOfFile(queue->file))
            FAIL_TRANSFER();
    }
    if (SetFilePointer(queue->file, request->offset, 0, FromStart) == (unsigned)-1)
        FAIL_TRANSFER();
    switch (direction) {
    case Read:
        success = ReadFile(queue->file, request->data, request->size, &count, 0);
        break;
    case Write:
        success = WriteFile(queue->file, request->data, request->size, &count, 0);
        break;
    }
    if (!success)
        FAIL_TRANSFER();
    if (expected - count >= SectorBytes) {
        if (SetFilePointer(queue->file, request->offset, 0, FromStart) == (unsigned)-1)
            FAIL_TRANSFER();
        switch (direction) {
        case Read:
            success = ReadFile(queue->file, request->data, request->size, &count, 0);
            break;
        case Write:
            success = WriteFile(queue->file, request->data, request->size, &count, 0);
            break;
        }
        if (!success)
            FAIL_TRANSFER();
        // A second short transfer reports failure through the queue flag.
        if (expected - count >= SectorBytes) {
            queue->failed = 1;
            CLOSE_IF_OPEN(queue->file);
        }
    }
    CLOSE_IF_OPEN(queue->file);
    return 1;
}

void FileQueue::init(BlockPool *memory)
{
    int i;
    pool = memory;
    event = CreateEventA(0, 0, 0, 0);
    ResetEvent(event);
    thread = CreateThread(0, 0, fileWorker, this, 0, 0);
    stopping = 0;
    file = InvalidHandle;
    head = 0;
    tail = 0;
    for (i = 0; i < 32; ++i)
        requests[i].operation = FileIdle;
}

void FileQueue::shutdown()
{
    stopping = 1;
    SetEvent(event);
    WaitForSingleObject(thread, WaitForever);
    CLOSE_IF_OPEN(thread);
    CLOSE_IF_OPEN(event);
}
