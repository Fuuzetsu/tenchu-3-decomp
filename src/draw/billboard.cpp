#include "effect_render.h"
#include "controller.h"
#include "draw_queue.h"
#include "linkage.h"
#include "view.h"

DATA_SECTION Vec4 billboardOrigin = {};
DATA_SECTION TexturedPoint billboardVertices[4] = {};

void setBillboard(const Vec4 *position, const TexturedPoint *vertices)
{
    copyVector(&billboardOrigin, position);
    billboardVertices[0] = vertices[0];
    billboardVertices[1] = vertices[1];
    billboardVertices[2] = vertices[2];
    billboardVertices[3] = vertices[3];
}

void drawBillboard(int viewport)
{
    ApiVector4 bounds;
    ApiMatrix projection, view, world, saved;
    int viewIndex;
    float halfWidth, nearScale;
    if (onlineSessionActive()) {
        viewIndex = viewport - 1;
        halfWidth = 320.0f;
    } else if (viewport) {
        viewIndex = viewport - 1;
        halfWidth = 160.0f;
    } else {
        viewIndex = viewport;
        halfWidth = 320.0f;
    }
    nearScale = viewports[viewport].nearPlane / 500.0f;
    bounds = ApiVector4(halfWidth * nearScale, 240.0f * nearScale, viewports[0].nearPlane, 1.0f);
    apiPerspectiveOffCenter(&projection, -bounds.x, bounds.x, -bounds.y, bounds.y,
                            viewports[viewport].nearPlane, viewports[viewport].farPlane);
    effectView(viewIndex, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].x = billboardOrigin.x;
    world.rows[3].y = -billboardOrigin.y;
    world.rows[3].z = billboardOrigin.z;
    world.rows[3].w = 1.0f;
    drawQueue.bindBase(47);
    GetTransform(ProjectionSlot, &saved);
    SetRenderState(CullMode, 0);
    SetRenderState(SourceBlend, SourceAlpha);
    SetRenderState(DestinationBlend, InverseSourceAlpha);
    SetVertexShader(WorldTextureFormat);
    SetTransform(WorldSlot, &world);
    SetTransform(ProjectionSlot, &projection);
    DrawPrimitiveUP(TriangleStrip, 2, billboardVertices, sizeof(TexturedPoint));
    SetTransform(ProjectionSlot, &saved);
}
