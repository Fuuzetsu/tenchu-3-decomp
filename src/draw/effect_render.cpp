#include "effect_render.h"
#include "draw_queue.h"
#include "screen_capture.h"

// The final word of a variable-size command gives the vertex or primitive count.
#define COMMAND(i) EFFECT_WORDS(view)[offset + (i)]
#define LAST_WORD EFFECT_WORDS(view)[offset + COMMAND(0).bits - 1].bits
#define MATRIX(i) ((const Matrix4 *)&COMMAND(i))

#define SOLID_COLOR()                                \
    SetStageState(0, AlphaOp, SelectArg2);           \
    SetStageState(0, ColorOp, SelectArg2)
#define RESTORE_COLOR()                              \
    SetStageState(0, AlphaOp, Modulate2x);           \
    SetStageState(0, ColorOp, Modulate)

// Textured commands insert a texture index ahead of the vertex format.
// Each transform occupies 16 words. The vertex stream follows immediately.
#define DRAW_GEOMETRY(type, count, dest, format, vertices)                  \
    SetRenderState(SourceBlend, SourceAlpha);                               \
    SetRenderState(DestinationBlend, dest);                                 \
    SetVertexShader(COMMAND(format).bits);                                  \
    SetTransform(WorldSlot, MATRIX(format + 2));                            \
    DrawPrimitiveUP(type, count, &COMMAND(vertices), COMMAND(format + 1).bits)

#define DRAW_SOLID(type, count, dest) DRAW_GEOMETRY(type, count, dest, 3, 21)
#define DRAW_TEXTURE(type, count, dest) DRAW_GEOMETRY(type, count, dest, 4, 22)

template <int Primitive, int Destination>
void drawSolidList(int view, unsigned offset)
{
    unsigned count = LAST_WORD;
    if (!count)
        return;
    SetTexture(0, 0);
    SOLID_COLOR();
    DRAW_SOLID(Primitive, count, Destination);
    RESTORE_COLOR();
}

template <int Primitive, int Destination>
void drawSolidFace(int view, unsigned offset)
{
    SetTexture(0, 0);
    SOLID_COLOR();
    DRAW_SOLID(Primitive, Primitive == TriangleList ? 1 : 2, Destination);
    RESTORE_COLOR();
}

// The collision overlay writes depth for the duration of the triangle.
void submitDebugTriangle(int view, unsigned offset)
{
    SetTexture(0, 0);
    SetRenderState(DepthWriteEnable, 1);
    SOLID_COLOR();
    DRAW_SOLID(TriangleList, 1, InverseSourceAlpha);
    RESTORE_COLOR();
    SetRenderState(DepthWriteEnable, 0);
}

void drawSolidStrip(int view, unsigned offset)
{
    unsigned count = LAST_WORD;
    if (count < 3)
        return;
    SetTexture(0, 0);
    SOLID_COLOR();
    DRAW_SOLID(TriangleStrip, count - 2, BlendOne);
    RESTORE_COLOR();
}

#define USE_CAPTURE()                               \
    bindScreenCapture();                            \
    SetStageState(0, AddressU, Clamp);              \
    SetStageState(0, AddressV, Clamp);              \
    SetStageState(0, AlphaOp, SelectArg2)
#define RELEASE_CAPTURE()                           \
    SetStageState(0, AlphaOp, Modulate2x);          \
    SetStageState(0, AddressU, Wrap);               \
    SetStageState(0, AddressV, Wrap);               \
    SetTexture(0, 0)

template <int Primitive, int Destination>
void drawCaptureMesh(int view, unsigned offset)
{
    unsigned count = LAST_WORD;
    if (count < 3)
        return;
    USE_CAPTURE();
    DRAW_SOLID(Primitive, count - 2, Destination);
    RELEASE_CAPTURE();
}

void drawCaptureQuad(int view, unsigned offset)
{
    USE_CAPTURE();
    DRAW_SOLID(TriangleStrip, 2, InverseSourceAlpha);
    RELEASE_CAPTURE();
}

template <int Primitive, int Destination>
void drawTextureMesh(int view, unsigned offset)
{
    unsigned count = LAST_WORD;
    if (count < 3)
        return;
    drawQueue.bindBase(COMMAND(3).bits);
    DRAW_TEXTURE(Primitive, count - 2, Destination);
}

template <int Destination>
void drawTextureQuad(int view, unsigned offset)
{
    drawQueue.bindBase(COMMAND(3).bits);
    DRAW_TEXTURE(TriangleStrip, 2, Destination);
}

void drawOverlayQuad(int view, unsigned offset)
{
    drawQueue.bindBase(COMMAND(3).bits);
    SetRenderState(DepthEnable, 0);
    DRAW_TEXTURE(TriangleStrip, 2, BlendOne);
    SetRenderState(DepthEnable, 1);
}

