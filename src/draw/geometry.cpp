#include "effect_render.h"
#include "packet_api.h"
#include "projection.h"
#include "view.h"

struct LinePacket {
    ProjectedPoint ends[2];
    unsigned colors[2];
    unsigned flags;
    unsigned unknown2c;
};

void drawWorldLine(const Vec4 *a, const Vec4 *b, unsigned colorA, unsigned colorB, int blend)
{
    LinePacket line;
    Vec4 input[2];

    setProjection(&activeView->viewProjection);
    line.flags = SmoothShading | (blend ? EnableBlend : 0);
    line.colors[0] = colorA;
    line.colors[1] = colorB;
    copyVector(&input[0], a);
    copyVector(&input[1], b);
    projectPoints((int *)line.ends, (const float *)input, 2);

    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 0);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    // The Xbox submission stub discards the clipped line.
    if (clipLine(&line.ends[0], &line.ends[1]))
        packetCursor = passPacket(packetCursor, (unsigned)(unsigned long)&line);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 0);
}

struct TrianglePoint {
    float x, y, z;
};

void drawTriangle(const TrianglePoint *points, unsigned color)
{
    ApiMatrix world(1, 0, 0, 0,
                    0, 1, 0, 0,
                    0, 0, 1, 0,
                    0, 0, 0, 1);
    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS(submitDebugTriangle));
    appendEffectFloat(0);
    appendEffectWord(WorldColorFormat);
    appendEffectWord(sizeof(TrianglePoint) + sizeof(color));
    appendEffectMatrix(&world);
    appendEffectPosition(points[0].x, points[0].y, points[0].z);
    appendEffectWord(color);
    appendEffectPosition(points[1].x, points[1].y, points[1].z);
    appendEffectWord(color);
    appendEffectPosition(points[2].x, points[2].y, points[2].z);
    appendEffectWord(color);
    endEffect();
}

void drawCylinder(const Vec4 *center, float height, float radius, unsigned color, int mode)
{
    enum { Segments = 30, Step = 360 / Segments };
    Vec4 circle[Segments];
    TrianglePoint triangle[3];
    int i;
    for (i = 0; i < Segments; ++i) {
        circle[i].x = sineDegrees(i * Step) * radius + center->x;
        circle[i].y = center->y;
        circle[i].z = cosineDegrees(i * Step) * radius + center->z;
        circle[i].w = 1.0f;
    }

    for (i = 0; i < Segments; ++i) {
        triangle[0].x = circle[i].x;
        triangle[0].y = -circle[i].y;
        triangle[0].z = circle[i].z;
        triangle[1].x = circle[(i + Segments + 1) % Segments].x;
        triangle[1].y = -circle[(i + Segments + 1) % Segments].y;
        triangle[1].z = circle[(i + Segments + 1) % Segments].z;
        triangle[2].x = circle[i].x;
        triangle[2].y = -circle[i].y - height;
        triangle[2].z = circle[i].z;
        drawTriangle(triangle, color);

        triangle[0].x = circle[(i + Segments + 1) % Segments].x;
        triangle[0].y = -circle[(i + Segments + 1) % Segments].y;
        triangle[0].z = circle[(i + Segments + 1) % Segments].z;
        triangle[1].x = circle[i].x;
        triangle[1].y = -circle[i].y - height;
        triangle[1].z = circle[i].z;
        triangle[2].x = circle[(i + Segments + 1) % Segments].x;
        triangle[2].y = -circle[(i + Segments + 1) % Segments].y - height;
        triangle[2].z = circle[(i + Segments + 1) % Segments].z;
        drawTriangle(triangle, color);
    }
}
