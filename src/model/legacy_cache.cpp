#include "block_pool.h"
#include "legacy_files.h"
#include "linkage.h"
#include "model_cache.h"
#include "render.h"

extern void *graphicsDevice;
extern "C" void *memcpy(void *out, const void *input, unsigned bytes);
extern "C" void *memset(void *out, int value, unsigned bytes);

DATA_SECTION int stagePropCount = 0;
DATA_SECTION int stagePropsReady = 0;

int loadStageProps(int stage)
{
    if (stagePropsReady)
        return 1;
    if (legacyStageLists[stage][stagePropCount] == -1) {
        if (!loadStageCloth(stage))
            return 0;
        stagePropsReady = 1;
        return 1;
    }
    int mode = LegacyColors;
    for (int index = 0; legacyNormalIds[index] != -1; ++index) {
        if (legacyStageLists[stage][stagePropCount] == legacyNormalIds[index]) {
            mode = LegacyNormals;
            break;
        }
    }
    stageProps[stagePropCount].open(graphicsDevice, legacyFiles[legacyStageLists[stage][stagePropCount]], mode);
    stageProps[stagePropCount].slot = -1;
    ++stagePropCount;
    return 0;
}

void releaseStageProps()
{
    for (int i = 0; i < stagePropCount; ++i)
        stageProps[i].close(1);
    releaseStageCloth();
    stagePropCount = 0;
    stagePropsReady = 0;
}

int legacyFileIndex(const LegacyModel *model)
{
    for (int i = 0; i < LegacyFileCount; ++i)
        if (legacyFiles[i] == model->path)
            return i;
    return -1;
}

void releaseLegacyInstance(LegacyModel *model)
{
    if (model)
        model->~LegacyModel();
    memset(model, 0, sizeof(*model));
}

int LegacyModel::open(void *graphicsDevice, const char *name, int meshMode)
{
    device = graphicsDevice;
    mode = meshMode;
    int i = 0;
    legacyCache.capacity = 200;
    if (!name[0])
        return 1;
    if (!legacyCache.load(name, this)) {
        legacyCache.phase = 0;
        legacyCache.loadStep = 0;
        legacyCache.unknown2c = 0;
        return 0;
    }
    path = name;
    return 1;
}

int LegacyModel::releaseBuffers()
{
    if (ownsBuffers) {
        if (vertices) {
            releaseGraphicsResource(vertices);
            vertices = 0;
        }
        if (indices) {
            releaseGraphicsResource(indices);
            indices = 0;
        }
    }
    ownsBuffers = 0;
    return 1;
}

int LegacyModel::close(int mode)
{
    legacyCache.release(this, mode);
    return 1;
}

void *LegacyCache::read(const char *filename)
{
    return readLegacyFile(filename);
}

int LegacyCache::bind()
{
    int ok = 0;
    LegacyModel *instance = (LegacyModel *)target;
    ok = instance->loadMesh((const unsigned char *)data);
    if (ok)
        resourcePool.release(&data);
    return ok;
}

void LegacyCache::reuse()
{
    LegacyModel *mesh = (LegacyModel *)target;
    LegacyModel *base = (LegacyModel *)cursor->source;
    int oldId = mesh->slot;
    memcpy(mesh, base, sizeof(LegacyModel));
    mesh->shared = 1;
    mesh->ownsBuffers = 0;
    mesh->slot = oldId;
}

int LegacyCache::matches()
{
    LegacyModel *copy = (LegacyModel *)target;
    LegacyModel *base = (LegacyModel *)cursor->source;
    GraphicsBuffer *vertexBuffer = copy->vertices;
    GraphicsBuffer *sourceBuffer = base->vertices;
    if (vertexBuffer == sourceBuffer) {
        if (copy->ownsBuffers)
            cursor->references = 1;
        return 1;
    }
    return 0;
}

void LegacyCache::discard()
{
    LegacyModel *model = (LegacyModel *)target;
    model->releaseBuffers();
}
