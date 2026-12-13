#include "explosion.h"
#include "cut_quad.h"
#include "linkage.h"
#include "screen.h"
#include "view.h"

DATA_SECTION Vec4 explosionCorners[4] = {
    {-16, 0, 0, 1}, {16, 0, 0, 1}, {-32, 10, 0, 1}, {32, 10, 0, 1}
};

DATA_SECTION Vec4 explosionVelocity[4] = {
    {0.8f, 3, 0, 1}, {-0.8f, 3, 0, 1}, {1.8f, 7, 0, 1}, {-1.8f, 7, 0, 1}
};

#define START_LIFE 45
#define LATE_LINES 0
#define UPDATE_LINES updateExplosionLines
#define DRAW_LINES drawExplosionLines
#include "explosion_lines.inl"

#define START_LIFE 85
#define LATE_LINES 1
#define UPDATE_LINES updateExplosionLateLines
#define DRAW_LINES drawExplosionLateLines
#include "explosion_lines.inl"

void renderExplosionLine(ExplosionLine *line, int index, int late)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 origin(0, 0, 0, 1);
    TexturedPoint points[4];
    effectView(effectViewIndex, &viewMatrix);
    apiIdentity(&world);
    points[0].x = FLOAT_COMPONENT(line->corners[0].x);
    points[1].x = FLOAT_COMPONENT(line->corners[1].x);
    points[2].x = FLOAT_COMPONENT(line->corners[2].x);
    points[3].x = FLOAT_COMPONENT(line->corners[3].x);
    points[0].y = -line->corners[0].y;
    points[1].y = -line->corners[1].y;
    points[2].y = -line->corners[2].y;
    points[3].y = -line->corners[3].y;
    points[0].z = FLOAT_COMPONENT(line->corners[0].z);
    points[1].z = FLOAT_COMPONENT(line->corners[1].z);
    points[2].z = FLOAT_COMPONENT(line->corners[2].z);
    points[3].z = FLOAT_COMPONENT(line->corners[3].z);
    if (!late) {
        points[0].u = points[2].u = 192.0f / 256;
        points[1].u = points[3].u = 223.0f / 256;
    } else {
        points[0].u = points[2].u = 128.0f / 256;
        points[1].u = points[3].u = 159.0f / 256;
    }
    points[0].v = points[1].v = 31.0f / 256;
    points[2].v = points[3].v = 0;
    points[0].color = points[1].color = points[2].color = points[3].color =
        (unsigned(line->alpha) << 24) | 0xffffff;
    origin.x = (points[0].x + points[1].x + points[2].x + points[3].x) / 4;
    origin.y = (points[0].y + points[1].y + points[2].y + points[3].y) / 4;
    origin.z = (points[0].z + points[1].z + points[2].z + points[3].z) / 4;
    origin.w = 1;
    QUEUE_EFFECT_QUAD(effectViewIndex, world, viewMatrix, origin, points, drawTextureQuad<BlendOne>, 6, return);
}
