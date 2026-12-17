#pragma once

// Xbox handles can live in four-byte aligned records such as enemy
// placements. Keep that alignment when testing with 64-bit pointers.
#ifdef __GNUC__
typedef void *PoolAddress __attribute__((aligned(4)));
#else
typedef void *PoolAddress;
#endif

struct Allocation {
    PoolAddress *handle;
    unsigned first, count;
};

class BlockPool {
public:
    BlockPool()
    {
        external = 0;
        base = 0;
        bitmap = 0;
        entries = 0;
    }

    ~BlockPool()
    {
        if (!external) {
            if (entries)
                delete[] entries;
            if (bitmap)
                delete[] bitmap;
            if (base)
                delete[] base;
        }
    }

    int init(unsigned char *memory, unsigned bytes, unsigned char *bits, unsigned unit,
             Allocation *records, unsigned slots);
    void reset();
    void allocate(PoolAddress *handle, unsigned size);
    void release(PoolAddress *handle);
    void resize(PoolAddress *handle, unsigned size);

private:
    Allocation *freeEntry();
    Allocation *lookup(PoolAddress *handle);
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
