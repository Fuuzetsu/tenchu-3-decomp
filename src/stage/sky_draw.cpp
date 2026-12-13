#include "controller.h"
#include "draw_queue.h"
#include "effect_render.h"
#include "linkage.h"
#include "skill_demo.h"
#include "sky_render.h"
#include "stage.h"
#include "stage_moon.h"
#include "stage_resources.h"

DATA_SECTION int skyTextures[3] = {};
DATA_SECTION Matrix4 skyProjection[3] = {};
DATA_SECTION Matrix4 skyWorld[3] = {};
DATA_SECTION Camera *skyCamera = 0;

#define BEGIN_SKY_MESH() \
    ApiMatrix scroll, projection; \
    apiIdentity(&scroll); \
    scroll.rows[2].x = FLOAT_COMPONENT(offset); \
    GetTransform(ProjectionSlot, &projection); \
    SetTransform(TextureSlot0, &scroll); \
    SetTransform(ProjectionSlot, &skyProjection[viewport]); \
    SetTransform(WorldSlot, &skyWorld[viewport]); \
    drawQueue.bindBase(skyTextures[viewport]); \
    SetStageState(0, TextureTransformFlags, 2)

void drawSkyGrid(int viewport, float offset)
{
    BEGIN_SKY_MESH();
    SetRenderState(CullMode, CullCounterClockwise);
    SetVertexShader(WorldTextureFormat);
    DrawPrimitiveUP(QuadList, skyFaceCount, skyVertices, sizeof(TexturedPoint));
    SetStageState(0, TextureTransformFlags, 0);
    SetTransform(ProjectionSlot, &projection);
}

void drawSkyRings(int viewport, float offset)
{
    BEGIN_SKY_MESH();
    SetVertexShader(WorldTextureFormat);
    SetRenderState(CullMode, CullClockwise);
    DrawPrimitiveUP(QuadList, skyBandCount, skyVertices, sizeof(TexturedPoint));
    SetRenderState(CullMode, CullCounterClockwise);
    DrawPrimitiveUP(TriangleList, skyCapCount, &skyVertices[skyBandCount * 4], sizeof(TexturedPoint));
    SetStageState(0, TextureTransformFlags, 0);
    SetTransform(ProjectionSlot, &projection);
}

#undef BEGIN_SKY_MESH

void drawSky(int viewport)
{
    unsigned color[3], alphaState[3];
    if (demoFlags & 1)
        return;
    GetStageState(0, AlphaOp, &alphaState[0]);
    GetStageState(0, AlphaArg1, &alphaState[1]);
    GetStageState(0, AlphaArg2, &alphaState[2]);
    GetStageState(0, ColorOp, &color[0]);
    GetStageState(0, ColorArg1, &color[1]);
    GetStageState(0, ColorArg2, &color[2]);
    SetStageState(0, AlphaOp, Modulate4x);
    SetStageState(0, AlphaArg1, UseTexture);
    SetStageState(0, AlphaArg2, UseDiffuse);
    SetStageState(0, ColorOp, Modulate);
    SetStageState(0, ColorArg1, UseTexture);
    SetStageState(0, ColorArg2, UseDiffuse);
    SetRenderState(DepthWriteEnable, 0);
    SetRenderState(DepthEnable, 0);
    SetRenderState(LightingEnable, 0);
    SetRenderState(ShadeMode, Gouraud);
    if (landscapeActive)
        drawLandscape(0, viewport);
    if (skyReady) {
        if (skyIndex < 2) {
            if (skyVisibility(currentStage, 1))
                drawSkyDome(0, viewport);
        } else {
            drawSkyDome(0, viewport);
        }
    }
    SetRenderState(ShadeMode, Flat);
    if (skyReady && (skyPresets[skyIndex].flags & 2))
        drawSkyStars(0, viewport);
    if (skyReady && moonActive)
        drawBillboard(viewport);
    SetRenderState(DepthWriteEnable, 1);
    SetRenderState(DepthEnable, 1);
    SetRenderState(ShadeMode, Gouraud);
    SetStageState(0, AlphaOp, alphaState[0]);
    SetStageState(0, AlphaArg1, alphaState[1]);
    SetStageState(0, AlphaArg2, alphaState[2]);
    SetStageState(0, ColorOp, color[0]);
    SetStageState(0, ColorArg1, color[1]);
    SetStageState(0, ColorArg2, color[2]);
}

