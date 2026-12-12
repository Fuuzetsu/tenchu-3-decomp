#include "texture_cache.h"
#include "block_pool.h"

extern "C" void *memset(void *dest, int value, unsigned size);
extern "C" char *strcpy(char *dest, const char *src);
extern "C" int _stricmp(const char *left, const char *right);

void DrawQueue::setTexture(int slot, Texture *texture, unsigned width, unsigned height)
{
    textures[slot] = texture;
    widths[slot] = width;
    heights[slot] = height;
}

void DrawQueue::removeTexture(int slot)
{
    textures[slot] = 0;
    widths[slot] = 256;
    heights[slot] = 256;
}

TextureCache::TextureCache()
{
    device = 0;
    phase = 0;
    memset(slots, 0, sizeof(slots));
}

TextureCache::~TextureCache()
{
}

void TextureCache::open(void *graphicsDevice, const char *filename)
{
    device = graphicsDevice;
    index.loadIndex(filename, &resourcePool);
}

int TextureCache::textureId(const char *name)
{
    for (int i = 0; i < DrawQueue::TextureCount; ++i) {
        if (!_stricmp(name, textureNames[i]))
            return i;
    }
    return 0;
}

int TextureCache::find(const char *name)
{
    for (int i = 0; i < 512; ++i) {
        if (!_stricmp(name, slots[i].name))
            return i;
    }
    return -1;
}

TextureSlot *TextureCache::freeSlot()
{
    for (int i = 0; i < 512; ++i) {
        if (!slots[i].texture)
            return &slots[i];
    }
    return 0;
}

void TextureCache::retain(void **data, unsigned size, unsigned offset, const char *name)
{
    int index = find(name);
    if (index < 0) {
        TextureSlot *slot = freeSlot();
        D3DXCreateTextureFromFileInMemoryEx(device, (unsigned char *)*data + offset, size,
                                           -1, -1, 1, 0, -1, 1, -1, -1, 0, 0, 0, &slot->texture);
        ++slot->references;
        strcpy(slot->name, name);
    } else {
        ++slots[index].references;
    }
}

void TextureCache::releaseGroup(const char *path)
{
    int position = index.findFirst(path);
    int cached;
    char file[44];
    while (position != -1) {
        index.basename(position, file);
        cached = find(file);
        if (cached >= 0) {
            --slots[cached].references;
            if (slots[cached].texture && slots[cached].references == 0) {
                drawQueue.removeTexture(textureId(file));
                releaseGraphicsResource(slots[cached].texture);
                memset(&slots[cached], 0, sizeof(TextureSlot));
            }
        }
        position = index.findNext(path);
    }
}

extern "C" char *strtok(char *text, const char *delimiters);
extern "C" char *strcat(char *dest, const char *suffix);

// Registration uses the full archive name for dimensions and the basename
// for both the cache and draw queue.
#define REGISTER_BATCH()                                                             \
    strcpy(basename, path);                                                          \
    token = strtok(basename, "\\");                                                  \
    do {                                                                             \
        strcpy(basename, token);                                                     \
        token = strtok(0, "\\");                                                     \
    } while (token);                                                                 \
    for (texture.i = 0; texture.i < textureCount; ++texture.i) {                     \
        index.describe(texture.i, &entrySize, &relativeOffset, file);                \
        retain(&buffer, entrySize, relativeOffset, file);                            \
        texture.slot = find(file);                                                   \
        strcpy(qualifiedName, basename);                                             \
        strcat(qualifiedName, "\\");                                                 \
        strcat(qualifiedName, file);                                                 \
        index.getDimensions(qualifiedName, &texture.width, &texture.height);         \
        drawQueue.setTexture(textureId(file), slots[texture.slot].texture,           \
                             texture.width, texture.height);                         \
    }

int TextureCache::loadGroup(const char *path, int mode)
{
    struct {
        int i;
        unsigned height, width;
        int slot;
    } texture;
    char basename[128];
    int textureCount;
    char *token;
    unsigned relativeOffset, entrySize;
    char file[44], qualifiedName[44];

    if (mode == -1) {
        if (buffer)
            resourcePool.release(&buffer);
        index.begin(path, &buffer, 0);
        while (1) {
            textureCount = index.poll(path, &buffer, -1);
            if (textureCount > 0) {
                REGISTER_BATCH()
            } else if (textureCount == 0) {
                resourcePool.release(&buffer);
                return 1;
            }
        }
    } else {
        switch (phase) {
        case 0:
            if (buffer)
                resourcePool.release(&buffer);
            index.begin(path, &buffer, 0x200000);
            ++phase;
            break;
        case 1:
            textureCount = index.poll(path, &buffer, 0x200000);
            if (textureCount > 0) {
                REGISTER_BATCH()
            } else if (textureCount == 0) {
                phase = 0;
                resourcePool.release(&buffer);
                return 1;
            }
        }
    }
    return 0;
}
