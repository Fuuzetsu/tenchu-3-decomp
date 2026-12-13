#include "camera_control.h"
#include "draw_queue.h"
#include "linkage.h"
#include "math_api.h"
#include "sky_render.h"

DATA_SECTION int landscapeTextures[2] = {11, 234};
DATA_SECTION int alternateLandscapeTextures[2] = {234, 11};

#define LAND landscapePresets[landscapeIndex]

void drawLandscape(int layer, int viewport)
{
    ApiMatrix base, world;
    ApiVector4 point;
    ApiMatrix projection;
    struct {
        float y, x;
        int cellSize, span, tiles, frames;
        Vec4 angles;
        TextureVertex v[4];
        int padding;
        Camera *camera;
    } s;
    int *textures;
    if (viewport != 2)
        s.camera = primaryCamera;
    else
        s.camera = secondaryCamera;
    apiIdentity(&world);
    s.v[0].z = s.v[1].z = s.v[2].z = s.v[3].z = 0.0f;
    s.v[0].rhw = s.v[1].rhw = s.v[2].rhw = s.v[3].rhw = 1.0f;
    s.v[0].color = s.v[1].color = s.v[2].color = s.v[3].color = toARGB(LAND.color);

    orbitAngles(&s.angles, &s.camera->target, &s.camera->eye);
    s.angles.x /= 3.1415927f;
    if (s.angles.y < 0.0f)
        s.angles.y += 6.2831855f;
    s.angles.y = -(s.angles.y / 6.2831855f);
    s.frames = LAND.rows * LAND.textures;
    s.tiles = LAND.repeats * s.frames;
    s.span = LAND.width * s.tiles;
    s.cellSize = 256 / LAND.rows;
    s.x = LAND.offset + s.span * s.angles.y;
    s.y = LAND.horizon * 2 + 1600.0f * s.angles.x;
    if (s.x < 0)
        s.x = s.span + s.x;
    else if (s.x >= s.span)
        s.x -= s.span;
    if (!LAND.alternateTexture)
        textures = landscapeTextures;
    else
        textures = alternateLandscapeTextures;

    struct {
        int texture, cell, frame;
        float right, left;
        int i;
        float bottom, top, offsetY, offsetX;
    } tile;
    switch (viewport) {
    case 0:
        tile.offsetX = viewports[viewport].centerX - 2048;
        break;
    case 1:
        tile.offsetX = viewports[viewport].centerX - 1888;
        break;
    case 2:
        tile.offsetX = viewports[viewport].centerX - 2208;
        break;
    }
    tile.offsetY = viewports[viewport].centerY - 2048;
    tile.top = s.y + tile.offsetY;
    tile.bottom = LAND.height * 2.0f + tile.top;
    for (tile.i = 0; tile.i < s.tiles; ++tile.i) {
        tile.left = LAND.width * tile.i + s.x + tile.offsetX;
        tile.right = LAND.width + tile.left;
        if (tile.left > 640) {
            tile.left -= s.span;
            tile.right -= s.span;
        } else if (tile.right < 0) {
            tile.left = s.span + tile.left;
            tile.right = s.span + tile.right;
        }
        if (tile.left <= 640 && tile.right >= 0) {
            tile.frame = tile.i % s.frames;
            tile.cell = tile.frame % LAND.rows;
            tile.texture = textures[0];
            s.v[0].x = s.v[2].x = tile.left;
            s.v[1].x = s.v[3].x = tile.right;
            s.v[0].y = s.v[1].y = tile.top;
            s.v[2].y = s.v[3].y = tile.bottom;
            s.v[0].u = s.v[2].u = 0.5f / 256.0f;
            s.v[1].u = s.v[3].u = 255.5f / 256.0f;
            s.v[0].v = s.v[1].v = (s.cellSize * tile.cell + 0.5f) / 256.0f;
            s.v[2].v = s.v[3].v = ((tile.cell + 1) * s.cellSize - 0.5f) / 256.0f;
            SetRenderState(AlphaTestEnable, 1);
            if (LAND.flags & 32) {
                SetRenderState(SourceBlend, SourceAlpha);
                SetRenderState(DestinationBlend, BlendOne);
            } else if (LAND.flags & 64) {
                SetRenderState(BlendOperation, ReverseSubtract);
                SetRenderState(SourceBlend, SourceAlpha);
                SetRenderState(DestinationBlend, BlendOne);
            } else if (LAND.flags & 96) {
                SetRenderState(SourceBlend, SourceAlpha);
                SetRenderState(DestinationBlend, InverseSourceAlpha);
            } else {
                SetRenderState(AlphaTestEnable, 0);
            }
            SetRenderState(CullMode, CullCounterClockwise);
            GetTransform(ProjectionSlot, &projection);
            drawQueue.bindBase(tile.texture);
            SetVertexShader(TextureFormat);
            SetTransform(WorldSlot, &world);
            SetTransform(ProjectionSlot, &skyProjection[viewport]);
            DrawPrimitiveUP(TriangleStrip, 2, s.v, sizeof(TextureVertex));
            SetTransform(ProjectionSlot, &projection);
            if (LAND.flags & 64)
                SetRenderState(BlendOperation, Add);
        }
    }
}

#undef LAND
