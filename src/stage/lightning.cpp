#include "draw_queue.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "stage.h"
#include "thunder.h"

#define PROJECT_BOLT_POINT(p, out) \
    apiTransform4(&p, &p, &camera); \
    apiTransform4(&p, &p, &clip); \
    if (p.w != 0.0f) { \
        p.x /= p.w; \
        p.y /= p.w; \
    } \
    p.x = p.x * 320.0f + 320.0f; \
    p.y = p.y * -240.0f + 240.0f; \
    out.x = FLOAT_COMPONENT(p.x); \
    out.y = FLOAT_COMPONENT(p.y); \
    out.z = 0.999999f; \
    out.rhw = 1.0f

#define APPEND_LINE_POINT(p) \
    appendEffectPosition(p.x, p.y, p.z); \
    appendEffectFloat(p.rhw); \
    appendEffectWord(p.color)

void drawThunderSegment(Thunder *bolt, int segment)
{
    ApiMatrix base, camera, clip;
    ApiVector4 p;
    int i;
    ColorVertex vertices[2];
    apiIdentity(&base);
    effectView(0, &camera);
    effectProjection(0, &clip);
    for (i = 0; i < 2; ++i) {
        p.x = FLOAT_COMPONENT(bolt->points[segment + i].x);
        p.y = -bolt->points[segment + i].y;
        p.z = FLOAT_COMPONENT(bolt->points[segment + i].z);
        p.w = 1.0f;
        PROJECT_BOLT_POINT(p, vertices[i]);
    }
    if (vertices[0].x < -160 || vertices[0].x > 800)
        return;
    if (vertices[0].y < -120 || vertices[0].y > 600)
        return;
    if (vertices[1].x < -160 || vertices[1].x > 800)
        return;
    if (vertices[1].y < -120 || vertices[1].y > 600)
        return;
    vertices[0].color = ((unsigned)bolt->alpha[segment] << 24) | 0xaaaa60;
    vertices[1].color = ((unsigned)bolt->alpha[segment + 1] << 24) | 0xaaaa60;
    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
    appendEffectFloat(0);
    appendEffectWord(ColorFormat);
    appendEffectWord(sizeof(ColorVertex));
    appendEffectMatrix(&base);
    APPEND_LINE_POINT(vertices[0]);
    APPEND_LINE_POINT(vertices[1]);
    appendEffectWord(1);
    endEffect();
}

#undef APPEND_LINE_POINT

#define FLASH_PACKET(v, depth) \
    beginEffect(0); \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>)); \
    appendEffectFloat(depth); \
    appendEffectWord(4); \
    appendEffectWord(TextureFormat); \
    appendEffectWord(sizeof(TextureVertex)); \
    appendEffectMatrix(&base); \
    APPEND_QUAD(v, APPEND_SCREEN_VERTEX); \
    endEffect()

void drawThunderFlash(Thunder *bolt)
{
    ApiMatrix base, camera;
    float bottom;
    TextureVertex points[4];
    apiIdentity(&base);
    effectView(0, &camera);
    apiInverse(&camera, 0, &camera);
    if (camera.rows[2].y > -0.5f) {
        bottom = (camera.rows[2].y + 0.5f) * 480.0f;
        if (bottom > 480.0f)
            bottom = 480.0f;
        points[0].x = points[2].x = 0.0f;
        points[1].x = points[3].x = 640.0f;
        points[0].y = points[1].y = 0.0f;
        points[2].y = points[3].y = bottom;
        points[0].z = points[1].z = points[2].z = points[3].z = 0.999999f;
        points[0].rhw = points[1].rhw = points[2].rhw = points[3].rhw = 1.0f;
        points[0].u = points[2].u = 76.5f / 256.0f;
        points[1].u = points[3].u = 83.5f / 256.0f;
        points[0].v = points[1].v = 76.5f / 256.0f;
        points[2].v = points[3].v = 83.5f / 256.0f;
        points[0].color = points[1].color = 0x80ffffff;
        points[2].color = points[3].color = 0xffffff;
        FLASH_PACKET(points, 0);
    }
}

#define GLOW_UV(x, y) \
    corners[0].u = corners[2].u = ((x) + 0.5f) / 256.0f; \
    corners[1].u = corners[3].u = ((x) + 31.5f) / 256.0f; \
    corners[0].v = corners[1].v = ((y) + 0.5f) / 256.0f; \
    corners[2].v = corners[3].v = ((y) + 31.5f) / 256.0f

void drawThunderGlow(Thunder *bolt)
{
    ApiMatrix base, camera, clip;
    ApiVector4 center, vertex;
    TextureVertex corners[4];
    int j;
    apiIdentity(&base);
    effectView(0, &camera);
    effectProjection(0, &clip);
    center = vertex = ApiVector4(0, 0, 0, 1);
    corners[0].x = bolt->points[0].x + 700;
    corners[0].y = -bolt->points[0].y;
    corners[0].z = FLOAT_COMPONENT(bolt->points[0].z);
    corners[1].x = FLOAT_COMPONENT(bolt->points[1].x);
    corners[1].y = -bolt->points[1].y;
    corners[1].z = bolt->points[1].z + 700;
    corners[2].x = FLOAT_COMPONENT(bolt->points[2].x);
    corners[2].y = -bolt->points[2].y;
    corners[2].z = bolt->points[2].z - 700;
    corners[3].x = bolt->points[3].x - 700;
    corners[3].y = -bolt->points[3].y;
    corners[3].z = FLOAT_COMPONENT(bolt->points[3].z);
    for (j = 0; j < 4; ++j) {
        center.x += corners[j].x;
        center.y += corners[j].y;
        center.z += corners[j].z;
        vertex.x = FLOAT_COMPONENT(corners[j].x);
        vertex.y = FLOAT_COMPONENT(corners[j].y);
        vertex.z = FLOAT_COMPONENT(corners[j].z);
        vertex.w = 1.0f;
        PROJECT_BOLT_POINT(vertex, corners[j]);
    }
    center /= 4.0f;
    center.w = 1.0f;
    if (corners[0].x < -200 || corners[0].x > 840)
        return;
    if (corners[0].y < -150 || corners[0].y > 630)
        return;
    if (corners[1].x < -200 || corners[1].x > 840)
        return;
    if (corners[1].y < -150 || corners[1].y > 630)
        return;
    if (corners[2].x < -200 || corners[2].x > 840)
        return;
    if (corners[2].y < -150 || corners[2].y > 630)
        return;
    if (corners[3].x < -200 || corners[3].x > 840)
        return;
    if (corners[3].y < -150 || corners[3].y > 630)
        return;
    if (currentStage != 2) {
        GLOW_UV(64, 64);
    } else {
        GLOW_UV(48, 16);
    }
    corners[0].color = corners[1].color = corners[2].color = corners[3].color = 0x40ffffbb;
    apiTransform4(&center, &center, &base);
    apiTransform4(&center, &center, &camera);
    // The sort key is taken from the last projected point.
    FLASH_PACKET(corners, vertex.z);
}

#undef GLOW_UV
#undef FLASH_PACKET
#undef PROJECT_BOLT_POINT
