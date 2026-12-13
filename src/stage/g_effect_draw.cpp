#include "firework_quad.h"

#define SUBMIT_FRAME(blend)                                        \
    beginEffect(screen);                                           \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<blend>));       \
    appendEffectFloat(origin.z);                                   \
    appendEffectWord(tile->texture);                               \
    appendEffectWord(WorldTextureFormat);                          \
    appendEffectWord(sizeof(TexturedPoint));                       \
    appendEffectMatrix(&inverse);                                  \
    APPEND_QUAD(points, APPEND_WORLD_VERTEX);                      \
    endEffect()

// The boundary copies in the original run opposite to the interior blend.
// Callers group compound arguments to preserve the original floating-point loads.
#define SPARK_COLOR(t)                                                       \
    weight = 1.0f - t;                                                       \
    if (weight >= 1.0f) {                                                    \
        copyVector(&color, &effect->endColor);                               \
    } else if (0.0f >= weight) {                                             \
        copyVector(&color, &effect->startColor);                             \
    } else {                                                                 \
        color.x = effect->startColor.x * weight + effect->endColor.x * t;    \
        color.y = effect->startColor.y * weight + effect->endColor.y * t;    \
        color.z = effect->startColor.z * weight + effect->endColor.z * t;    \
        color.w = effect->startColor.w * weight + effect->endColor.w * t;    \
    }

int renderGEffect(Firework *effect, int mode, TexturedPacket *tile)
{
    int count = 0, nViews = 1;
    float factor = 1.0f;
    ApiMatrix cameraMatrix, inverse;
    ApiVector4 origin;
    Vec4 color;
    zeroVector(&color);
    if (gameFlags & SplitScreen)
        nViews = 2;
    for (int screen = 0; screen < nViews; ++screen) {
        effectView(screen, &cameraMatrix);
        apiInverse(&inverse, 0, &cameraMatrix);
        inverse.rows[3].w = 1.0f;
        FireworkSpark *spark = (FireworkSpark *)effect->particles;
        union { float sinWidth, weight; };
        if (mode & 2) {
            if (mode & 1) {
                effect->angle += 0.09599311f;
                effect->size *= effect->scale;
                effect->alpha *= effect->fade;
                WRAP_FIREWORK_ANGLE(effect->angle);
                --effect->frameTime;
                if (effect->frameTime <= 0) {
                    ++effect->age;
                    if (effect->age < 9)
                        effect->frameTime = gEffectDelays[effect->age];
                    else
                        effect->frameTime = 100;
                }
            }
            sinWidth = sine(effect->angle) * effect->size * 0.5f;
            float cosWidth = cosine(effect->angle) * effect->size * 0.5f;
            origin = ApiVector4(0, 0, 0, 1);
            TexturedPoint points[4];
            inverse.rows[3].x = FLOAT_COMPONENT(effect->position.x);
            inverse.rows[3].y = -effect->position.y;
            inverse.rows[3].z = FLOAT_COMPONENT(effect->position.z);
            points[1].x = -cosWidth;
            points[2].x = FLOAT_COMPONENT(cosWidth);
            points[3].x = -sinWidth;
            points[0].x = FLOAT_COMPONENT(sinWidth);
            points[1].y = FLOAT_COMPONENT(sinWidth);
            points[2].y = -sinWidth;
            points[3].y = -cosWidth;
            points[0].y = FLOAT_COMPONENT(cosWidth);
            points[0].u = tile->uv[0].u / 4096.0f;
            points[1].u = tile->uv[1].u / 4096.0f;
            points[2].u = tile->uv[2].u / 4096.0f;
            points[3].u = tile->uv[3].u / 4096.0f;
            points[0].v = tile->uv[0].v / 4096.0f;
            points[1].v = tile->uv[1].v / 4096.0f;
            points[2].v = tile->uv[2].v / 4096.0f;
            points[3].v = tile->uv[3].v / 4096.0f;
            points[0].z = points[1].z = points[2].z = points[3].z = effect->size * 0.5f;
            points[0].color = points[1].color = points[2].color = points[3].color =
                ((truncateFloat(effect->alpha) & 255) << 24) | 0x808080;
            apiTransform4(&origin, &origin, &inverse);
            apiTransform4(&origin, &origin, &cameraMatrix);
            SUBMIT_FRAME(BlendOne);

            if ((mode & 4) && effect->age < 9) {
                points[0].x = -10;
                points[1].x = -10;
                points[2].x = 10;
                points[3].x = 10;
                points[0].y = -10;
                points[1].y = 10;
                points[2].y = -10;
                points[3].y = 10;
                points[0].u = gEffectFrames[effect->age].left / 4096.0f;
                points[1].u = gEffectFrames[effect->age].left / 4096.0f;
                points[2].u = gEffectFrames[effect->age].right / 4096.0f;
                points[3].u = gEffectFrames[effect->age].right / 4096.0f;
                points[0].v = gEffectFrames[effect->age].top / 4096.0f;
                points[1].v = gEffectFrames[effect->age].bottom / 4096.0f;
                points[2].v = gEffectFrames[effect->age].top / 4096.0f;
                points[3].v = gEffectFrames[effect->age].bottom / 4096.0f;
                points[0].color = points[1].color = points[2].color = points[3].color = effect->frameColor;
                SUBMIT_FRAME(InverseSourceAlpha);
            }
        }

        int lines = 0;
        origin = ApiVector4(0, 0, 0, 1);
        effectView(screen, &cameraMatrix);
        apiIdentity(&inverse);
        apiTransform4(&origin, &origin, &cameraMatrix);
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
        appendEffectFloat(origin.z);
        appendEffectWord(WorldColorFormat);
        appendEffectWord(sizeof(ScreenPoint));
        appendEffectMatrix(&inverse);
        for (int i = 0; i < effect->count; ++i) {
            switch (spark->phase) {
            case 0:
                ++count;
                break;
            case 1:
                ScreenPoint ends[2];
                ends[0].x = FLOAT_COMPONENT(spark->position.x);
                ends[0].y = -spark->position.y;
                ends[0].z = FLOAT_COMPONENT(spark->position.z);
                ends[1].x = spark->position.x + spark->velocity.x;
                ends[1].y = -spark->position.y - spark->velocity.y;
                ends[1].z = spark->position.z + spark->velocity.z;
                SPARK_COLOR(spark->progress)
                ends[0].color = ((unsigned char)color.x << 16) |
                                ((unsigned char)color.y << 8) | (unsigned char)color.z;
                SPARK_COLOR((spark->progress + spark->rate))
                ends[1].color = ((unsigned char)color.w << 24) | ((unsigned char)color.x << 16) |
                                ((unsigned char)color.y << 8) | (unsigned char)color.z;
                ++lines;
                APPEND_SOLID_VERTEX(ends[0]);
                APPEND_SOLID_VERTEX(ends[1]);
                if (mode & 1) {
                    addVectorInPlace(&spark->position, &spark->velocity);
                    scaleXYZInPlace(&spark->velocity, 0.9998f);
                    spark->velocity.y += 0.4383f;
                    spark->progress += spark->rate;
                }
                if (1.0f > spark->progress)
                    ++count;
                else
                    ++spark->phase;
            }
            ++spark;
        }
        appendEffectWord(lines);
        endEffect();
        mode &= ~1;
    }
    return count;
}
