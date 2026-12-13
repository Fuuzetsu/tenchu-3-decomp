#include "sky_mesh.h"

union SkyColor {
    unsigned rgba;
    struct {
        unsigned char red : 8;
        unsigned char green : 8;
        unsigned char blue : 8;
        unsigned char alpha : 8;
    };
};

struct ColorStep {
    int red, green, blue, alpha;
};

#define CHANNELS(op) op(red) op(green) op(blue) op(alpha)
#define CHANNEL(word, c) (((SkyColor *)&(word))->c)

#define FIND_STEP(c) s.step.c = CHANNEL(outer, c) - CHANNEL(inner, c);
#define SCALE_STEP(c) s.step.c /= s.half;
#define FROM_EDGE(c) s.sample.c = s.start.c - s.step.c * distance;
#define FROM_CENTER(c) s.sample.c = s.start.c + s.step.c * distance;
#define AXIS_COLOR(pos) \
    if (pos < s.half) { \
        s.start.rgba = outer; \
        distance = pos; \
        CHANNELS(FROM_EDGE) \
        if (pos == s.half) \
            s.sample.rgba = inner; \
    } else { \
        s.start.rgba = inner; \
        distance = pos - s.half; \
        CHANNELS(FROM_CENTER) \
        if (pos == size) \
            s.sample.rgba = outer; \
    }

#define SELECT_EDGE(c) \
    if (s.step.c > 0) { \
        if (s.result.c < s.sample.c) \
            s.result.c = s.sample.c; \
    } else { \
        if (s.result.c > s.sample.c) \
            s.result.c = s.sample.c; \
    }

void skyGridColor(int size, unsigned *color, unsigned inner, unsigned outer, int col, int row)
{
    struct {
        SkyColor sample;
        int half;
        SkyColor start;
        ColorStep step;
        SkyColor result;
    } s;
    int distance;
    s.half = size / 2;
    CHANNELS(FIND_STEP)
    CHANNELS(SCALE_STEP)
    AXIS_COLOR(row)
    s.result.rgba = s.sample.rgba;
    AXIS_COLOR(col)
    CHANNELS(SELECT_EDGE)
    *color = s.result.rgba;
}

#undef SELECT_EDGE
#undef AXIS_COLOR
#undef FROM_CENTER
#undef FROM_EDGE
#undef SCALE_STEP
#undef FIND_STEP

#define TOP_STEP(c) s.topStep.c = CHANNEL(colors[1], c) - CHANNEL(colors[0], c);
#define BOTTOM_STEP(c) s.bottomStep.c = CHANNEL(colors[3], c) - CHANNEL(colors[2], c);
#define SIDE_STEP(c) s.sideStep.c = s.bottom.c - s.top.c;
#define SCALE_TOP(c) s.topStep.c /= divisions;
#define SCALE_BOTTOM(c) s.bottomStep.c /= divisions;
#define SCALE_SIDE(c) s.sideStep.c /= divisions;

#define INTERPOLATE(target, start, step, pos, c) \
    if (s.step.c > 0) \
        s.target.c = s.start.c + s.step.c * s.pos; \
    else \
        s.target.c = s.start.c - -s.step.c * s.pos;
#define ACROSS_TOP(c) INTERPOLATE(top, first, topStep, x, c)
#define ACROSS_BOTTOM(c) INTERPOLATE(bottom, third, bottomStep, x, c)
#define DOWN_SIDE(c) INTERPOLATE(result, top, sideStep, y, c)

void shadeSkyCell(int layer, unsigned *colors, int divisions)
{
    struct {
        int corner, y;
        SkyColor top, bottom, result;
        int row, x, face;
        ColorStep topStep, bottomStep, sideStep;
        SkyColor first, third;
    } s;
    CHANNELS(TOP_STEP)
    CHANNELS(BOTTOM_STEP)
    CHANNELS(SCALE_TOP)
    CHANNELS(SCALE_BOTTOM)
    s.first.rgba = colors[0];
    s.third.rgba = colors[2];
    s.face = 0;
    for (s.row = 0; s.row < divisions; ++s.row) {
        int col;
        for (col = 0; col < divisions; ++col) {
            for (s.corner = 0; s.corner < 4; ++s.corner) {
                switch (s.corner) {
                case 0:
                    s.x = col;
                    s.y = s.row;
                    break;
                case 1:
                    s.x = col + 1;
                    s.y = s.row;
                    break;
                case 2:
                    s.x = col;
                    s.y = s.row + 1;
                    break;
                case 3:
                    s.x = col + 1;
                    s.y = s.row + 1;
                    break;
                }
                if (s.x < divisions) {
                    CHANNELS(ACROSS_TOP)
                    CHANNELS(ACROSS_BOTTOM)
                } else {
                    s.top.rgba = colors[1];
                    s.bottom.rgba = colors[3];
                }
                if (s.y < divisions) {
                    CHANNELS(SIDE_STEP)
                    CHANNELS(SCALE_SIDE)
                    CHANNELS(DOWN_SIDE)
                } else {
                    s.result.rgba = s.bottom.rgba;
                }
                switch (s.corner) {
                case 2:
                    skyVertices[(skyFaceCount + s.face) * 4 + 3].color = toARGB(s.result.rgba);
                    break;
                case 3:
                    skyVertices[(skyFaceCount + s.face) * 4 + 2].color = toARGB(s.result.rgba);
                    break;
                default:
                    skyVertices[(skyFaceCount + s.face) * 4 + s.corner].color = toARGB(s.result.rgba);
                }
            }
            ++s.face;
        }
    }
}

