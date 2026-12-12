#include "controller.h"
#include "effect_queue.h"
#include "environment.h"
#include "linkage.h"
#include "model.h"
#include "model_frame.h"
#include "model_render.h"
#include "screen.h"
#include "screen_capture.h"

extern "C" int sprintf(char *dest, const char *format, ...);
extern void *graphicsDevice;
void flushModelPass();
void drawStageBackground(int view);
void drawRemoteEffects();
void updateHostFrame();

DATA_SECTION char debugText[256] = {};
DATA_SECTION unsigned short modelDrawFlags = 0;
DATA_SECTION unsigned short previousModelId = 0;
DATA_SECTION Camera *drawCamera = 0;
DATA_SECTION short highlightPhase = 0;
DATA_SECTION short firstModelBuffer = 0;
DATA_SECTION int modelBufferIndex = 0;
DATA_SECTION short modelPass = 0;
DATA_SECTION int modelPacketOffset = 0;
DATA_SECTION int modelPacketStride = 0;
DATA_SECTION int modelPacketBank = 0;
DATA_SECTION int modelPacketCursor = 0;
DATA_SECTION int modelPacketStart = 0;
DATA_SECTION int maxModelPacketBytes = 0;
DATA_SECTION int modelAxesMode = 0;

struct ViewDrawNode : ModelDrawNode {
    unsigned char unknown10[0xf8];
    unsigned flags;
};

enum { SingleView, SplitViews, NetworkView };

#define SET_VIEWPORT(port, left, sizeX) \
    (port).minDepth = 0.0f; \
    (port).maxDepth = 1.0f; \
    (port).width = (sizeX); \
    (port).height = 480; \
    (port).x = (left); \
    (port).y = 0; \
    SetViewport(&(port))

#define RIGHT_VIEWPORT(port) \
    (port).x = 320; \
    (port).y = 0; \
    SetViewport(&(port))

