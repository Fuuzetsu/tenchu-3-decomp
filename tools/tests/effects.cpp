// Replace the graphics device with assertions at its API boundary.
#include "effect_render.h"
#include "draw_queue.h"
#include "screen.h"
#include "screen_capture.h"
#include <cassert>

unsigned gameFlags, demoFlags;
int overlayFrame, overlayActive;
static int step, failAt, outstanding, clears, copies, scales;
static unsigned states[160], stage[32], format;
static Texture *bound;
static Surface *target;
static unsigned draws, expectedType, expectedCount, expectedStride, expectedBlend;
static const void *expectedVertices;
static int projectionChanges;
static bool checkHistory, checkCylinder;

ApiMatrix::ApiMatrix() {}
ApiMatrix::ApiMatrix(float a, float b, float c, float d, float e, float f, float g, float h,
                     float i, float j, float k, float l, float m, float n, float o, float p)
{
    const float values[] = {a,b,c,d, e,f,g,h, i,j,k,l, m,n,o,p};
    for (int index = 0; index < 16; ++index)
        elements[index / 4][index % 4] = values[index];
}
ApiVector4::ApiVector4() {}
ApiMatrix *apiIdentity(ApiMatrix *out)
{
    *static_cast<Matrix4 *>(out) = {};
    for (int i = 0; i < 4; ++i)
        out->elements[i][i] = 1;
    return out;
}

ApiVector4 *apiTransform4(ApiVector4 *out, const ApiVector4 *in, const Matrix4 *matrix)
{
    assert(in == out && matrix->rows[0].x == 2);
    return out;
}

template <class T>
int acquire(T **dest)
{
    static int token[7];
    if (++step == failAt)
        return -1;
    *dest = reinterpret_cast<T *>(&token[step]);
    ++outstanding;
    return 0;
}

int CreateTexture(unsigned width, unsigned height, unsigned levels, unsigned usage,
                  unsigned type, unsigned pool, Texture **dest)
{
    assert(width == (!step ? 1280 : 640) && height == 480 && levels == 1);
    assert(!usage && type == LinearARGB && !pool);
    return acquire(dest);
}
int GetSurfaceLevel(Texture *texture, unsigned level, Surface **dest)
{
    assert(!level && texture == (step == 1 ? captureTexture : historyTexture));
    return acquire(dest);
}
int GetDepthStencilSurface(Surface **dest) { return acquire(dest); }
int GetBackBuffer(unsigned, unsigned, Surface **dest) { return acquire(dest); }
unsigned releaseGraphicsResource(void *resource)
{
    assert(resource && outstanding > 0);
    return --outstanding;
}
int SetBufferScale(float x, float y)
{
    assert(x == 0.5f && y == 0.5f);
    return ++scales;
}
int CopyRects(Surface *src, const void *rects, unsigned count, Surface *dest, const void *points)
{
    assert(src == backBuffer && dest == captureSurface && !rects && !count && !points);
    return ++copies;
}
int SetRenderTarget(Surface *surface, Surface *depth)
{
    assert(depth == (surface == historySurface ? nullptr : depthSurface));
    target = surface;
    return 0;
}
int Clear(unsigned, const void *, unsigned mask, unsigned color, float depth, unsigned)
{
    assert(target == historySurface && mask == ClearColor && color == 0 && depth == 1);
    return ++clears;
}
int SetVertexShader(unsigned id) { format = id; return 0; }
int SetTexture(unsigned slot, Texture *texture) { assert(!slot); bound = texture; return 0; }
int SetTransform(TransformSlot slot, const Matrix4 *)
{
    if (slot == ProjectionSlot)
        ++projectionChanges;
    return 0;
}
int SetRenderState(RenderState key, unsigned value) { states[key] = value; return 0; }
int GetRenderState(RenderState key, unsigned *value) { *value = states[key]; return 0; }
int SetStageState(unsigned, StageState key, unsigned value) { stage[key] = value; return 0; }
int GetStageState(unsigned, StageState key, unsigned *value) { *value = stage[key]; return 0; }

