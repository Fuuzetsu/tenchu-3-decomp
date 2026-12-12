#include "model_motion.h"
#include "render.h"

void Model::updateDetail()
{
    GetTransform(ViewSlot, &modelViewTransform);
    modelViewTransform = world * modelViewTransform;
    depth = modelViewTransform.rows[3].z;
    if (detailOverride) {
        // Keep the requested level for this draw.
    } else if (depth >= 2500.0f) {
        detail = 3;
    } else if (depth >= 1800.0f) {
        detail = 2;
    } else if (depth >= 1000.0f) {
        detail = 1;
    } else {
        detail = 0;
    }
    if (!useDetail && !detailOverride)
        detail = 0;
    if (detailOverride)
        detailOverride = 0;
    {
        int found = 0;
        for (int i = 0; i < groupCount; ++i) {
            for (int level = detail; level >= 0; --level) {
                if (groups[i].variants & (1 << level)) {
                    detail = level;
                    found = 1;
                    break;
                }
            }
            if (found)
                break;
        }
    }
}

void Model::enableDetail(signed char enabled)
{
    useDetail = enabled;
}

void Model::forceDetail(signed char level)
{
    detail = level;
    detailOverride = 1;
}

void Model::setTextureSet(int set)
{
    textureSet = set;
}

void ModelGroup::bind(void *device)
{
    SetStreamSource(0, primary, 32);
    SetStreamSource(1, secondary, 20);
    SetIndices(indices, 0);
    SetPixelShader(0);
}

void ModelGroup::draw(void *device, int level, int cull, int texture)
{
    for (int i = 0; i < materialCount; ++i) {
        if (level != -1 && materials[i].variant != level)
            continue;
        drawMaterial(device, i, cull, texture);
    }
}

void ModelGroup::drawMaterial(void *device, int index, int cull, int texture)
{
    int kind, cullMode;
    if (!materials[index].option)
        return;
    if (materials[index].vertexCount <= 0)
        return;
    if (materials[index].primitiveCount <= 0)
        return;
    if (cull == -1) {
        cullMode = CullCounterClockwise;
        if (materials[index].cull == 0)
            cullMode = 0;
        if (materials[index].cull == 1)
            cullMode = CullCounterClockwise;
        if (materials[index].cull == 2)
            cullMode = CullClockwise;
        SetRenderState(CullMode, cullMode);
    } else {
        SetRenderState(CullMode, cull);
    }
    if (texture != -1)
        SetTexture(0, textures[texture][index]);
    if (materials[index].strip == 0)
        kind = TriangleList;
    if (materials[index].strip == 1)
        kind = TriangleStrip;
    DrawIndexedPrimitive(kind, materials[index].firstVertex, materials[index].vertexCount,
                         materials[index].firstIndex, materials[index].primitiveCount);
}
