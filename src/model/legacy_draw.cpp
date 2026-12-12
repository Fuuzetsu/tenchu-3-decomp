#include "draw_queue.h"
#include "linkage.h"
#include "model.h"
#include "model_frame.h"
#include "model_render.h"
#include "render.h"

extern "C" int _stricmp(const char *a, const char *b);

DATA_SECTION unsigned legacyShader = 0;
DATA_SECTION unsigned highlightShader = 0;
DATA_SECTION unsigned vertexColorShader = 0;

#define CONSTANT(slot, x, y, z, w) \
    SetVertexShaderConstant(slot, &static_cast<const ApiVector4 &>(ApiVector4(x, y, z, w)), 1)

void LegacyModel::setupColors()
{
    SetRenderState(DepthWriteEnable, 1);
    SetRenderState(DepthEnable, 1);
    SetRenderState(ColorVertexEnable, 1);
    SetRenderState(DestinationBlend, InverseSourceAlpha);
    SetRenderState(SourceBlend, SourceAlpha);
    SetRenderState(AlphaBlendEnable, 1);
    SetRenderState(LightingEnable, 0);
    SetRenderState(CullMode, CullCounterClockwise);
    SetVertexShader(vertexColorShader);
    ApiMatrix worldViewProjection, worldTransform;
    GetTransform(WorldSlot, &worldTransform);
    ApiMatrix view, projectionMatrix;
    worldViewProjection = worldTransform;
    GetTransform(ViewSlot, &view);
    GetTransform(ProjectionSlot, &projectionMatrix);
    worldViewProjection = worldTransform * view * projectionMatrix;
    apiTranspose(&worldViewProjection, &worldViewProjection);
    SetVertexShaderConstant(0, &worldViewProjection, 4);
    CONSTANT(4, 0, 0.5f, 1, 1);
    SetVertexShaderConstant(17, &legacyLights.colors[0], 1);
}

#define SETUP_LIGHTS(program) \
    SetRenderState(DestinationBlend, InverseSourceAlpha); \
    SetRenderState(SourceBlend, SourceAlpha); \
    SetRenderState(DepthWriteEnable, 1); \
    SetRenderState(ColorVertexEnable, 0); \
    SetRenderState(AlphaBlendEnable, 1); \
    SetRenderState(LightingEnable, 1); \
    SetRenderState(CullMode, CullCounterClockwise); \
    SetRenderState(AlphaReference, 1); \
    SetVertexShader(program); \
    ApiMatrix world; \
    GetTransform(WorldSlot, &world); \
    transformModelLights(&legacyLights, &world)

void LegacyModel::setupLighting()
{
    SETUP_LIGHTS(legacyShader);
    setActorLights(&legacyLights);
    uploadLegacyLights(device, &legacyLights, &world);
}

void LegacyModel::setupHighlight()
{
    if (!modelHighlight)
        setupLighting();
    else {
        SETUP_LIGHTS(highlightShader);
        uploadLegacyLights(device, &legacyLights, &world);
        CONSTANT(17, highlightLevel / 256.0f, 0, 0, 0);
    }
}

void LegacyModel::draw()
{
    if (mode == LegacyNormals)
        setupLighting();
    else if (mode == LegacyHighlight)
        setupHighlight();
    else
        setupColors();
    SetStreamSource(0, vertices, stride);
    SetIndices(indices, 0);
    for (int i = 0; i < materialCount; ++i)
        drawMaterial(i);
    SetRenderState(CullMode, 0);
}

void LegacyModel::drawMaterial(int index)
{
    if (materials[index].vertexCount > 0 && materials[index].triangleCount > 0) {
        if (textures[materials[index].textureIndex])
            SetTexture(0, textures[materials[index].textureIndex]);
        if (!_stricmp(materials[index].textureName, "weap01") && modelHighlight) {
            SetStageState(1, AlphaOp, AddSmooth);
            SetStageState(1, ColorOp, AddSmooth);
            drawQueue.bindDetail(265);
            DrawIndexedPrimitive(TriangleList, materials[index].firstVertex, materials[index].vertexCount,
                                 materials[index].firstTriangle * 3, materials[index].triangleCount);
            SetStageState(1, AlphaOp, DisableStage);
            SetStageState(1, ColorOp, DisableStage);
            SetTexture(1, 0);
        } else {
            DrawIndexedPrimitive(TriangleList, materials[index].firstVertex, materials[index].vertexCount,
                                 materials[index].firstTriangle * 3, materials[index].triangleCount);
        }
    }
}
