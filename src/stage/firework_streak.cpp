#include "explosion.h"
#include "firework_quad.h"

int drawSparkStreak(int type, const Vec4 *ends, const Vec4 *colors, int flags)
{
    ApiMatrix camera, worldMatrix;
    ApiVector4 midpoint;
    effectView(effectViewIndex, &camera);
    apiIdentity(&worldMatrix);
    float headWidth = ends[0].w * 0.5f;
    float tailWidth = ends[1].w * 0.5f;
    TexturedPoint horizontal[4], vertical[4], cap[4];
    horizontal[0].x = ends[0].x - headWidth;
    horizontal[1].x = ends[0].x + headWidth;
    horizontal[2].x = ends[1].x - tailWidth;
    horizontal[3].x = ends[1].x + tailWidth;
    horizontal[0].y = -ends[0].y;
    horizontal[1].y = -ends[0].y;
    horizontal[2].y = -ends[1].y;
    horizontal[3].y = -ends[1].y;
    vertical[0].x = FLOAT_COMPONENT(ends[0].x);
    vertical[1].x = FLOAT_COMPONENT(ends[0].x);
    vertical[2].x = FLOAT_COMPONENT(ends[1].x);
    vertical[3].x = FLOAT_COMPONENT(ends[1].x);
    vertical[0].y = -ends[0].y - headWidth;
    vertical[1].y = -ends[0].y + headWidth;
    vertical[2].y = -ends[1].y - tailWidth;
    vertical[3].y = -ends[1].y + tailWidth;
    cap[0].x = FLOAT_COMPONENT(horizontal[0].x);
    cap[1].x = FLOAT_COMPONENT(vertical[0].x);
    cap[2].x = FLOAT_COMPONENT(vertical[1].x);
    cap[3].x = FLOAT_COMPONENT(horizontal[1].x);
    cap[0].y = FLOAT_COMPONENT(horizontal[0].y);
    cap[1].y = FLOAT_COMPONENT(vertical[0].y);
    cap[2].y = FLOAT_COMPONENT(vertical[1].y);
    cap[3].y = FLOAT_COMPONENT(horizontal[1].y);
    horizontal[0].z = vertical[0].z = cap[0].z = FLOAT_COMPONENT(ends[0].z);
    horizontal[1].z = vertical[1].z = cap[1].z = FLOAT_COMPONENT(ends[0].z);
    horizontal[2].z = vertical[2].z = cap[2].z = FLOAT_COMPONENT(ends[1].z);
    horizontal[3].z = vertical[3].z = cap[3].z = FLOAT_COMPONENT(ends[1].z);

    unsigned alpha = (unsigned)(colors[0].w * 2.0f);
    if (alpha > 255)
        alpha = 255;
    unsigned tailAlpha = (unsigned)(colors[1].w * 2.0f);
    if (tailAlpha > 255)
        tailAlpha = 255;
    horizontal[0].color = horizontal[1].color =
        ((unsigned char)alpha << 24) | ((unsigned char)colors[0].x << 16) |
        ((unsigned char)colors[0].y << 8) | (unsigned char)colors[0].z;
    horizontal[2].color = horizontal[3].color =
        ((unsigned char)tailAlpha << 24) | ((unsigned char)colors[1].x << 16) |
        ((unsigned char)colors[1].y << 8) | (unsigned char)colors[1].z;
    cap[0].color = cap[1].color = cap[2].color = cap[3].color = horizontal[0].color;
    vertical[0].color = vertical[1].color = horizontal[0].color;
    vertical[2].color = vertical[3].color = horizontal[2].color;

    cap[0].u = cap[2].u = 0.5f / 256;
    cap[1].u = cap[3].u = 32.5f / 256;
    cap[0].v = cap[1].v = 128.5f / 256;
    cap[2].v = cap[3].v = 160.5f / 256;
    vertical[0].u = horizontal[0].u = 0.5f / 256;
    vertical[2].u = horizontal[2].u = 0.5f / 256;
    vertical[1].u = horizontal[1].u = 31.5f / 256;
    vertical[3].u = horizontal[3].u = 31.5f / 256;
    vertical[0].v = horizontal[0].v = vertical[1].v = horizontal[1].v = 144.5f / 256;
    vertical[2].v = horizontal[2].v = vertical[3].v = horizontal[3].v = 159.5f / 256;

    FIREWORK_QUAD(effectViewIndex, worldMatrix, camera, midpoint, horizontal, 6)
    FIREWORK_QUAD(effectViewIndex, worldMatrix, camera, midpoint, vertical, 6)
    // Retail prepares the diamond above but submits the vertical strip twice.
    FIREWORK_QUAD(effectViewIndex, worldMatrix, camera, midpoint, vertical, 6)
    return type;
}