#define MODEL_TRANSFORMS(which) \
    SetTransform(ProjectionSlot, &which##Projection); \
    SetTransform(ViewSlot, &which##ViewMatrix)

#define EFFECT_TRANSFORMS(which) \
    SetTransform(ViewSlot, &which##ViewMatrix); \
    SetTransform(ProjectionSlot, &which##Projection)

void drawModelFrame()
{
    struct {
        int red, green, blue, alpha;
        int stagePass, layout, shaded;
        short unused, padding;
        ModelDrawNode *other;
        ViewDrawNode *views;
        ModelLighting *actor, *legacy;
        int unusedCount;
        ModelDrawNode *node;
    } draw;
    int total;
    Viewport vp;

    draw.node = &drawHead;
    draw.unusedCount = 0;
    draw.legacy = 0;
    draw.actor = 0;
    draw.views = 0;
    draw.other = 0;
    draw.unused = 0;
    draw.shaded = 0;
    if (isSessionConnected())
        draw.layout = NetworkView;
    else
        draw.layout = !!(gameFlags & SplitScreen);
    draw.stagePass = 1;
    previousModelId = 0x800;
    if (!(gameFlags & GamePaused)) {
        highlightPhase += 4;
        if (highlightPhase > 280)
            highlightPhase = -20;
    } else {
        draw.red = draw.green = draw.blue = draw.alpha = 180;
    }
    total = modelDrawRequests - skippedModels;
    if (displayFlags & 64)
        sprintf(debugText, "%d / %d", total, modelDrawRequests);
    modelBufferIndex = firstModelBuffer = 0;
    modelPass = 0;
    lastModelId = -1;
    modelView = 0;
    activeView = &primaryView;
    Clear(0, 0, ClearColor | 1, ((savedFogColor.a & 255) << 24) |
          ((savedFogColor.r & 255) << 16) | ((savedFogColor.g & 255) << 8) |
          (savedFogColor.b & 255), 1.0f, 0);
    applyBufferScale();
    captureEffectCounts();
    flushModelPass();

    if (draw.layout == SplitViews) {
        SET_VIEWPORT(vp, 0, 320);
        MODEL_TRANSFORMS(first);
        drawStageBackground(1);
        SET_VIEWPORT(vp, 320, 320);
        MODEL_TRANSFORMS(second);
        drawStageBackground(2);
    } else if (draw.layout == SingleView) {
        SET_VIEWPORT(vp, 0, 640);
        MODEL_TRANSFORMS(first);
        drawStageBackground(0);
    } else {
        SET_VIEWPORT(vp, 0, 640);
        if (isSessionHost()) {
            MODEL_TRANSFORMS(first);
            drawStageBackground(1);
        } else {
            MODEL_TRANSFORMS(second);
            drawStageBackground(2);
        }
    }
    modelPacketCursor = (modelPacketOffset + (modelPacketBank ? modelPacketStride : 0)) | 0x30000000;
    modelPacketStart = modelPacketCursor;

    while (draw.node != (ModelDrawNode *)-1) {
        switch (draw.node->drawType & 255) {
        case 1:
            draw.legacy = (ModelLighting *)draw.node;
            if (draw.stagePass)
                draw.stagePass = 0;
            if (!onlineSessionActive()) {
                if (draw.legacy->highlighted)
                    setModelHighlight(highlightPhase, draw.red, draw.green, draw.blue, draw.alpha);
                else
                    modelHighlight = 0;
            }
            if (draw.layout == SplitViews) {
                SET_VIEWPORT(vp, 0, 320);
                MODEL_TRANSFORMS(first);
                drawCamera = primaryCamera;
                activeView = &primaryView;
                modelView = 0;
                renderLegacyModel(draw.legacy, draw.node->drawMode & 3);
                RIGHT_VIEWPORT(vp);
                MODEL_TRANSFORMS(second);
                drawCamera = secondaryCamera;
                activeView = &secondaryView;
                modelView = 1;
                renderLegacyModel(draw.legacy, draw.node->drawMode & 3);
            } else if (draw.layout == SingleView) {
                drawCamera = primaryCamera;
                if (!(modelDrawFlags & 1))
                    renderLegacyModel(draw.legacy, draw.node->drawMode & 3);
                if (displayFlags & 0x10000)
                    drawModelAxes(draw.legacy, modelAxesMode);
            } else {
                if (isSessionHost()) {
                    SetViewport(&vp);
                    MODEL_TRANSFORMS(first);
                    drawCamera = primaryCamera;
                    activeView = &primaryView;
                    modelView = 0;
                    renderLegacyModel(draw.legacy, draw.node->drawMode & 3);
                } else {
                    MODEL_TRANSFORMS(second);
                    drawCamera = secondaryCamera;
                    activeView = &secondaryView;
                    modelView = 1;
                    renderLegacyModel(draw.legacy, draw.node->drawMode & 3);
                }
            }
            break;
        case 2:
            previousModelId = 0x800;
            draw.legacy = (ModelLighting *)draw.node;
            if (draw.layout) {
                if (draw.legacy->flags & 0x100) {
                    activeView = &primaryView;
                    drawCamera = primaryCamera;
                    modelView = 0;
                }
                if (draw.legacy->flags & 0x200) {
                    activeView = &secondaryView;
                    drawCamera = secondaryCamera;
                    modelView = 1;
                }
            } else {
                drawCamera = primaryCamera;
            }
            break;
        case 3:
            previousModelId = 0x800;
            draw.views = (ViewDrawNode *)draw.node;
            if (draw.layout) {
                if (draw.views->flags & 0x100)
                    modelView = 0;
                if (draw.views->flags & 0x200)
                    modelView = 1;
            }
            break;
        case 5:
            // Layer marker. The empty test preserves the separate case in VC7.1.
            if (draw.node->drawMode) {}
            break;
        case 11:
            previousModelId = 0x800;
            if (!draw.stagePass)
                draw.stagePass = 1;
            if (!(modelDrawFlags & 4)) {
                if (draw.layout == SplitViews) {
                    SET_VIEWPORT(vp, 0, 320);
                    MODEL_TRANSFORMS(first);
                    activeView = &primaryView;
                    drawCamera = primaryCamera;
                    modelView = 0;
                    drawStageMesh(draw.node, draw.node->drawMode);
                    RIGHT_VIEWPORT(vp);
                    MODEL_TRANSFORMS(second);
                    activeView = &secondaryView;
                    drawCamera = secondaryCamera;
                    modelView = 1;
                    drawStageMesh(draw.node, draw.node->drawMode);
                } else if (draw.layout == SingleView) {
                    drawCamera = primaryCamera;
                    drawStageMesh(draw.node, draw.node->drawMode);
                } else {
                    if (isSessionHost()) {
                        MODEL_TRANSFORMS(first);
                        drawCamera = primaryCamera;
                        activeView = &primaryView;
                        modelView = 0;
                        drawStageMesh(draw.node, draw.node->drawMode);
                    } else {
                        MODEL_TRANSFORMS(second);
                        drawCamera = secondaryCamera;
                        activeView = &secondaryView;
                        modelView = 1;
                        drawStageMesh(draw.node, draw.node->drawMode);
                    }
                }
            }
            break;
        case 13:
            draw.actor = (ModelLighting *)draw.node;
            if (!draw.shaded) {
                SET_VIEWPORT(vp, 0, 640);
                SetStageState(0, AlphaOp, Modulate);
                SetStageState(0, ColorOp, Modulate);
                SetRenderState(AlphaBlendEnable, 1);
                SetRenderState(DestinationBlend, InverseSourceAlpha);
                drawStencilShade(graphicsDevice, 0x70040404);
                flushModelPass();
                Clear(0, 0, 2, 0, 1.0f, 0);
                draw.shaded = 1;
            }
            if (draw.stagePass)
                draw.stagePass = 0;
            if (draw.layout == SplitViews) {
                SET_VIEWPORT(vp, 0, 320);
                MODEL_TRANSFORMS(first);
                if (draw.actor->flags & 0x100) {
                    drawCamera = primaryCamera;
                    activeView = &primaryView;
                    modelView = 0;
                    renderActorModel(draw.actor, draw.node->drawMode & 3);
                }
                RIGHT_VIEWPORT(vp);
                MODEL_TRANSFORMS(second);
                if (draw.actor->flags & 0x200) {
                    drawCamera = secondaryCamera;
                    activeView = &secondaryView;
                    modelView = 1;
                    renderActorModel(draw.actor, draw.node->drawMode & 3);
                }
            } else if (draw.layout == SingleView) {
                drawCamera = primaryCamera;
                if (!(modelDrawFlags & 8))
                    renderActorModel(draw.actor, draw.node->drawMode & 3);
                if (displayFlags & 0x10000)
                    drawModelAxes(draw.actor, modelAxesMode);
            } else {
                if (isSessionHost()) {
                    MODEL_TRANSFORMS(first);
                    if (draw.actor->flags & 0x100) {
                        drawCamera = primaryCamera;
                        activeView = &primaryView;
                        modelView = 0;
                        renderActorModel(draw.actor, draw.node->drawMode & 3);
                    }
                } else {
                    MODEL_TRANSFORMS(second);
                    if (draw.actor->flags & 0x200) {
                        drawCamera = secondaryCamera;
                        activeView = &secondaryView;
                        modelView = 1;
                        renderActorModel(draw.actor, draw.node->drawMode & 3);
                    }
                }
            }
            break;
        case 14:
            draw.other = draw.node;
            if (draw.layout) {
                drawCamera = primaryCamera;
                activeView = &primaryView;
                modelView = 0;
                drawCamera = secondaryCamera;
                activeView = &secondaryView;
                modelView = 1;
            } else {
                drawCamera = primaryCamera;
            }
        }
        draw.node->drawType &= 255;
        draw.node = draw.node->previous;
    }

    drawHead.previous = &drawTail;
    drawTail.next = &drawHead;
    for (int i = 0; i < DrawLayers; ++i) {
        insertModelMarker(&layerMarkers[i]);
        insertModelMarker(&layerEnds[i]);
    }
    modelDrawRequests = 0;
    skippedModels = 0;
    modelDrawFlags &= ~0x100;
    if (maxModelPacketBytes < modelPacketCursor - modelPacketStart)
        maxModelPacketBytes = modelPacketCursor - modelPacketStart;

    if (isSessionConnected()) {
        if (isSessionHost()) {
            ApiMatrix view;
            ApiVector3 eye(0, 0, 0), target(0, 0, 0), up(0, 1, 0);
            Viewport port;
            SET_VIEWPORT(port, 0, 640);
            EFFECT_TRANSFORMS(first);
            deferredStage.draw();
            drawEffects(0);
        } else {
            ApiMatrix view;
            ApiVector3 eye(0, 0, 0), target(0, 0, 0), up(0, 1, 0);
            Viewport port;
            SET_VIEWPORT(port, 0, 640);
            EFFECT_TRANSFORMS(second);
            drawRemoteEffects();
            deferredStage.draw();
            drawEffects(1);
        }
    } else if (gameFlags & SplitScreen) {
        Viewport port;
        SET_VIEWPORT(port, 0, 320);
        EFFECT_TRANSFORMS(first);
        deferredStage.draw();
        drawEffects(0);
        RIGHT_VIEWPORT(port);
        EFFECT_TRANSFORMS(second);
        deferredStage.draw();
        drawEffects(1);
        SET_VIEWPORT(port, 0, 640);
    } else {
        deferredStage.draw();
        drawEffects(0);
    }
    remoteEffectCount = 0;
    resetEffectQueue();
    updateHostFrame();
}

void setModelViewport(int view)
{
    Viewport vp;
    if (view == -1) {
        SET_VIEWPORT(vp, 0, 640);
        EFFECT_TRANSFORMS(first);
    }
    if (view == 0) {
        SET_VIEWPORT(vp, 0, 320);
        MODEL_TRANSFORMS(first);
    }
    if (view == 1) {
        SET_VIEWPORT(vp, 320, 320);
        MODEL_TRANSFORMS(second);
    }
}
