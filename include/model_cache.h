#pragma once

#include "model.h"

struct ModelCacheEntry {
    ModelCacheEntry *next;
    int references;
    unsigned unknown08, size;
    void *data, *source;
    char name[192];
};

struct ModelCache {
    ModelCacheEntry *head, *cursor, *tail;
    int capacity;
    void *target, *data;
    unsigned size;
    int force, phase, loadStep, unknown2c;
    ModelCacheEntry entries[100];

    ModelCache();
    ~ModelCache();
    virtual void *read(const char *filename);
    virtual int bind();
    virtual void reuse();
    virtual int matches();
    virtual void discard();

    int load(const char *filename, void *destination);
    int add(const char *filename);
    ModelCacheEntry *reserve();
    void release(void *destination, int all);
    void clear(ModelCacheEntry **entry);
};

struct MeshCache : ModelCache {
    void *read(const char *filename);
    int bind();
    void reuse();
    int matches();
    void discard();
};

struct MotionCache : ModelCache {
    void *read(const char *filename);
    int bind();
    void reuse();
    int matches();
    void discard();
};

extern MeshCache meshCache;
extern MotionCache motionCache;
extern struct MediaArchive modelArchive;
void *readModelFile(const char *filename, unsigned *size);

struct LegacyCache : ModelCache {
    // The legacy pool extends the original 100 slots. Opening sets a limit of 200.
    ModelCacheEntry additionalEntries[200];
    void *read(const char *filename);
    int bind();
    void reuse();
    int matches();
    void discard();
};

extern LegacyCache legacyCache;
