#pragma once

#include "draw_queue.h"
#include "media_archive.h"

struct TextureSlot {
    char name[32];
    int references;
    Texture *texture;
};

struct TextureCache {
    void *device;
    void *buffer;
    unsigned char unknown08[8];
    TextureIndex index;
    int phase;
    TextureSlot slots[512];

    TextureCache();
    ~TextureCache();
    void open(void *device, const char *filename);
    int loadGroup(const char *path, int mode);
    void releaseGroup(const char *path);
    int textureId(const char *name);
    Texture *lookup(const char *name);
    int find(const char *name);
    TextureSlot *freeSlot();
    void retain(void **buffer, unsigned size, unsigned offset, const char *name);
};

extern const char *textureNames[DrawQueue::TextureCount];
extern TextureCache textureCache;
