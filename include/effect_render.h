#pragma once

#include "effect_queue.h"
#include "render.h"

template <int Primitive, int Destination>
void drawSolidList(int view, unsigned offset);
template <int Primitive, int Destination>
void drawSolidFace(int view, unsigned offset);
void drawSolidStrip(int view, unsigned offset);
void submitDebugTriangle(int view, unsigned offset);
void drawCylinder(const Vec4 *center, float height, float radius, unsigned color, int mode);

template <int Primitive, int Destination>
void drawCaptureMesh(int view, unsigned offset);
void drawCaptureQuad(int view, unsigned offset);
template <int Primitive, int Destination>
void drawTextureMesh(int view, unsigned offset);

template <int Destination>
void drawTextureQuad(int view, unsigned offset);
void drawOverlayQuad(int view, unsigned offset);
void subtractTextureQuad(int view, unsigned offset);
void subtractOverlayQuad(int view, unsigned offset);
template <int Destination>
void drawTextureQuads(int view, unsigned offset);
void subtractTextureQuads(int view, unsigned offset);
template <int Destination>
void drawOrthoTexture(int view, unsigned offset);
template <int Destination>
void drawOrthoColor(int view, unsigned offset);
void drawTrailStrip(int view, unsigned offset);
void drawTransformedQuads(int view, unsigned offset);

struct TexturedPoint;
struct PacketCursor;
void setBillboard(const Vec4 *position, const TexturedPoint *vertices);
void drawBillboard(int viewport);
void queueTrail(const Vec4 *start, const Vec4 *end);
PacketCursor *appendTrailVertex(PacketCursor *cursor, const Vec4 *position, int u, int v,
                                int *written, void *unused);
