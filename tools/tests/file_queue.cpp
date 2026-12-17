#include "file_api.h"
#include "file_queue.h"
#include <cassert>
#include <cstring>

enum { Event = 1, Worker = 2, File = 3 };
struct Waiting {};
struct Exited {};
static unsigned (*run)(void *);
static FileQueue *owner;
static int sequence, reads, closed;
static unsigned offset;
static bool signalled;

void showDiscError(int) { assert(false); }
extern "C" int CreateEventA(void *, int manual, int initial, const char *)
{
    assert(!manual && !initial);
    return Event;
}
extern "C" int CreateThread(void *, unsigned, unsigned (*entry)(void *), void *arg, unsigned, unsigned *)
{
    run = entry;
    owner = (FileQueue *)arg;
    return Worker;
}
extern "C" int SetEvent(int event)
{
    if (!event)
        return 0; // The unused global queue also runs its destructor.
    assert(event == Event);
    signalled = true;
    if (owner->stopping) {
        assert(sequence == 0);
        ++sequence;
    }
    return 1;
}
extern "C" int ResetEvent(int event)
{
    assert(event == Event);
    signalled = false;
    return 1;
}
extern "C" unsigned WaitForSingleObject(int handle, unsigned timeout)
{
    assert(timeout == (unsigned)WaitForever);
    if (!handle)
        return (unsigned)-1;
    if (handle == Event) {
        if (!signalled)
            throw Waiting();
        signalled = false;
        return 0;
    }
    assert(handle == Worker && owner->stopping && sequence == 1);
    ++sequence;
    try {
        run(owner);
        assert(false);
    } catch (Exited &) {
        assert(sequence == 3);
    }
    return 0;
}
extern "C" void ExitThread(unsigned status)
{
    assert(!status && sequence == 2);
    ++sequence;
    throw Exited();
}
extern "C" int CloseHandle(int handle)
{
    if (!handle)
        return 0;
    if (handle == File)
        ++closed;
    else {
        assert((handle == Worker && sequence == 3) || (handle == Event && sequence == 4));
        ++sequence;
    }
    return 1;
}

extern "C" int CreateFileA(const char *, unsigned access, unsigned share, void *, unsigned mode, unsigned, int)
{
    assert(access == ReadAccess && share == ShareRead && mode == OpenExisting);
    return File;
}
extern "C" unsigned GetFileSize(int file, unsigned *) { assert(file == File); return 8192; }
extern "C" unsigned SetFilePointer(int file, int pos, int *, unsigned origin)
{
    assert(file == File && !origin);
    return offset = pos;
}
extern "C" int ReadFile(int file, void *buffer, unsigned size, unsigned *count, void *)
{
    assert(file == File && size == 4096 && offset == 512);
    *count = ++reads == 1 ? 2048 : size;
    memset(buffer, reads, *count);
    offset += *count;
    return 1;
}
extern "C" int SetEndOfFile(int) { assert(false); return 0; }
extern "C" int WriteFile(int, const void *, unsigned, unsigned *, void *) { assert(false); return 0; }

int main()
{
    unsigned char arena[8192], bitmap[4];
    Allocation slots[4];
    {
        BlockPool pool;
        pool.init(arena, sizeof(arena), bitmap, 256, slots, 4);
        FileQueue queue;
        assert(!queue.thread && !queue.failed);
        queue.init(&pool);
        void *data = nullptr;
        int first = queue.enqueue(AllocateReadExisting, "test", &data, 4096, 512);
        assert(!first && data == arena && signalled && !queue.poll(first));
        try {
            run(owner);
            assert(false);
        } catch (Waiting &) {
            assert(!signalled && reads == 2 && closed == 1);
        }
        assert(queue.poll(first) == 4096 && arena[4095] == 2 && !queue.head);
        pool.release(&data);
        assert(!data);
        // Leave an allocated request outstanding for the worker's shutdown path.
        queue.enqueue(AllocateReadExisting, "pending", &data, 4096, 512);
        assert(queue.head && bitmap[0] && bitmap[1]);
    }
    assert(sequence == 5 && !bitmap[0] && !bitmap[1]);
    // A second pool can still use the caller-owned storage after destruction.
    BlockPool next;
    next.init(arena, sizeof(arena), bitmap, 256, slots, 4);
    void *data = nullptr;
    next.allocate(&data, 256);
    assert(data == arena);
}
