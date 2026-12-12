#include "block_pool.h"
#include "legacy_files.h"
#include "linkage.h"
#include "model_motion.h"
#include "model_pool.h"
#include "model_render.h"
#include "render.h"
#include "wind.h"

extern void *graphicsDevice;
extern "C" int sprintf(char *dest, const char *format, ...);

DATA_SECTION int stageClothCount = 0;
DATA_SECTION int stageClothFile = 0;

int loadStageCloth(int stage)
{
    if (!stageClothLists[stage])
        return 1;
    if (stageClothLists[stage][stageClothFile] == -1)
        return 1;
    unsigned char *raw = readLegacyFile(legacyFiles[stageClothLists[stage][stageClothFile]]);
    int readOffset = 0;
    int numParts = *(int *)(raw + readOffset);
    readOffset += 4;
    int k, item;
    for (k = 0; k < numParts; ++k)
        readOffset += stageCloth[stageClothCount + k].load(graphicsDevice, raw + readOffset);

    ApiVector3 offset;
    offset.x = *(float *)(raw + readOffset);
    offset.y = *(float *)(raw + readOffset + 4);
    offset.z = *(float *)(raw + readOffset + 8);
    readOffset += 12;
    char *stem = (char *)(raw + readOffset);
    readOffset += 32;
    sprintf(stageCloth[stageClothCount].stageTextureName, "%s.dds", stem);
    for (item = 0; item < numParts; ++item)
        stageCloth[stageClothCount + item].previousAnchor = offset;

    unsigned fileSize = *(unsigned *)(raw + readOffset);
    readOffset += 4;
    Texture *texture;
    int code = D3DXCreateTextureFromFileInMemoryEx(graphicsDevice, raw + readOffset, fileSize, -1, -1,
                                                  1, 0, -1, 0, 1, 1, 0, 0, 0, &texture);
    resourcePool.release((void **)&raw);
    if (code < 0)
        texture = 0;
    for (item = 0; item < numParts; ++item)
        stageCloth[stageClothCount + item].stageTexture = texture;
    stageClothCount += numParts;
    ++stageClothFile;
    return 0;
}

void releaseStageCloth()
{
    for (int i = 0; i < stageClothCount; ++i) {
        if (stageCloth[i].stageTextureName[0]) {
            if (stageCloth[i].stageTexture) {
                releaseGraphicsResource(stageCloth[i].stageTexture);
                stageCloth[i].stageTexture = 0;
            }
        }
    }
    stageClothCount = 0;
    stageClothFile = 0;
}

void updateStageCloth()
{
    ApiVector3 minimum, maximum;
    ApiMatrix world;
    apiIdentity(&world);
    for (int i = 0; i < stageClothCount; ++i) {
        Vec4 position;
        position.x = stageCloth[i].previousAnchor.x + stageCloth[i].mesh[0].x;
        position.y = 0.0f - stageCloth[i].previousAnchor.y - stageCloth[i].mesh[0].y;
        position.z = stageCloth[i].previousAnchor.z + stageCloth[i].mesh[0].z;
        position.w = 1.0f;
        if (boundsOutsideView(
                ApiVector3(position.x - 200.0f, 0.0f - position.y - 200.0f, position.z - 200.0f),
                ApiVector3(position.x + 200.0f, 0.0f - position.y + 200.0f, position.z + 200.0f)))
            continue;
        {
            Vec4 wind;
            sampleClothWind(&position, &wind);
            stageCloth[i].addWind(ApiVector3(wind.x * 0.2f, wind.y * 0.2f, wind.z * 0.2f));
        }
        stageCloth[i].damping = 0.7f;
        stageCloth[i].gravity = 1.5f;
        world.rows[3].x = stageCloth[i].previousAnchor.x;
        world.rows[3].y = stageCloth[i].previousAnchor.y;
        world.rows[3].z = stageCloth[i].previousAnchor.z + 1.0f;
        stageCloth[i].moveWorld(&world);
        stageCloth[i].step();
    }
}

void drawStageCloth()
{
    ApiVector3 position;
    updateStageCloth();
    SetRenderState(CullMode, 0);
    SetRenderState(DepthEnable, 1);
    SetRenderState(DepthWriteEnable, 1);
    SetRenderState(AlphaBlendEnable, 1);
    SetRenderState(SourceBlend, SourceAlpha);
    SetRenderState(DestinationBlend, InverseSourceAlpha);
    SetRenderState(AlphaTestEnable, 1);
    SetRenderState(LightingEnable, 0);
    ApiMatrix world;
    apiIdentity(&world);
    SetTransform(WorldSlot, &world);
    for (int i = 0; i < stageClothCount; ++i) {
        position.x = stageCloth[i].previousAnchor.x + stageCloth[i].mesh[0].x;
        position.y = stageCloth[i].previousAnchor.y + stageCloth[i].mesh[0].y;
        position.z = stageCloth[i].previousAnchor.z + stageCloth[i].mesh[0].z;
        if (boundsOutsideView(
                ApiVector3(position.x - 200.0f, position.y - 200.0f, position.z - 200.0f),
                ApiVector3(position.x + 200.0f, position.y + 200.0f, position.z + 200.0f)))
            continue;
        SetTexture(0, stageCloth[i].stageTexture);
        legacyLights.radiusScale = 2.5f;
        legacyLights.lightScale = 2.0f;
        legacyLights.ambient.w = 0.8f;
        legacyLights.ambient.x = 0.3f;
        legacyLights.ambient.y = 0.3f;
        legacyLights.ambient.z = 0.4f;
        legacyLights.specular = 0.05f;
        world.rows[3].x = position.x;
        world.rows[3].y = position.y;
        world.rows[3].z = position.z;
        transformModelLights(&legacyLights, &world);
        stageCloth[i].shade(&legacyLights.ambient, &legacyLights.colors[0], &legacyLights.positions[0],
                           &legacyLights.colors[1], &legacyLights.positions[1],
                           &legacyLights.colors[2], &legacyLights.positions[2]);
        stageCloth[i].draw();
    }
}
