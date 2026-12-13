#include "actor_animation.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "motion_trail.h"
#include "projection.h"
#include "screen.h"

void initMotionTrail(MotionTrail *trail, const Vec4 *from, const Vec4 *to,
                     const Vec4 *startColor, const Vec4 *endColor)
{
    trail->frame = 0;
    copyVector(&trail->edge[0], from);
    copyVector(&trail->edge[1], to);
    copyVector(&trail->startColor, startColor);
    copyVector(&trail->endColor, endColor);
}

void drawMotionTrail(MotionTrail *trail, const Matrix4 *transform)
{
    int nViews = 1;
    int count = trail->frame;
    ApiVector4 origin;
    ApiMatrix cameraMatrix, inverse;
    SpritePacket *sprites = spriteBuffer;
    if (count) {
        if (count > 8)
            count = 8;
        float step = 1.0f / count;
        if (gameFlags & SplitScreen)
            nViews = 2;
        setProjection(transform);
        transformVector(&trail->history[trail->frame & 7][0], &trail->edge[0]);
        transformVector(&trail->history[trail->frame & 7][1], &trail->edge[1]);
        for (int screen = 0; screen < nViews; ++screen) {
            origin = ApiVector4(0, 0, 0, 1);
            effectView(screen, &cameraMatrix);
            apiIdentity(&inverse);
            apiTransform4(&origin, &origin, &inverse);
            apiTransform4(&origin, &origin, &cameraMatrix);
            beginEffect(screen);
            appendEffectWord(EFFECT_ADDRESS(drawSolidStrip));
            appendEffectFloat(origin.z);
            appendEffectWord(WorldColorFormat);
            appendEffectWord(sizeof(ScreenPoint));
            appendEffectMatrix(&inverse);
            float t = 0.0f;
            for (int i = 0; i < count; ++i) {
                Vec4 color;
                ScreenPoint ends[2];
                interpolateVector(&color, &trail->startColor, &trail->endColor, t);
                t += step;
#define SAMPLE trail->history[(trail->frame - i) & 7]
                ends[0].x = FLOAT_COMPONENT(SAMPLE[0].x);
                ends[0].y = -SAMPLE[0].y;
                ends[0].z = FLOAT_COMPONENT(SAMPLE[0].z);
                ends[1].x = FLOAT_COMPONENT(SAMPLE[1].x);
                ends[1].y = -SAMPLE[1].y;
                ends[1].z = FLOAT_COMPONENT(SAMPLE[1].z);
#undef SAMPLE
                ends[0].color = ends[1].color = ((int)color.w << 24) | ((int)color.z << 16) |
                                                ((int)color.y << 8) | (int)color.x;
                APPEND_SOLID_VERTEX(ends[0]);
                APPEND_SOLID_VERTEX(ends[1]);
            }
            appendEffectWord(count + count);
            endEffect();
        }
    }
    if (!(gameFlags & GamePaused))
        ++trail->frame;
}
