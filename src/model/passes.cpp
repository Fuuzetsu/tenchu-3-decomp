#include "controller.h"
#include "linkage.h"
#include "model_motion.h"
#include "model_render.h"
#include "render.h"
#include "screen_capture.h"

DATA_SECTION unsigned distantShader = 0;
DATA_SECTION unsigned actorShader = 0;
DATA_SECTION unsigned shadowShader = 0;
DATA_SECTION unsigned keyBlendShader = 0;
DATA_SECTION unsigned camouflageShader = 0;
DATA_SECTION unsigned poseShader = 0;

#define CONSTANT(slot, x, y, z, w) \
    SetVertexShaderConstant(slot, &static_cast<const ApiVector4 &>(ApiVector4(x, y, z, w)), 1)

void Model::updateGuestCloth()
{
    if (!onlineSessionActive())
        return;
    if (isSessionHost())
        return;
    if (bankId == 2) {
        if (motionIndex + 2 == 59 && frame > 53) {
            setCloth(1);
            return;
        }
        if (motionIndex + 2 == 63 || motionIndex + 2 == 64 || motionIndex + 2 == 65) {
            setCloth(1);
            return;
        }
    }
    if (bankId == 6) {
        if (motionIndex + 2 == 46 && frame > 53) {
            setCloth(1);
            return;
        }
        if (motionIndex + 2 == 43 || motionIndex + 2 == 44 || motionIndex + 2 == 45) {
            setCloth(1);
            return;
        }
    }
    if (bankId == 8 || bankId == 9) {
        if (motionIndex + 2 == 67 && frame > 53) {
            setCloth(1);
            return;
        }
        if (motionIndex + 2 == 64 || motionIndex + 2 == 65 || motionIndex + 2 == 66) {
            setCloth(1);
            return;
        }
    }
    setCloth(0);
}

void Model::uploadPalette()
{
    ApiMatrix worldViewProjection, viewTransform, projMatrix;
    worldViewProjection = world;
    GetTransform(ViewSlot, &viewTransform);
    GetTransform(ProjectionSlot, &projMatrix);
    worldViewProjection = worldViewProjection * viewTransform * projMatrix;
    apiTranspose(&worldViewProjection, &worldViewProjection);
    SetVertexShaderConstant(0, &worldViewProjection, 4);
    for (int i = 0; i < paletteCount; ++i) {
        apiIdentity(&modelViewTransform);
        apiTranspose(&modelViewTransform, &palette[i]);
        SetVertexShaderConstant(paletteBase + i * 3, &modelViewTransform, 3);
    }
}

void uploadLegacyLights(void *device, const ModelLights *settings, const ApiMatrix *world)
{
    ApiMatrix viewTransform, projMatrix;
    modelViewTransform = *world;
    GetTransform(ViewSlot, &viewTransform);
    GetTransform(ProjectionSlot, &projMatrix);
    modelViewTransform = *world * viewTransform * projMatrix;
    apiTranspose(&modelViewTransform, &modelViewTransform);
    SetVertexShaderConstant(0, &modelViewTransform, 4);
    ApiVector4 eye(viewTransform.rows[3].x, viewTransform.rows[3].y, viewTransform.rows[3].z, 1);
    apiInverse(&modelViewTransform, 0, world);
    apiTransform4(&eye, &eye, &modelViewTransform);
    eye.w = settings->specular;
    CONSTANT(4, 0, 0.5f, 1, 1);
    SetVertexShaderConstant(5, &settings->ambient, 1);
    SetVertexShaderConstant(6, &eye, 1);
    SetVertexShaderConstant(7, &settings->colors[0], 1);
    SetVertexShaderConstant(8, &settings->positions[0], 1);
    SetVertexShaderConstant(9, &settings->colors[1], 1);
    SetVertexShaderConstant(10, &settings->positions[1], 1);
    SetVertexShaderConstant(11, &settings->colors[2], 1);
    SetVertexShaderConstant(12, &settings->positions[2], 1);
}

void Model::drawCamouflaged()
{
    int i, index;
    if (!drawEnabled)
        return;
    i = 0;
    index = 0;
    saveModelStates(device);
    SetRenderState(DepthEnable, 1);
    SetRenderState(DepthWriteEnable, 1);
    SetRenderState(AlphaBlendEnable, 0);
    SetRenderState(AlphaTestEnable, 0);
    SetRenderState(SourceBlend, SourceAlpha);
    SetRenderState(DestinationBlend, InverseSourceAlpha);
    SetRenderState(CullMode, 0);
    SetRenderState(LightingEnable, 0);
    SetStageState(0, AddressU, Clamp);
    SetStageState(0, AddressV, Clamp);
    uploadPalette();
    CONSTANT(11, 1, 0.5f, 0, 2);
    CONSTANT(12, 1, 1, 0, 0);
    CONSTANT(13, captureWidth, captureHeight, 1, 1);
    CONSTANT(14, 1, 1, 1, 1);
    bindScreenCapture();
    SetVertexShader(camouflageShader);
    for (i = 0; i < groupCount; ++i) {
        groups[i].bind(device);
        groups[i].draw(device, detail, CullCounterClockwise, -1);
    }
    SetTexture(0, 0);
    restoreModelStates(device);
    SetStageState(0, AddressU, Wrap);
    SetStageState(0, AddressV, Wrap);
}