int DrawPrimitiveUP(unsigned type, unsigned count, const void *vertices, unsigned stride)
{
    if (checkCylinder) {
        assert(type == TriangleList && count == 1 && format == WorldColorFormat && stride == 16);
        assert(vertices == &effectWords[effectOffsets[draws] + 21]);
        assert(!bound && states[DepthWriteEnable] && states[DestinationBlend] == InverseSourceAlpha);
        assert(states[SourceBlend] == SourceAlpha && stage[ColorOp] == SelectArg2 && stage[AlphaOp] == SelectArg2);
    } else if (checkHistory) {
        auto v = static_cast<const TextureVertex *>(vertices);
        assert(type == TriangleStrip && count == 2 && stride == 28 && format == TextureFormat);
        assert(v[0].color == 0x50ffffff && v[3].x == 640 && v[3].y == 480);
        if (!draws) {
            assert(target == historySurface && bound == captureTexture && states[AlphaBlendEnable]);
            assert(v[3].u == 640 && v[3].v == 240);
        } else {
            assert(target == backBuffer && bound == historyTexture && !states[AlphaBlendEnable]);
            assert(v[3].u == 640 && v[3].v == 480);
        }
    } else {
        assert(type == expectedType && count == expectedCount);
        assert(vertices == expectedVertices && stride == expectedStride);
        assert(states[DestinationBlend] == expectedBlend && states[SourceBlend] == SourceAlpha);
    }
    ++draws;
    return 0;
}

static void checkCapture()
{
    for (failAt = 1; failAt <= 6; ++failAt) {
        step = 0;
        initScreenCapture();
        assert(step == failAt && outstanding == 0);
        assert(!captureTexture && !captureSurface && !historyTexture && !historySurface);
        assert(!backBuffer && !depthSurface);
    }
    step = 0;
    initScreenCapture();
    assert(outstanding == 6 && captureWidth == 1280 && captureHeight == 480);
    setCaptureSize(640, 240);
    applyBufferScale();
    applyBufferScale();
    assert(scales == 1);
    demoFlags = 1;
    captureScreen();
    demoFlags = 0;
    overlayFrame = overlayActive = 1;
    captureScreen();
    overlayActive = 0;
    captureScreen();
    assert(copies == 1);
    enableHistory(50);
    enableHistory(80);
    assert(clears == 1 && target == backBuffer);
    checkHistory = true;
    drawHistory();
    disableHistory();
    drawHistory();
    checkHistory = false;
    assert(draws == 2 && !bound);
}

static void checkQueue()
{
    resetEffectQueue();
    drawScreenQuad(0xffffff, 0x40808080, 1, 1);
    assert(effectCount[0] == 1 && effectWordCount[0] == 41 && effectCount[1] == 0);
    assert(effectWords[0].bits == 41 && effectWords[2].scalar == 10000000);
    assert(effectWords[3].bits == ColorFormat && effectWords[4].bits == 20);
    assert(effectWords[5].scalar == 1 && effectWords[20].scalar == 1);
    assert(effectWords[36].scalar == 640 && effectWords[37].scalar == 480);
    assert(effectWords[38].scalar == 0 && effectWords[40].bits == 0x40808080);
    captureEffectCounts();
    drawScreenQuad(0, 0xff808080, 0, 0);
    assert(effectOffsets[1] == 41 && effectWordCount[0] == 82 && readyEffects[0] == 1);

    // The original command stores a 32-bit function address. Link this test
    // at a low fixed address and verify it before executing the command.
    assert((unsigned long)(EffectCallback)drawOrthoColor<BlendOne> == effectWords[1].bits);
    expectedVertices = &effectWords[21];
    expectedStride = 20;
    expectedType = TriangleStrip;
    expectedCount = 2;
    expectedBlend = BlendOne;
    draws = 0;
    states[LightingEnable] = 71;
    stage[AlphaArg2] = 72;
    drawEffects(0);
    assert(draws == 1 && projectionChanges == 2 && format == ColorFormat);
    assert(states[LightingEnable] == 71 && stage[AlphaArg2] == 72);

    resetEffectQueue();
    beginEffect(1);
    appendEffectWord(13);
    appendEffectFloat(4);
    endEffect();
    assert(effectWordCount[1] == 3 && effectCount[1] == 1);
    assert(EFFECT_WORDS(1)[0].bits == 3 && EFFECT_WORDS(1)[2].scalar == 4);
    assert(!effectCount[0] && effectWords[0].bits == 41);

    ApiVector4 point;
    point.x = 2;
    point.y = 0;
    point.z = 1;
    point.w = 2;
    secondProjection.rows[0].x = 2;
    gameFlags = SplitScreen;
    assert(!rejectEffect(1, point));
    point.x = 2.2f;
    assert(rejectEffect(1, point));
    point.x = 0;
    effectCount[1] = 819;
    assert(rejectEffect(1, point));
    gameFlags = 0;
    assert(!rejectEffect(1, point));
    effectWordCount[0] = 0x1cccc;
    assert(rejectEffect(1, point));
}

