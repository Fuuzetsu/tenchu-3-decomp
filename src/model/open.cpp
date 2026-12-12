#include "linkage.h"
#include "media_archive.h"
#include "model_cache.h"
#include "model_pool.h"
#include "render.h"

struct MemoryStatus {
    unsigned length, load;
    unsigned totalPhysical, availablePhysical;
    unsigned totalPageFile, availablePageFile;
    unsigned totalVirtual, availableVirtual;
};

extern "C" void __stdcall GlobalMemoryStatus(MemoryStatus *status);
extern void *graphicsDevice;
DATA_SECTION int modelRendererReady = 0;

int Model::open(void *graphicsDevice, const char *filename)
{
    MemoryStatus status;
    GlobalMemoryStatus(&status);
    device = graphicsDevice;
    paletteBase = 18;
    drawEnabled = 1;
    loop = 1;
    blendEnabled = 1;
    speed = 0.5f;
    baseSpeed = 0.5f;
    blendFrames = 1;
    useDetail = 1;
    apiIdentity(&world);
    initRenderer();
    if (!meshCache.load(filename, this))
        return 0;
    path = filename;
    for (int i = 0; i < boneCount; ++i) {
        bones[i].translation = 0;
        bones[i].blend = 1;
        bones[i].adjustment.w = 30000;
    }
    GlobalMemoryStatus(&status);
    return 1;
}

int Model::initRenderer()
{
    if (modelRendererReady)
        return 1;
    initShaders();
    modelArchive.open("D:\\media\\m.con");
    modelRendererReady = 1;
    activeCloth[0].makeGrid(10, 12, 11.0f, 15.0f);
    activeCloth[1].makeGrid(10, 12, 11.0f, 15.0f);
    activeCloth[0].init(graphicsDevice);
    activeCloth[1].init(graphicsDevice);
    return 1;
}

int Model::loadMotion(const char *filename, int option)
{
    initRenderer();
    return motionCache.load(filename, this);
}

int Model::close()
{
    meshCache.release(this, 1);
    return 1;
}

int Model::closeMotion()
{
    if (animation)
        motionCache.release(this, 1);
    return 1;
}

int Model::releaseBuffers()
{
    int i, j;
    for (i = 0; i < textureCount; ++i) {
        if (textures[i]) {
            releaseGraphicsResource(textures[i]);
            textures[i] = 0;
        }
    }
    for (i = 0; i < groupCount; ++i) {
        if (groups[i].primary) {
            releaseGraphicsResource(groups[i].primary);
            groups[i].primary = 0;
        }
        if (groups[i].indices) {
            releaseGraphicsResource(groups[i].indices);
            groups[i].indices = 0;
        }
        if (groups[i].secondary) {
            releaseGraphicsResource(groups[i].secondary);
            groups[i].secondary = 0;
        }
        for (j = 0; j < groups[i].bufferCount; ++j) {
            if (groups[i].buffers[j]) {
                groups[i].buffers[j]->Release();
                groups[i].buffers[j] = 0;
            }
        }
    }
    modelPool.releaseSkeleton(skeleton);
    skeleton = 0;
    modelPool.releaseGroups(groups);
    groups = 0;
    for (i = 0; i < attachmentCount; ++i)
        modelPool.releaseAttachment(attachments[i]);
    attachmentCount = 0;
    groupCount = 0;
    return 1;
}