void Model::drawShadowVolume()
{
    int i, index;
    float reach;
    if (!drawEnabled)
        return;
    if (detail)
        return;
    setShadowDirection(&actorLights, &world);
    if (depth < 100.0f)
        return;
    uploadPalette();
    reach = 400.0f;
    CONSTANT(4, 0, 0.5f, 1, reach);
    SetVertexShaderConstant(5, &shadowDirection, 1);
    CONSTANT(6, 0, 0, 0, 0);
    for (i = 0; i < groupCount; ++i) {
        for (index = 0; index < groups[i].materialCount; ++index) {
            if (groups[i].materials[index].hidden)
                break;
        }
        if (groups[i].materials[index].hidden)
            break;
    }
    if (i >= groupCount)
        return;

    saveModelStates(device);
    SetRenderState(AlphaBlendEnable, 0);
    SetRenderState(DepthEnable, 1);
    SetRenderState(DepthWriteEnable, 0);
    SetRenderState(DepthFunction, CompareLess);
    SetRenderState(StencilEnable, 1);
    SetRenderState(StencilFunction, CompareAlways);
    SetRenderState(ShadeMode, Flat);
    SetRenderState(ColorWriteEnable, 0);
    SetVertexShader(shadowShader);
    SetTexture(0, 0);
    groups[i].bind(device);
    groups[i].materials[index].option = 1;
    SetRenderState(StencilPass, StencilIncrement);
    groups[i].drawMaterial(device, index, CullClockwise, -1);
    SetRenderState(StencilPass, StencilDecrement);
    groups[i].drawMaterial(device, index, CullCounterClockwise, -1);
    groups[i].materials[index].option = 0;
    SetRenderState(DepthFunction, CompareLessEqual);
    SetRenderState(StencilEnable, 0);
    SetRenderState(StencilPass, StencilKeep);
    SetRenderState(ShadeMode, Gouraud);
    SetRenderState(ColorWriteEnable, WriteAllColors);
    restoreModelStates(device);
}

// Draw the same streams in the optional depth pass and the color pass.
// Animated groups use two position keys with complementary weights.
#define DRAW_GROUP() \
    ModelMaterial *materials = groups[i].materials; \
    groups[i].bind(device); \
    if (materials->splitKeys) { \
        CONSTANT(17, 1.0f - blends[i].weight, blends[i].weight, 0, 0); \
        SetVertexShader(keyBlendShader); \
        SetStreamSource(0, groups[i].buffers[blends[i].from], 32); \
        SetStreamSource(2, groups[i].buffers[blends[i].to], 32); \
    } else { \
        SetVertexShader(vertexProgram); \
    } \
    groups[i].draw(device, detail, culling, textureSet)

void Model::drawMesh()
{
    updateGuestCloth();
    if (!drawEnabled)
        return;

    int i = 0;
    int index = 0;
    int culling = -1;
    int alphaBlend = 0;
    unsigned vertexProgram = actorShader;
    if (specialPose)
        vertexProgram = poseShader;
    saveModelStates(device);
    SetRenderState(DepthEnable, 1);
    SetRenderState(DepthWriteEnable, 1);
    SetRenderState(AlphaTestEnable, 1);
    SetRenderState(AlphaBlendEnable, 0);
    SetRenderState(CullMode, CullCounterClockwise);
    SetRenderState(LightingEnable, 0);
    if (lit)
        SetRenderState(AlphaReference, 127);
    if (blendMode == 1) {
        SetRenderState(AlphaBlendEnable, 1);
        SetRenderState(SourceBlend, BlendOne);
        SetRenderState(DestinationBlend, BlendOne);
        alphaBlend = 1;
    } else if (actorLights.ambient.w < 1.0f || blendMode == 2) {
        if (blendMode == 2)
            actorLights.ambient.w = 0.5f;
        SetRenderState(AlphaBlendEnable, 1);
        SetRenderState(SourceBlend, SourceAlpha);
        SetRenderState(DestinationBlend, InverseSourceAlpha);
        alphaBlend = 1;
    }
    updateDetail();
    if (detail >= 2 && !fullShader)
        vertexProgram = distantShader;
    uploadPalette();

    ApiMatrix lightWorld = world;
    lightWorld.rows[3].x += rootPosition.x;
    lightWorld.rows[3].y += rootPosition.y;
    lightWorld.rows[3].z += rootPosition.z;
    transformModelLights(&actorLights, &lightWorld);
    GetTransform(ViewSlot, &modelViewTransform);
    ApiVector4 eye(modelViewTransform.rows[3].x, modelViewTransform.rows[3].y,
                   modelViewTransform.rows[3].z, 1);
    apiInverse(&modelViewTransform, 0, &world);
    apiTransform4(&eye, &eye, &modelViewTransform);
    eye.w = actorLights.specular;
    CONSTANT(4, 0, 0.5f, 1, 1);
    SetVertexShaderConstant(5, &actorLights.ambient, 1);
    SetVertexShaderConstant(6, &eye, 1);
    SetVertexShaderConstant(7, &actorLights.colors[0], 1);
    SetVertexShaderConstant(8, &actorLights.positions[0], 1);
    SetVertexShaderConstant(9, &actorLights.colors[1], 1);
    SetVertexShaderConstant(10, &actorLights.positions[1], 1);
    SetVertexShaderConstant(11, &actorLights.colors[2], 1);
    SetVertexShaderConstant(12, &actorLights.positions[2], 1);
    CONSTANT(16, 27, 30, 0, 0);

    if (alphaBlend || depthPass) {
        SetRenderState(ShadeMode, Flat);
        SetRenderState(ColorWriteEnable, 0);
        for (i = 0; i < groupCount; ++i) {
            DRAW_GROUP();
        }
        SetRenderState(ShadeMode, Gouraud);
        SetRenderState(ColorWriteEnable, WriteAllColors);
        SetRenderState(DepthWriteEnable, 0);
    }
    for (i = 0; i < groupCount; ++i) {
        DRAW_GROUP();
        visible = 1;
    }
    restoreModelStates(device);
    if (showAxes)
        drawJointAxes();
    drawAttachments();
}
