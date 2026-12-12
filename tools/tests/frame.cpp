// Frame order and camera routing through real stage, model and effect queues.
#include "controller.h"
#include "effect_queue.h"
#include "environment.h"
#include "model.h"
#include "model_frame.h"
#include "render.h"
#include "screen.h"
#include <cassert>
#include <cstring>
#include <string>

int sessionConnected, sessionHost, onlineEnabled;
unsigned demoFlags, displayFlags;
ViewState primaryView, secondaryView;
ViewState *activeView;
Matrix4 identity;
Camera cameras[4];
Camera *primaryCamera = cameras, *secondaryCamera = cameras + 1;
void *graphicsDevice;
FogColorBytes savedFogColor = {0x12, 0x34, 0x56, 0xab};
extern char debugText[256];

static std::string calls;
static Viewport port;
static const Matrix4 *projectionSlot, *viewSlot;
static unsigned states[160], stages[32];
static bool split;

ApiMatrix::ApiMatrix() {}
ApiVector3::ApiVector3(float x, float y, float z) : x(x), y(y), z(z) {}
void Model::drawJointAxes() { assert(false); }
void applyBufferScale() {}
void flushModelPass() {}
void drawStageCloth() { calls += 'C'; }
void updateHostFrame() { calls += 'H'; }
void drawRemoteEffects() { assert(!sessionHost && remoteEffectCount == 32); calls += 'R'; }

static void verifyView(int index)
{
    assert(viewSlot == (index ? &secondViewMatrix : &firstViewMatrix));
    assert(projectionSlot == (index ? &secondProjection : &firstProjection));
    assert(port.width == (split ? 320 : 640) && port.x == (split && index ? 320 : 0));
}

static void recordDraw(char kind, int index)
{
    verifyView(index);
    calls += kind;
    calls += '0' + index;
}

static void recordModel(char kind)
{
    assert(drawCamera == (modelView ? secondaryCamera : primaryCamera));
    assert(activeView == (modelView ? &secondaryView : &primaryView));
    recordDraw(kind, modelView);
}

void drawStageBackground(int id)
{
    recordDraw('B', id == 2);
    assert(id == ((split || sessionConnected) ? (viewSlot == &firstViewMatrix ? 1 : 2) : 0));
}

void StageMesh::draw() { recordModel('S'); }

void StageMesh::drawDeferred(unsigned group, unsigned part)
{
    assert(group == 2 && part == 5);
    recordDraw('D', sessionConnected && !sessionHost);
}

void renderLegacyModel(ModelLighting *, int mode) { assert(mode == 2); recordModel('L'); }
void renderActorModel(ModelLighting *model, int mode)
{
    assert(mode == 3 && (model->flags & (0x100 << modelView)));
    recordModel('A');
}

static void drawTestEffect(int view, unsigned offset)
{
    assert(offset == 0 && readyEffects[view] == 1);
    recordDraw('E', view);
}

int SetViewport(const Viewport *vp)
{
    assert(vp->height == 480 && vp->y == 0 && vp->minDepth == 0 && vp->maxDepth == 1);
    port = *vp;
    return 0;
}

int SetTransform(TransformSlot slot, const Matrix4 *matrix)
{
    (slot == ViewSlot ? viewSlot : projectionSlot) = matrix;
    return 0;
}

int Clear(unsigned count, const void *rects, unsigned flags, unsigned color, float depth, unsigned stencil)
{
    assert(!count && !rects && depth == 1 && !stencil);
    if (flags == 0xf1) {
        assert(color == 0xab123456);
        calls += 'F';
    } else {
        assert(flags == 2 && !color && port.width == 640 && !states[StencilEnable]);
        calls += 'Z';
    }
    return 0;
}

int GetRenderState(RenderState id, unsigned *value) { *value = states[id]; return 0; }
int SetRenderState(RenderState id, unsigned value) { states[id] = value; return 0; }
int GetStageState(unsigned, StageState id, unsigned *value) { *value = stages[id]; return 0; }
int SetStageState(unsigned, StageState id, unsigned value) { stages[id] = value; return 0; }
int SetTexture(unsigned, Texture *texture) { assert(!texture); return 0; }
int SetVertexShader(unsigned format) { assert(format == ColorFormat); return 0; }
int DrawPrimitiveUP(unsigned type, unsigned count, const void *vertices, unsigned stride)
{
    assert(type == TriangleStrip && count == 2 && stride == 20 && states[StencilEnable]);
    assert(states[StencilFunction] == CompareLess && !states[DepthEnable]);
    struct Vertex { float x, y, z, w; unsigned color; } v[4];
    std::memcpy(v, vertices, sizeof(v));
    for (int i = 0; i < 4; ++i) {
        assert(v[i].color == 0x70040404 && v[i].z == 0 && v[i].w == 1);
        assert(v[i].x == (i / 2) * 640 && v[i].y == (i % 2) * 480);
    }
    calls += 'Q';
    return 0;
}

static void frame(int connected, int host, bool twoViews, const char *expected)
{
    calls.clear();
    sessionConnected = onlineEnabled = connected;
    sessionHost = host;
    split = twoViews && !connected;
    gameFlags = GamePaused | (twoViews ? SplitScreen : 0);
    displayFlags = 64;
    modelDrawFlags = 0x100;
    StageMesh mesh = {}, unloaded = {};
    mesh.loaded = 1;
    StageDrawNode stage;
    initStageDraw(&stage, &mesh);
    submitModelNode(&stage, 0x1000);
    deferredStage.reset();
    deferredStage.enqueue(&mesh, 2, 5);
    for (int i = 0; i < 10; ++i)
        deferredStage.enqueue(&unloaded, 1, 0);
    assert(deferredStage.count == 10);

    ModelLighting legacy = {}, first = {}, second = {};
    legacy.drawType = 1;
    legacy.unknown38 = &mesh;
    first.drawType = second.drawType = 13;
    first.flags = 0x100;
    second.flags = twoViews ? 0x200 : 0x100;
    submitModelNode(&legacy, 0x2002);
    submitModelNode(&first, 0x4003);
    submitModelNode(&second, 0x4003);
    for (int i = 0; i < 33; ++i)
        queueRemoteEffect(&first, 73 + i);
    assert(remoteEffectCount == 32 && remoteEffectIds[31] == 104);
    for (int i = 0; i < 2; ++i) {
        beginEffect(i);
        appendEffectWord(EFFECT_ADDRESS(drawTestEffect));
        endEffect();
    }
    modelHighlight = 0;
    drawModelFrame();
    assert(calls == expected && !std::strcmp(debugText, "4 / 4"));
    assert(modelHighlight == !connected && !modelDrawFlags);
    assert(port.width == 640 && !port.x && !deferredStage.count);
    assert(!modelDrawRequests && !remoteEffectCount && !effectCount[0] && !effectCount[1]);
    assert(stage.drawType == 11 && legacy.drawType == 1 && first.drawType == 13 && second.drawType == 13);
}

int main()
{
    assert((unsigned long)drawTestEffect <= 0xffffffff);
    initModelDrawList();
    frame(0, 0, false, "FB0S0CL0QZA0A0D0E0H");
    frame(0, 0, true, "FB0B1S0CS1CL0L1QZA0A1D0E0E1H");
    frame(1, 1, true, "FB0S0CL0QZA0D0E0H");
    frame(1, 0, true, "FB1S1CL1QZA1RD1E1H");
}
