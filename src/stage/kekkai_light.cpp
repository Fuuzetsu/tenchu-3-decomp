#include "kekkai_quad.h"

#define DRAW_SPIRAL_HALF()                                                    \
    for (i = 0; i < 4; ++i) {                                                \
        corners[i].x = points[index[i]].x;                                    \
        corners[i].y = -points[index[i]].y;                                   \
        corners[i].z = points[index[i]].z;                                    \
        CHECK_EFFECT_CORNER(i, world, 0);                                      \
    }                                                                         \
    if (clipped[0] && clipped[1] && clipped[2] && clipped[3])                  \
        continue;                                                             \
    SUBMIT_BARRIER_QUAD(2)

void drawKekkaiLight(Kekkai *effect)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    float angle, height, radius;
    int i, remaining, segment;
    Vec4 points[13 * 3];
    TexturedPoint corners[4];
    int index[4], clipped[4];

    apiRotateY(&world, effect->spin);
    apiScaling(&viewMatrix, effect->scale, effect->scale, effect->scale);
    world = world * viewMatrix;
    world.rows[3].x = FLOAT_COMPONENT(effect->center.x);
    world.rows[3].y = -effect->center.y;
    world.rows[3].z = FLOAT_COMPONENT(effect->center.z);

    angle = 0;
    height = 80;
    radius = 0;
    for (i = 0; i < 13; ++i) {
        if (i < 6)
            radius = i * (7.0f / 6.0f);
        else {
            remaining = 6 - (i - 6);
            radius = remaining * (7.0f / 6.0f);
        }
        segment = i * 3;
        points[segment].x = points[segment+1].x = points[segment+2].x =
            sine(angle) * radius - cosine(angle) * radius;
        points[segment].z = points[segment+1].z = points[segment+2].z =
            cosine(angle) * radius + sine(angle) * radius;
        points[segment].y = height - 200.0f;
        points[segment+1].y = height - 100.0f;
        points[segment+2].y = FLOAT_COMPONENT(height);
        height -= 10.0f;
        angle = wrapAngle(angle + -0.7853982f);
    }
    effectView(0, &viewMatrix);
    SET_UV(192.5f, 64.5f, 223.5f, 127.5f);
    for (segment = 0; segment < 12; ++segment) {
        index[0] = segment * 3;
        index[1] = index[0] + 3;
        index[2] = index[0] + 1;
        index[3] = index[2] + 3;
        TINT((unsigned(effect->opacity) << 24) | 0xff8000);
        DRAW_SPIRAL_HALF();

        // Reuse the middle edge and reverse the vertical texture coordinates.
        index[0] = index[2] + 1;
        index[1] = index[3] + 1;
        DRAW_SPIRAL_HALF();
    }
}
