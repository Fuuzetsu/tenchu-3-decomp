#include "linkage.h"
#include "model_motion.h"
#include "model_render.h"
#include "render.h"

extern void *graphicsDevice;

DATA_SECTION unsigned modelAlphaTest = 0;
DATA_SECTION unsigned modelDepthTest = 0;
DATA_SECTION unsigned modelAlphaBlend = 0;
DATA_SECTION unsigned modelCullMode = 0;
DATA_SECTION unsigned modelDepthWrite = 0;
DATA_SECTION unsigned modelAlphaRef = 0;
DATA_SECTION unsigned modelLighting = 0;
DATA_SECTION unsigned modelSourceBlend = 0;
DATA_SECTION unsigned modelDestinationBlend = 0;

void saveModelStates(void *device)
{
    GetRenderState(DepthEnable, &modelDepthTest);
    GetRenderState(DepthWriteEnable, &modelDepthWrite);
    GetRenderState(AlphaTestEnable, &modelAlphaTest);
    GetRenderState(AlphaReference, &modelAlphaRef);
    GetRenderState(AlphaBlendEnable, &modelAlphaBlend);
    GetRenderState(SourceBlend, &modelSourceBlend);
    GetRenderState(DestinationBlend, &modelDestinationBlend);
    GetRenderState(CullMode, &modelCullMode);
    GetRenderState(LightingEnable, &modelLighting);
}

void restoreModelStates(void *device)
{
    SetRenderState(DepthEnable, modelDepthTest);
    SetRenderState(DepthWriteEnable, modelDepthWrite);
    SetRenderState(AlphaTestEnable, modelAlphaTest);
    SetRenderState(AlphaBlendEnable, modelAlphaBlend);
    SetRenderState(AlphaReference, modelAlphaRef);
    SetRenderState(SourceBlend, modelSourceBlend);
    SetRenderState(DestinationBlend, modelDestinationBlend);
    SetRenderState(CullMode, modelCullMode);
    SetRenderState(LightingEnable, modelLighting);
}

struct BoundsVertex {
    float x, y, z;
    unsigned color;
};

DATA_SECTION unsigned short boxIndices[36] = {
    0, 2, 1, 1, 2, 4, 1, 4, 5, 5, 4, 7,
    5, 7, 3, 3, 7, 6, 3, 6, 0, 0, 6, 2,
    2, 6, 4, 4, 6, 7, 1, 3, 0, 5, 3, 1
};

void Model::queryBounds(const ApiVector3 *low, const ApiVector3 *high, int index)
{
    BoundsVertex bounds[8];
    queryStarted = 1;
    saveModelStates(graphicsDevice);
    SetRenderState(DepthEnable, 1);
    SetRenderState(DepthWriteEnable, 0);
    SetRenderState(AlphaBlendEnable, 0);
    SetRenderState(CullMode, 0);
    SetRenderState(LightingEnable, 0);
    SetRenderState(ShadeMode, Flat);
    SetRenderState(ColorWriteEnable, 0);
    apiIdentity(&modelViewTransform);
    SetTransform(WorldSlot, &modelViewTransform);
    SetVertexShader(WorldColorFormat);
    SetPixelShader(0);
    SetTexture(0, 0);

#define BOX_POINT(i, a, b, c) \
    bounds[i].x = a->x; \
    bounds[i].y = b->y; \
    bounds[i].z = c->z; \
    bounds[i].color = 0xffffffff
    BOX_POINT(0, low, low, low);
    BOX_POINT(1, high, low, low);
    BOX_POINT(2, low, high, low);
    BOX_POINT(3, low, low, high);
    BOX_POINT(4, high, high, low);
    BOX_POINT(5, high, low, high);
    BOX_POINT(6, low, high, high);
    BOX_POINT(7, high, high, high);
#undef BOX_POINT

    BeginVisibilityTest();
    DrawIndexedPrimitiveUP(TriangleList, 0, 0, 12, boxIndices, Index16, bounds, sizeof(BoundsVertex));
    EndVisibilityTest(index);
    restoreModelStates(graphicsDevice);
    SetRenderState(ShadeMode, Gouraud);
    SetRenderState(ColorWriteEnable, WriteAllColors);
}

void Model::beginQuery()
{
    if (queryPending)
        return;
    queryPending = 1;
    queryBounds(&minimum, &maximum, poolIndex);
}

int Model::queryResult()
{
    int status = 1;
    unsigned samples;
    if (queryPending)
        status = GetVisibilityTestResult(poolIndex, &samples, 0);
    if (!status) {
        queryPending = 0;
        return samples;
    }
    return -1;
}