#define SKY skyPresets[skyIndex]
#define DRAW_SKY_LAYER(offset) \
    SetRenderState(AlphaBlendEnable, 1); \
    if (SKY.flags & 16) { \
        SetRenderState(AlphaBlendEnable, 1); \
        SetRenderState(DestinationBlend, BlendOne); \
    } else if (SKY.flags & 32) { \
        SetRenderState(BlendOperation, ReverseSubtract); \
        SetRenderState(AlphaBlendEnable, 1); \
        SetRenderState(DestinationBlend, BlendOne); \
    } else if (SKY.flags & 48) { \
        SetRenderState(AlphaBlendEnable, 1); \
        SetRenderState(DestinationBlend, InverseSourceAlpha); \
    } else { \
        SetRenderState(AlphaBlendEnable, 0); \
    } \
    switch (SKY.flags & 0xc0) { \
    case 0x80: break; \
    case 0x40: drawSkyRings(viewport, offset); break; \
    default: drawSkyGrid(viewport, offset); \
    }

void drawSkyDome(int layer, int viewport)
{
    float ratio;
    int i, layerCount;
    ApiVector3 bounds;
    Vec4 origin;
    if (SKY.flags & 4)
        layerCount = 2;
    else
        layerCount = 1;
    if (viewport < 2)
        skyCamera = primaryCamera;
    else
        skyCamera = secondaryCamera;
    if (skyIndex < 35) {
        skyTextures[viewport] = 10;
    } else {
        if (skyVariant) {
            if (skyVariant == 1) {
                if (stageLayout == 2)
                    skyTextures[viewport] = 15;
                else
                    skyTextures[viewport] = 134;
            } else {
                skyTextures[viewport] = 135;
            }
        } else {
            skyTextures[viewport] = 10;
        }
    }
    for (i = 0; i < layerCount; ++i) {
        apiRotateY((ApiMatrix *)&skyWorld[viewport], SKY.rotation);
        copyVector(&origin, &skyCamera->eye);
        if ((SKY.flags & 4) && i) {
            if (SKY.alternateHeight != 0.0f)
                origin.y += SKY.alternateHeight;
            else
                origin.y -= SKY.height;
            skyWorld[viewport].rows[3].x = origin.x;
            skyWorld[viewport].rows[3].y = -origin.y;
            skyWorld[viewport].rows[3].z = origin.z;
            skyWorld[viewport].rows[1].y = -1.0f;
        } else {
            origin.y += SKY.height;
            skyWorld[viewport].rows[3].x = origin.x;
            skyWorld[viewport].rows[3].y = -origin.y;
            skyWorld[viewport].rows[3].z = origin.z;
        }
        ratio = viewports[viewport].nearPlane / 500.0f;
        if (!viewport || isSessionConnected())
            bounds = ApiVector3(320.0f * ratio, 240.0f * ratio, viewports[viewport].nearPlane);
        else
            bounds = ApiVector3(160.0f * ratio, 240.0f * ratio, viewports[viewport].nearPlane);
        apiPerspectiveOffCenter((ApiMatrix *)&skyProjection[viewport], -bounds.x, bounds.x,
                                -bounds.y, bounds.y, viewports[viewport].nearPlane, viewports[viewport].farPlane);
        DRAW_SKY_LAYER(skyOffset);
        SetRenderState(BlendOperation, Add);
        if (SKY.secondScroll > 0.0f) {
            DRAW_SKY_LAYER(secondSkyOffset);
            if (SKY.flags & 32)
                SetRenderState(BlendOperation, Add);
        }
    }
}

#undef DRAW_SKY_LAYER
#undef SKY