static void checkCallbacks()
{
    // Entries specify the callback, vertex stream offset, topology, number
    // of primitives from six inputs, blend destination and optional count.
    struct Case {
        EffectCallback render;
        unsigned first, type, count, blend, trailer;
    };
    const Case cases[] = {
        {drawSolidList<PointList, BlendOne>, 21, PointList, 6, BlendOne, 6},
        {drawSolidList<LineList, BlendOne>, 21, LineList, 6, BlendOne, 6},
        {drawSolidList<PointList, InverseSourceAlpha>, 21, PointList, 6, InverseSourceAlpha, 6},
        {drawSolidFace<TriangleList, BlendOne>, 21, TriangleList, 1, BlendOne, 0},
        {drawSolidFace<TriangleStrip, BlendOne>, 21, TriangleStrip, 2, BlendOne, 0},
        {drawSolidFace<TriangleList, InverseSourceAlpha>, 21, TriangleList, 1, InverseSourceAlpha, 0},
        {drawSolidStrip, 21, TriangleStrip, 4, BlendOne, 6},
        {drawCaptureMesh<TriangleFan, BlendOne>, 21, TriangleFan, 4, BlendOne, 6},
        {drawCaptureMesh<TriangleStrip, BlendOne>, 21, TriangleStrip, 4, BlendOne, 6},
        {drawCaptureMesh<TriangleFan, InverseSourceAlpha>, 21, TriangleFan, 4, InverseSourceAlpha, 6},
        {drawCaptureMesh<TriangleStrip, InverseSourceAlpha>, 21, TriangleStrip, 4, InverseSourceAlpha, 6},
        {drawCaptureQuad, 21, TriangleStrip, 2, InverseSourceAlpha, 0},
        {drawTextureMesh<TriangleFan, BlendOne>, 22, TriangleFan, 4, BlendOne, 6},
        {drawTextureMesh<TriangleStrip, BlendOne>, 22, TriangleStrip, 4, BlendOne, 6},
        {drawTextureMesh<TriangleFan, InverseSourceAlpha>, 22, TriangleFan, 4, InverseSourceAlpha, 6},
        {drawTextureMesh<TriangleStrip, InverseSourceAlpha>, 22, TriangleStrip, 4, InverseSourceAlpha, 6},
        {drawTextureQuad<BlendOne>, 22, TriangleStrip, 2, BlendOne, 0},
        {drawTextureQuad<InverseSourceAlpha>, 22, TriangleStrip, 2, InverseSourceAlpha, 0},
        {drawOverlayQuad, 22, TriangleStrip, 2, BlendOne, 0},
        {subtractOverlayQuad, 22, TriangleStrip, 2, BlendOne, 0},
        {subtractTextureQuad, 22, TriangleStrip, 2, BlendOne, 0},
        {drawTextureQuads<BlendOne>, 22, QuadList, 6, BlendOne, 6},
        {drawTextureQuads<InverseSourceAlpha>, 22, QuadList, 6, InverseSourceAlpha, 6},
        {subtractTextureQuads, 22, QuadList, 6, BlendOne, 6},
        {drawOrthoTexture<BlendOne>, 22, TriangleStrip, 2, BlendOne, 0},
        {drawOrthoTexture<InverseSourceAlpha>, 22, TriangleStrip, 2, InverseSourceAlpha, 0},
        {drawOrthoColor<BlendOne>, 21, TriangleStrip, 2, BlendOne, 0},
        {drawOrthoColor<InverseSourceAlpha>, 21, TriangleStrip, 2, InverseSourceAlpha, 0},
        {drawTrailStrip, 22, LineStrip, 5, InverseSourceAlpha, 6},
        {drawTransformedQuads, 38, QuadList, 6, InverseSourceAlpha, 6},
    };
    for (const Case &test : cases) {
        resetEffectQueue();
        beginEffect(1);
        appendEffectWord(EFFECT_ADDRESS(test.render));
        appendEffectFloat(100);
        if (test.first != 21)
            appendEffectWord(2);
        appendEffectWord(0x142);
        appendEffectWord(24);
        while (effectWordCount[1] < test.first + 6 * 4 * 6)
            appendEffectFloat(0);
        appendEffectWord(test.trailer);
        endEffect();
        captureEffectCounts();
        expectedVertices = &EFFECT_WORDS(1)[test.first];
        expectedType = test.type;
        expectedCount = test.count;
        expectedStride = 24;
        expectedBlend = test.blend;
        draws = 0;
        drawEffects(1);
        assert(draws == 1 && format == 0x142);
        if (test.trailer) {
            EFFECT_WORDS(1)[effectWordCount[1] - 1].bits = 0;
            drawEffects(1);
            assert(draws == 1);
        }
    }
}

