#include "draw_queue.h"
#include "effect_render.h"
#include "linkage.h"
#include "projection.h"
#include "view.h"
#include "water.h"

extern int modelPacketBank;
struct WaterView {
    unsigned char unknown00[16];
    Matrix4 viewProjection;
    unsigned char unknown50[16];
};

DATA_SECTION WaterView waterViews[2] = {};
DATA_SECTION unsigned waterDelay = 0;

void resetWaterDelay()
{
    waterDelay = 0;
}

PacketCursor *drawWaterGrid(PacketCursor *cursor, const Vec4 *points, const WaterUV *coords)
{
    struct {
        int index;
        const WaterUV *uv, *base;
        const Vec4 *center;
        int column, row, last, count;
    } grid;
    grid.last = 0;
    grid.count = 0;
    if (waterDelay++ < 236)
        return cursor;
    waterDelay = 236;
    copyMatrix(&waterViews[modelPacketBank].viewProjection, &activeView->viewProjection);
    grid.base = coords;
    for (grid.row = 1; grid.row < 65; grid.row += 2) {
        for (grid.column = 1; grid.column < 65; grid.column += 2) {
            grid.center = points + grid.column + grid.row * 65;
            grid.uv = grid.base + grid.column + grid.row * 65;
            if (grid.row >= 64 && grid.column >= 64)
                grid.last = 1;
            grid.index = grid.count;
            queueWaterFan(cursor, grid.center, grid.uv, grid.index, grid.last);
            ++grid.count;
        }
    }
    return cursor;
}

void projectWaterPoint(ApiVector4 *out, const Vec4 *point)
{
    Vec4 p;
    p.x = point->x;
    p.y = point->y;
    p.z = point->z;
    p.w = point->w;
    setProjection(&waterViews[modelPacketBank].viewProjection);
    transformVectorInPlace(&p);
    p.w = 1.0f / p.w;
    p.x *= p.w;
    p.y *= p.w;
    p.z *= p.w;
    out->x = p.x - 1728.0f;
    out->y = (p.y - 1936.0f) * 2.0f;
    out->z = 0.99999994f;
    out->w = 1.0f;
}

PacketCursor *queueWaterFan(PacketCursor *cursor, const Vec4 *point, const WaterUV *coords,
                            int index, int last)
{
    ApiMatrix world;
    ApiVector4 screen;
    const Vec4 *center;
    TexturedPoint vertex;
    apiIdentity(&world);
    center = point;
    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS((drawTextureMesh<TriangleFan, InverseSourceAlpha>)));
    appendEffectFloat(0.0f);
    appendEffectWord(47);
    appendEffectWord(TextureFormat);
    appendEffectWord(sizeof(TextureVertex));
    appendEffectMatrix(&world);
    vertex.color = 0x80808080;
#define WATER_VERTEX(position, offset)                                  \
    projectWaterPoint(&screen, position);                               \
    vertex.x = screen.x;                                                \
    vertex.y = screen.y;                                                \
    vertex.z = screen.z;                                                \
    vertex.u = (coords[offset].u - 33.0f / 512.0f) / (254.0f / 512.0f); \
    vertex.v = (coords[offset].v - 1.0f / 256.0f) / (254.0f / 256.0f);   \
    appendEffectPosition(vertex.x, vertex.y, vertex.z);                 \
    appendEffectFloat(1.0f);                                           \
    appendEffectWord(vertex.color);                                     \
    appendEffectUV(vertex.u, vertex.v)
    WATER_VERTEX(center, 0);
    WATER_VERTEX(center - 66, -66);
    WATER_VERTEX(center - 65, -65);
    WATER_VERTEX(center - 64, -64);
    WATER_VERTEX(center + 1, 1);
    WATER_VERTEX(center + 66, 66);
    WATER_VERTEX(center + 65, 65);
    WATER_VERTEX(center + 64, 64);
    WATER_VERTEX(center - 1, -1);
    WATER_VERTEX(center - 66, -66);
#undef WATER_VERTEX
    appendEffectWord(10);
    endEffect();
    return cursor;
}