#undef DOWN_SIDE
#undef ACROSS_BOTTOM
#undef ACROSS_TOP
#undef INTERPOLATE
#undef SCALE_SIDE
#undef SCALE_BOTTOM
#undef SCALE_TOP
#undef SIDE_STEP
#undef BOTTOM_STEP
#undef TOP_STEP
// The second dome uses the same packed color channels.
#define RING_DELTA(c) s.step.c = CHANNEL(skyPresets[skyIndex].innerColor, c) - CHANNEL(skyPresets[skyIndex].outerColor, c);
#define RING_SCALE(c) s.step.c /= 8;
#define RING_NEXT(c) s.next.c = s.color.c + s.step.c;
#define RING_WIDTH (skyPresets[skyIndex].repeatU * 256)
#define RING_HEIGHT (skyPresets[skyIndex].repeatV * 256)
#define BAND(n) skyVertices[skyFaceCount * 4 + n]
#define CAP(n) skyVertices[s.col * 3 + skyFaceCount * 4 + n]

void buildSkyRings()
{
    struct {
        int col, v;
        SkyColor color;
        float elevation, radius;
        SkyColor next;
        float angleStep;
        Vec4 position;
        int count;
        float yaw;
        int row, u;
        float pitch;
        ColorStep step;
    } s;
    s.position.x = 0;
    s.position.y = 0;
    s.position.z = 0;
    s.position.w = 1;
    skyPointCount = 0;
    skyLayer = 0;
    skyFaceCount = 0;
    s.count = 0;
    s.angleStep = 360.0f / 20;
    for (s.row = 0; s.row < 9; ++s.row) {
        s.elevation = s.row * (85.0f / 9) + 5.0f;
        s.pitch = s.elevation * 0.017453292f;
        s.radius = cosine(s.pitch) * 400.0f;
        s.position.y = -(sine(s.pitch) * 400.0f);
        for (s.col = 0; s.col < 20; ++s.col) {
            s.yaw = s.col * s.angleStep * 0.017453292f;
            s.position.x = cosine(s.yaw) * s.radius;
            s.position.z = sine(s.yaw) * s.radius;
            assignVector(&skyPoints[s.row * 20 + s.col], &s.position);
            ++skyPointCount;
        }
    }
    skyPoints[180].x = 0;
    skyPoints[180].y = -400;
    skyPoints[180].z = 0;
    skyPoints[180].w = 1;
    ++skyPointCount;

    CHANNELS(RING_DELTA)
    CHANNELS(RING_SCALE)
    s.color.rgba = skyPresets[skyIndex].outerColor;
    for (s.row = 0; s.row < 8; ++s.row) {
        s.v = (9 - (s.row + 1)) * (RING_HEIGHT / 9) % RING_HEIGHT;
        CHANNELS(RING_NEXT)
        for (s.col = 0; s.col < 20; ++s.col) {
            s.u = RING_WIDTH / 20 * s.col % RING_WIDTH;
            BAND(0).u = BAND(3).u = (float)s.u / RING_WIDTH * 4.0f;
            BAND(1).u = BAND(2).u = (float)(RING_WIDTH / 20 + s.u) / RING_WIDTH * 4.0f;
            BAND(0).v = BAND(1).v = (float)s.v / RING_HEIGHT;
            BAND(2).v = BAND(3).v = (float)(RING_HEIGHT / 9 + s.v) / RING_HEIGHT;
            BAND(2).color = BAND(3).color = toARGB(s.color.rgba);
            BAND(0).color = BAND(1).color = toARGB(s.next.rgba);
            ++skyFaceCount;
        }
        s.color.rgba = s.next.rgba;
    }
    for (s.col = 0; s.col < 20; ++s.col) {
        s.u = RING_WIDTH / 20 * s.col % RING_WIDTH;
        CAP(0).u = 256.0f / RING_WIDTH * 4.0f;
        CAP(0).v = 0.0f;
        CAP(2).u = (float)(RING_WIDTH / 20 + s.u) / RING_WIDTH * 4.0f;
        CAP(1).u = (float)s.u / RING_WIDTH * 4.0f;
        CAP(1).v = CAP(2).v = (float)s.v / RING_HEIGHT;
        CAP(0).color = CAP(1).color = CAP(2).color = toARGB(skyPresets[skyIndex].innerColor);
    }
    expandSkyRings(s.count);
}

#undef CAP
#undef BAND
#undef RING_HEIGHT
#undef RING_WIDTH
#undef RING_NEXT
#undef RING_SCALE
#undef RING_DELTA
#undef CHANNEL
#undef CHANNELS
