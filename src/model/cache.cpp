#include "block_pool.h"
#include "media_archive.h"
#include "model_cache.h"

extern "C" void *memset(void *dest, int value, unsigned size);
extern "C" unsigned strlen(const char *text);
extern "C" char *strcpy(char *dest, const char *src);
extern "C" int _strnicmp(const char *a, const char *b, unsigned count);

void *readModelFile(const char *filename, unsigned *size)
{
    return modelArchive.readEntry(filename, size);
}

int ModelCache::load(const char *filename, void *destination)
{
    if (!destination)
        return 0;
    if (phase == 0) {
        target = destination;
        if (!head)
            phase = 2;
        else
            phase = 1;
    }
    if (phase == 1) {
        cursor = head;
        while (cursor) {
            if (!_strnicmp(cursor->name, filename, strlen(filename))) {
                target = destination;
                reuse();
                ++cursor->references;
                break;
            }
            tail = cursor;
            cursor = cursor->next;
        }
        if (!cursor)
            phase = 3;
    }
    if (phase == 2) {
        if (!add(filename))
            return 0;
        head = cursor;
    }
    if (phase == 3) {
        if (!add(filename))
            return 0;
        tail->next = cursor;
    }
    phase = 0;
    return 1;
}

int ModelCache::add(const char *filename)
{
    if (loadStep == 0) {
        data = read(filename);
        if (!data)
            return 0;
        ++loadStep;
    }
    if (loadStep == 1) {
        cursor = reserve();
        cursor->next = 0;
        strcpy(cursor->name, filename);
        ++loadStep;
    }
    if (loadStep == 2) {
        if (!bind())
            return 0;
        ++loadStep;
    }
    if (loadStep == 3) {
        cursor->data = data;
        cursor->source = target;
        cursor->size = size;
        cursor->references = 1;
        ++loadStep;
    }
    loadStep = 0;
    return 1;
}

ModelCacheEntry *ModelCache::reserve()
{
    int i;
    for (i = 0; i < capacity; ++i) {
        if (entries[i].references <= 0 && !entries[i].source && !entries[i].data) {
            entries[i].data = (void *)-1;
            return &entries[i];
        }
    }
    return 0;
}

void ModelCache::release(void *destination, int all)
{
    int i = 0;
    int counter = 0;
    ModelCacheEntry *prev = 0;
    cursor = head;
    target = destination;
    force = all;
    while (cursor) {
        if (matches()) {
            --cursor->references;
            if (all)
                cursor->references = 0;
            if (!cursor->references) {
                discard();
                if (prev) {
                    prev->next = cursor->next;
                    clear(&cursor);
                } else if (cursor == head) {
                    head = cursor->next;
                    clear(&cursor);
                }
            }
            break;
        }
        prev = cursor;
        cursor = cursor->next;
    }
}

void ModelCache::clear(ModelCacheEntry **entry)
{
    memset(*entry, 0, sizeof(ModelCacheEntry));
    *entry = 0;
}

ModelCache::ModelCache()
{
    memset(this, 0, sizeof(*this));
    capacity = 100;
}

ModelCache::~ModelCache()
{
}

void *ModelCache::read(const char *filename) { return 0; }
int ModelCache::bind() { return 0; }
void ModelCache::reuse() {}
int ModelCache::matches() { return 0; }
void ModelCache::discard() {}

void *MeshCache::read(const char *filename)
{
    return readModelFile(filename, &size);
}

int MeshCache::bind()
{
    int ok = 0;
    Model *instance = (Model *)target;
    ok = instance->loadMesh((const unsigned char *)data);
    if (ok)
        resourcePool.release(&data);
    return ok;
}

void MeshCache::reuse()
{
    copyModelParts((Model *)target, (Model *)cursor->source);
}

int MeshCache::matches()
{
    Model *actorModel = (Model *)target;
    Model *base = (Model *)cursor->source;
    if (actorModel->groups) {
        void *primary = actorModel->groups->primary;
        void *sourceBuffer = base->groups->primary;
        if (primary == sourceBuffer)
            return 1;
    }
    return 0;
}

void MeshCache::discard()
{
    Model *model = (Model *)target;
    model->releaseBuffers();
}

void *MotionCache::read(const char *filename)
{
    return readModelFile(filename, &size);
}

int MotionCache::bind()
{
    Model *model = (Model *)target;
    model->animation = (unsigned char *)data;
    return 1;
}

void MotionCache::reuse()
{
    Model *model = (Model *)target;
    model->animation = (unsigned char *)cursor->data;
}

int MotionCache::matches()
{
    Model *model = (Model *)target;
    if (cursor->data == model->animation)
        return 1;
    return 0;
}

void MotionCache::discard()
{
    Model *model = (Model *)target;
    resourcePool.release((void **)&model->animation);
}
