#include "block_pool.h"
#include "linkage.h"

extern "C" void *memset(void *dest, int value, unsigned size);
extern "C" void *memcpy(void *dest, const void *src, unsigned size);

DATA_SECTION BlockPool resourcePool;

void BlockPool::allocate(PoolAddress *handle, unsigned size)
{
    Allocation *allocation;
    unsigned start, needed;

    // On failure the original code only clears the low byte of the pointer.
    if (!size) {
        *(unsigned char *)handle = 0;
        return;
    }
    allocation = freeEntry();
    if (!allocation) {
        *(unsigned char *)handle = 0;
        return;
    }
    size = (size + blockSize - 1) & ~(blockSize - 1);
    needed = size / blockSize;
    start = findRun(needed);
    if (start == (unsigned)-1) {
        *(unsigned char *)handle = 0;
        return;
    }
    toggle(start, needed);
    *handle = base + start * blockSize;
    memset(*handle, 0, needed * blockSize);
    allocation->handle = handle;
    allocation->count = needed;
    allocation->first = start;
}

void BlockPool::release(PoolAddress *handle)
{
    void *address = *handle;
    unsigned i;
    for (i = 0; i < entryCount; ++i) {
        if (!entries[i].handle)
            continue;
        if (base + entries[i].first * blockSize == address) {
            *handle = 0;
            entries[i].handle = 0;
            toggle(entries[i].first, entries[i].count);
            break;
        }
    }
}

Allocation *BlockPool::freeEntry()
{
    unsigned i;
    for (i = 0; i < entryCount; ++i) {
        if (!entries[i].handle)
            return &entries[i];
    }
    return 0;
}

unsigned BlockPool::findRun(unsigned count)
{
    unsigned i, consecutive;
    for (i = 0, consecutive = 0; i < capacity && consecutive < count; ++i) {
        if (!(bitmap[i >> 3] & (1 << (i % 8))))
            ++consecutive;
        else
            consecutive = 0;
    }
    // A run ending at the last block is treated as a failed search.
    if (i >= capacity)
        return -1;
    return i - consecutive;
}

void BlockPool::toggle(unsigned first, unsigned count)
{
    unsigned i;
    for (i = 0; i < count; ++i)
        bitmap[(first + i) >> 3] ^= 1 << ((first + i) % 8);
}

void BlockPool::resize(PoolAddress *handle, unsigned size)
{
    void *p;
    Allocation *oldEntry, *newSlot;
    unsigned index, blocks;
    if (!size) {
        release(handle);
        return;
    }
    if (!lookup(handle)) {
        allocate(handle, size);
        return;
    }
    oldEntry = lookup(handle);
    newSlot = freeEntry();
    if (!newSlot) {
        release(handle);
        return;
    }
    size = (size + blockSize - 1) & ~(blockSize - 1);
    blocks = size / blockSize;
    index = findRun(blocks);
    if (index == (unsigned)-1) {
        release(handle);
        return;
    }
    toggle(index, blocks);
    p = base + index * blockSize;
    if (blocks < oldEntry->count)
        memcpy(p, *handle, blocks * blockSize);
    else
        memcpy(p, *handle, oldEntry->count * blockSize);
    release(handle);
    *handle = p;
    newSlot->handle = handle;
    newSlot->count = blocks;
    newSlot->first = index;
}

Allocation *BlockPool::lookup(PoolAddress *handle)
{
    void *address = *handle;
    unsigned i;
    for (i = 0; i < entryCount; ++i) {
        if (!entries[i].handle)
            continue;
        if (base + entries[i].first * blockSize == address)
            return &entries[i];
    }
    return 0;
}

int BlockPool::init(unsigned char *memory, unsigned bytes, unsigned char *bits, unsigned unit,
                    Allocation *records, unsigned slots)
{
    reset();
    external = 1;
    base = memory;
    size = bytes;
    bitmap = bits;
    memset(bitmap, 0, (bytes / unit) >> 3);
    capacity = bytes / unit;
    blockSize = unit;
    if (!slots)
        slots = bytes / unit;
    entries = records;
    memset(entries, 0, slots * sizeof(Allocation));
    entryCount = slots;
    return 1;
}

void BlockPool::reset()
{
    if (!external) {
        if (entries)
            delete[] entries;
        if (bitmap)
            delete[] bitmap;
        if (base)
            delete[] base;
    }
    base = 0;
    bitmap = 0;
    entries = 0;
}

DATA_SECTION unsigned char resourceMemory[ResourceBytes] = {};
DATA_SECTION unsigned char resourceBitmap[ResourceBytes / ResourceBlockSize / 8] = {};
DATA_SECTION Allocation resourceEntries[ResourceSlots] = {};
