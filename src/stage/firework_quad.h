#include "cut_quad.h"
#include "fireworks.h"
#include "lighting.h"
#include "screen.h"

// Taking a reference keeps the lower-bound comparison as a memory operand on VC7.1.
#define WRAP_FIREWORK_ANGLE(angle) \
    (angle) += ((angle) > 3.1415927f ? -6.2831855f : 0.0f) + \
               (static_cast<const float &>(angle) < -3.1415927f ? 6.2831855f : 0.0f)

#define FIREWORK_TILE(points) \
    (points)[0].u = 128.5f / 256; (points)[0].v = 128.5f / 256; \
    (points)[1].u = 191.5f / 256; (points)[1].v = 128.5f / 256; \
    (points)[2].u = 128.5f / 256; (points)[2].v = 191.5f / 256; \
    (points)[3].u = 191.5f / 256; (points)[3].v = 191.5f / 256

#define FIREWORK_CORNERS(position, width, angle)                                  \
    inverse.rows[3].x = FLOAT_COMPONENT((position).x);                            \
    inverse.rows[3].y = -(position).y;                                            \
    inverse.rows[3].z = FLOAT_COMPONENT((position).z);                            \
    float diameter = (width);                                                     \
    float sinAngle = sine(angle) * diameter;                                      \
    float cosAngle = cosine(angle) * diameter;                                    \
    points[0].x = FLOAT_COMPONENT(sinAngle);                                      \
    points[1].x = -cosAngle;                                                      \
    points[2].x = FLOAT_COMPONENT(cosAngle);                                      \
    points[3].x = -sinAngle;                                                      \
    points[0].y = FLOAT_COMPONENT(cosAngle);                                      \
    points[1].y = FLOAT_COMPONENT(sinAngle);                                      \
    points[2].y = -sinAngle;                                                      \
    points[3].y = -cosAngle

#define FIREWORK_GLOW() FIREWORK_QUAD(screen, inverse, cameraMatrix, origin, points, 2)

#define FIREWORK_QUAD(screen, inverse, cameraMatrix, origin, points, texture) \
    origin.x = (points[0].x + points[1].x + points[2].x + points[3].x) / 4;      \
    origin.y = (points[0].y + points[1].y + points[2].y + points[3].y) / 4;      \
    origin.z = (points[0].z + points[1].z + points[2].z + points[3].z) / 4;      \
    origin.w = 1;                                                                 \
    apiTransform4(&origin, &origin, &inverse);                                    \
    apiTransform4(&origin, &origin, &cameraMatrix);                               \
    if (!rejectEffect(screen, origin)) {                                          \
        beginEffect(screen);                                                      \
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));              \
        appendEffectFloat(origin.z);                                              \
        appendEffectWord(texture);                                                 \
        appendEffectWord(WorldTextureFormat);                                     \
        appendEffectWord(sizeof(TexturedPoint));                                  \
        appendEffectMatrix(&inverse);                                             \
        APPEND_QUAD(points, APPEND_WORLD_VERTEX);                                 \
        endEffect();                                                              \
    }
