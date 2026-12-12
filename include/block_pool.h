#pragma once

struct Allocation {
    void **handle;
    unsigned first, count;
};

class BlockPool {
public:
    int init(unsigned char *memory, unsigned bytes, unsigned char *bits, unsigned unit,
             Allocation *records, unsigned slots);
    void reset();
    void allocate(void **handle, unsigned size);
    void release(void **handle);
    void resize(void **handle, unsigned size);

private:
    Allocation *freeEntry();
    Allocation *lookup(void **handle);
    unsigned findRun(unsigned count);
    void toggle(unsigned first, unsigned count);

    int external;
    unsigned char *base;
    unsigned size;
    unsigned char *bitmap;
    unsigned capacity;
    unsigned blockSize;
    Allocation *entries;
    unsigned entryCount;
};

extern BlockPool resourcePool;

enum {
    ResourceBytes = 16 * 1024 * 1024,
    ResourceBlockSize = 256,
    ResourceSlots = 8192
};

extern unsigned char resourceMemory[ResourceBytes];
extern unsigned char resourceBitmap[ResourceBytes / ResourceBlockSize / 8];
extern Allocation resourceEntries[ResourceSlots];
