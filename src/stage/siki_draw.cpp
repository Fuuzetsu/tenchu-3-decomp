#include "controller.h"
#include "cut_quad.h"
#include "screen.h"
#include "screen_capture.h"
#include "siki_trail.h"

void drawSikiStrip(SikiTrail *effect, SikiStrip *strip)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderSikiStrip(effect, strip);
}

#define STRIP_POINT(n, pos) \
    v[n].x = FLOAT_COMPONENT((pos).x); \
    v[n].y = -(pos).y; \
    v[n].z = FLOAT_COMPONENT((pos).z)

void renderSikiStrip(SikiTrail *effect, SikiStrip *strip)
{
    ApiMatrix world, view;
    ApiVector4 point;
    ScreenPoint v[4];
    effectView(0, &view);
    apiIdentity(&world);
    v[0].color = v[1].color = v[2].color = v[3].color = 0x80808080;
    for (int i = 0; i < 8; ++i) {
        if (!i) {
            STRIP_POINT(0, effect->origin);
            STRIP_POINT(1, effect->origin);
        } else {
            STRIP_POINT(0, effect->point[i - 1]);
            STRIP_POINT(1, effect->point[i - 1]);
        }
        v[1].y -= 8 - (i - 1);
        STRIP_POINT(2, effect->point[i]);
        STRIP_POINT(3, effect->point[i]);
        v[3].y -= 8 - i;
        point = ApiVector4(0, 0, 0, 1);
        for (int j = 0; j < 4; ++j) {
            point.x += v[j].x;
            point.y += v[j].y;
            point.z += v[j].z;
        }
        point /= 4;
        point.w = 1;
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        if (rejectEffect(0, point))
            continue;
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS((drawSolidFace<TriangleStrip, BlendOne>)));
        appendEffectFloat(point.z);
        appendEffectWord(WorldColorFormat);
        appendEffectWord(sizeof(ScreenPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_SOLID_VERTEX);
        endEffect();
    }
}

void drawSikiRipples(SikiTrail *effect, SikiRipple *mist)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderSikiRipples(effect, mist, i);
}

void renderSikiRipples(SikiTrail *effect, SikiRipple *mist, int viewIndex)
{
    ApiMatrix world, view, projection;
    ApiVector4 point;
    TexturedPoint v[4];
    effectProjection(viewIndex, &projection);
    effectView(viewIndex, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x80ffffff;
    for (int i = 0; i < 8; ++i) {
        for (int k = 0; k < 6; ++k) {
            world.rows[3].x = FLOAT_COMPONENT(mist->position[i][k].x);
            world.rows[3].y = -mist->position[i][k].y;
            world.rows[3].z = FLOAT_COMPONENT(mist->position[i][k].z);
            v[0].x = -mist->radius[i][k];
            v[1].x = 0;
            v[2].x = 0;
            v[3].x = FLOAT_COMPONENT(mist->radius[i][k]);
            v[0].y = 0;
            v[1].y = -mist->radius[i][k];
            v[2].y = FLOAT_COMPONENT(mist->radius[i][k]);
            v[3].y = 0;
#include "capture_quad.inl"
        }
    }
}