static void checkTrail()
{
    resetEffectQueue();
    Vec4 first = {10, 20, 30, 1}, last = {70, 20, 30, 1};
    queueTrail(&first, &last);
    captureEffectCounts();
    EffectWord *words = EFFECT_WORDS(1);
    assert(readyEffects[1] == 1 && words[0].bits == 47 && words[46].bits == 4);
    assert(words[22].scalar == 10 && words[23].scalar == -20 && words[24].scalar == 30);
    assert(words[26].scalar == 73.0f / 256 && words[32].scalar == 49.0f / 256);
    assert(words[40].scalar == 70 && words[41].scalar == -20);
    expectedVertices = words + 22;
    expectedType = LineStrip;
    expectedCount = 3;
    expectedStride = 24;
    expectedBlend = InverseSourceAlpha;
    draws = 0;
    drawEffects(1);
    assert(draws == 1 && format == WorldTextureFormat);
}

static void checkDebugCylinder()
{
    resetEffectQueue();
    Vec4 base = {5, 6, 7, 1};
    drawCylinder(&base, -25, 3, 0x8000ff00, 0);
    assert(effectCount[0] == 60 && effectWordCount[0] == 60 * 33 && !effectCount[1]);
    for (unsigned index = 0; index < 60; ++index) {
        auto *words = &effectWords[effectOffsets[index]];
        assert(words[0].bits == 33 && words[1].bits == EFFECT_ADDRESS(submitDebugTriangle));
        assert(words[2].scalar == 0 && words[3].bits == WorldColorFormat && words[4].bits == 16);
        for (int i = 0; i < 16; ++i)
            assert(words[5 + i].scalar == (i % 5 == 0));
        for (unsigned v = 0; v < 3; ++v) {
            auto *vertex = &words[21 + 4 * v];
            float x = vertex[0].scalar - base.x, z = vertex[2].scalar - base.z;
            float distance2 = x * x + z * z;
            assert(distance2 > 8.9999f && distance2 < 9.0001f);
            assert(vertex[1].scalar == (v + (index % 2) < 2 ? -6 : 19));
            assert(vertex[3].bits == 0x8000ff00);
        }
    }
    // The final triangle closes the seam at the first point of the ring.
    assert(effectWords[21].scalar == 5 && effectWords[23].scalar == 10);
    assert(effectWords[59 * 33 + 29].scalar == 5 && effectWords[59 * 33 + 31].scalar == 10);
    captureEffectCounts();
    states[DepthWriteEnable] = 7;
    stage[AlphaOp] = 11;
    stage[ColorOp] = 19;
    draws = 0;
    checkCylinder = true;
    drawEffects(0);
    checkCylinder = false;
    assert(draws == 60 && states[DepthWriteEnable] == 7 && stage[AlphaOp] == 11 && stage[ColorOp] == 19);
}

int main()
{
    checkCapture();
    checkQueue();
    checkCallbacks();
    checkTrail();
    checkDebugCylinder();
}