void subtractTextureQuad(int view, unsigned offset)
{
    drawQueue.bindBase(COMMAND(3).bits);
    SetRenderState(BlendOperation, ReverseSubtract);
    DRAW_TEXTURE(TriangleStrip, 2, BlendOne);
    SetRenderState(BlendOperation, Add);
}

void subtractOverlayQuad(int view, unsigned offset)
{
    drawQueue.bindBase(COMMAND(3).bits);
    SetRenderState(DepthEnable, 0);
    SetRenderState(BlendOperation, ReverseSubtract);
    DRAW_TEXTURE(TriangleStrip, 2, BlendOne);
    SetRenderState(BlendOperation, Add);
    SetRenderState(DepthEnable, 1);
}

template <int Destination>
void drawTextureQuads(int view, unsigned offset)
{
    unsigned count = LAST_WORD;
    if (!count)
        return;
    drawQueue.bindBase(COMMAND(3).bits);
    DRAW_TEXTURE(QuadList, count, Destination);
}

void subtractTextureQuads(int view, unsigned offset)
{
    unsigned count = LAST_WORD;
    if (!count)
        return;
    drawQueue.bindBase(COMMAND(3).bits);
    SetRenderState(BlendOperation, ReverseSubtract);
    DRAW_TEXTURE(QuadList, count, BlendOne);
    SetRenderState(BlendOperation, Add);
}

template <int Destination>
void drawOrthoTexture(int view, unsigned offset)
{
    ApiMatrix projection;
    drawQueue.bindBase(COMMAND(3).bits);
    effectOrtho(view, &projection);
    SetTransform(ProjectionSlot, &projection);
    DRAW_TEXTURE(TriangleStrip, 2, Destination);
    effectProjection(view, &projection);
    SetTransform(ProjectionSlot, &projection);
}

template <int Destination>
void drawOrthoColor(int view, unsigned offset)
{
    ApiMatrix projection;
    SetTexture(0, 0);
    effectOrtho(view, &projection);
    SetTransform(ProjectionSlot, &projection);
    SOLID_COLOR();
    DRAW_SOLID(TriangleStrip, 2, Destination);
    RESTORE_COLOR();
    effectProjection(view, &projection);
    SetTransform(ProjectionSlot, &projection);
}

void drawTrailStrip(int view, unsigned offset)
{
    int segments = LAST_WORD;
    --segments;
    if (segments <= 0)
        return;
    drawQueue.bindBase(231);
    DRAW_TEXTURE(LineStrip, segments, InverseSourceAlpha);
}

void drawTransformedQuads(int view, unsigned offset)
{
    unsigned count = LAST_WORD;
    if (!count)
        return;
    drawQueue.bindBase(COMMAND(3).bits);
    SetStageState(0, TextureTransformFlags, 2);
    SetTransform(TextureSlot0, MATRIX(22));
    DRAW_GEOMETRY(QuadList, count, InverseSourceAlpha, 4, 38);
    SetStageState(0, TextureTransformFlags, 0);
}

template void drawSolidList<PointList, BlendOne>(int, unsigned);
template void drawSolidList<LineList, BlendOne>(int, unsigned);
template void drawSolidList<PointList, InverseSourceAlpha>(int, unsigned);
template void drawSolidFace<TriangleList, BlendOne>(int, unsigned);
template void drawSolidFace<TriangleStrip, BlendOne>(int, unsigned);
template void drawSolidFace<TriangleList, InverseSourceAlpha>(int, unsigned);
template void drawCaptureMesh<TriangleFan, BlendOne>(int, unsigned);
template void drawCaptureMesh<TriangleStrip, BlendOne>(int, unsigned);
template void drawCaptureMesh<TriangleFan, InverseSourceAlpha>(int, unsigned);
template void drawCaptureMesh<TriangleStrip, InverseSourceAlpha>(int, unsigned);
template void drawTextureMesh<TriangleFan, BlendOne>(int, unsigned);
template void drawTextureMesh<TriangleStrip, BlendOne>(int, unsigned);
template void drawTextureMesh<TriangleFan, InverseSourceAlpha>(int, unsigned);
template void drawTextureMesh<TriangleStrip, InverseSourceAlpha>(int, unsigned);
template void drawTextureQuad<BlendOne>(int, unsigned);
template void drawTextureQuad<InverseSourceAlpha>(int, unsigned);
template void drawTextureQuads<BlendOne>(int, unsigned);
template void drawTextureQuads<InverseSourceAlpha>(int, unsigned);
template void drawOrthoTexture<BlendOne>(int, unsigned);
template void drawOrthoTexture<InverseSourceAlpha>(int, unsigned);
template void drawOrthoColor<BlendOne>(int, unsigned);
template void drawOrthoColor<InverseSourceAlpha>(int, unsigned);
