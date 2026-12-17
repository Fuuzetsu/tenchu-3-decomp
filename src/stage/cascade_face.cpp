#include "effect_render.h"
#include "effect_vertices.h"
#include "waterfall.h"

#define EDGE_POINT(k, p) \
    v[k].x = FLOAT_COMPONENT((p).x); \
    v[k].y = -FLOAT_COMPONENT((p).y); \
    v[k].z = FLOAT_COMPONENT((p).z)

#define DRAW_FACE(offset) \
    beginEffect(0); \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>)); \
    appendEffectFloat(point.z); \
    appendEffectWord(4); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_WORLD_VERTEX(v[offset]); \
    APPEND_WORLD_VERTEX(v[offset + 1]); \
    APPEND_WORLD_VERTEX(v[offset + 2]); \
    APPEND_WORLD_VERTEX(v[offset + 3]); \
    endEffect()

void drawCascadeFace(CascadeStream *water, Vec4 *left, Vec4 *right, int index, int side)
{
    ApiMatrix world, view;
    ApiVector4 point(0, 0, 0, 1);
    float restart, tailV, width, vEnd, start;
    int hidden[4], i;
    TexturedPoint v[8];
    int needSplit = 0;
    effectView(0, &view);
    apiIdentity(&world);
    EDGE_POINT(0, left[0]);
    EDGE_POINT(1, right[0]);
    EDGE_POINT(2, left[3]);
    EDGE_POINT(3, right[3]);
    for (i = 0; i < 4; ++i) {
        point.x = FLOAT_COMPONENT(v[i].x);
        point.y = FLOAT_COMPONENT(v[i].y);
        point.z = FLOAT_COMPONENT(v[i].z);
        point.w = 1;
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        hidden[i] = rejectEffect(0, point);
    }
    if (hidden[0] && hidden[1] && hidden[2] && hidden[3])
        return;

    start = (water->scroll / 128 + ((index / 3) % 5) * 0.1f) * 0.5f;
    while (start > 0.5f)
        start -= 0.5f;
    vEnd = (water->scroll / 128 + ((index / 3) % 5) * 0.1f + 0.1f) * 0.5f;
    while (vEnd > 0.5f)
        vEnd -= 0.5f;
    if (start > vEnd) {
        // Split at the repeat boundary and inset both texture edges.
        needSplit = 1;
        width = (0.5f - start) + vEnd;
        tailV = vEnd;
        vEnd = 0.495f;
        restart = 0.005f;
        width = (width - tailV) / width;
        EDGE_POINT(0, left[0]);
        EDGE_POINT(1, right[0]);
        v[2].x = (left[3].x - v[0].x) * width + v[0].x;
        v[2].y = (-FLOAT_COMPONENT(left[3].y) - v[0].y) * width + v[0].y;
        v[2].z = (left[3].z - v[0].z) * width + v[0].z;
        v[3].x = (right[3].x - v[1].x) * width + v[1].x;
        v[3].y = (-FLOAT_COMPONENT(right[3].y) - v[1].y) * width + v[1].y;
        v[3].z = (right[3].z - v[1].z) * width + v[1].z;
        v[4].x = FLOAT_COMPONENT(v[2].x);
        v[4].y = FLOAT_COMPONENT(v[2].y);
        v[4].z = FLOAT_COMPONENT(v[2].z);
        v[5].x = FLOAT_COMPONENT(v[3].x);
        v[5].y = FLOAT_COMPONENT(v[3].y);
        v[5].z = FLOAT_COMPONENT(v[3].z);
        EDGE_POINT(6, left[3]);
        EDGE_POINT(7, right[3]);
    }
    v[0].u = 0;
    v[1].u = 0.25f;
    v[2].u = 0;
    v[3].u = 0.25f;
    v[0].v = FLOAT_COMPONENT(start);
    v[1].v = FLOAT_COMPONENT(start);
    v[2].v = FLOAT_COMPONENT(vEnd);
    v[3].v = FLOAT_COMPONENT(vEnd);
    if (side) {
        v[0].color = v[2].color = 0x00666678;
        v[1].color = v[3].color = 0x78666678;
    } else {
        v[0].color = v[1].color = v[2].color = v[3].color = 0x50666678;
    }
    DRAW_FACE(0);
    if (needSplit) {
        v[4].color = v[0].color;
        v[5].color = v[1].color;
        v[6].color = v[2].color;
        v[7].color = v[3].color;
        v[4].u = 0;
        v[5].u = 0.25f;
        v[6].u = 0;
        v[7].u = 0.25f;
        v[4].v = FLOAT_COMPONENT(restart);
        v[5].v = FLOAT_COMPONENT(restart);
        v[6].v = FLOAT_COMPONENT(tailV);
        v[7].v = FLOAT_COMPONENT(tailV);
        DRAW_FACE(4);
    }
}
