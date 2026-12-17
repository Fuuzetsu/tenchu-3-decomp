#include "billboard.h"
#include "charge.h"
#include "controller.h"
#include "cut_quad.h"
#include "screen.h"
#include "screen_capture.h"

void drawChargeMotes(Charge *charge, ChargeMotes *motes)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderChargeMotes(charge, motes, i);
}

void drawChargeRings(Charge *charge, ChargeRings *rings)
{
    int count = 1, i;
    if (!rings->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderChargeRings(charge, rings, i);
}

void renderChargeMotes(Charge *charge, ChargeMotes *motes, int screen)
{
    ApiMatrix world, camera;
    ApiVector4 test;
    TexturedPoint v[4];
    effectView(screen, &camera);
    apiIdentity(&world);
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[1].u = 0.5f / 256;
    v[2].u = v[3].u = 31.5f / 256;
    v[0].v = v[2].v = 128.5f / 256;
    v[1].v = v[3].v = 159.5f / 256;
    for (int i = 0; i < 20; ++i) {
        if (!motes->phase[i])
            continue;
        test = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(motes->position[i].x);
        world.rows[3].y = -motes->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(motes->position[i].z);
        BILLBOARD_SQUARE(motes->size[i]);
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(motes->alpha[i]) << 24) | 0x404080;
        QUEUE_EFFECT_QUAD(screen, world, camera, test, v, drawTextureQuad<BlendOne>, 6, continue);
    }
}

#define PROJECT_CHARGE() \
    apiTransform4(&point, &point, &projection); \
    if (point.w != 0) { \
        point.x /= point.w; \
        point.y /= point.w; \
    } \
    point.x = captureWidth / 4 * point.x + captureWidth / 4 + s.half * (captureWidth / 2); \
    point.y = -(captureHeight / 2) * point.y + captureHeight / 2

void renderChargeRings(Charge *charge, ChargeRings *rings, int screen)
{
    ApiMatrix view, world, projection;
    ApiVector4 point;
    struct {
        float angle;
        int step, count, ring;
        TexturedPoint vertex;
        float depth;
        int half;
        float divisor, views;
    } s;
    effectProjection(screen, &projection);
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    point = ApiVector4(0, 0, 0, 1);
    world.rows[3].x = FLOAT_COMPONENT(charge->center.x);
    world.rows[3].y = -charge->center.y;
    world.rows[3].z = FLOAT_COMPONENT(charge->center.z);
    if (gameFlags & SplitScreen)
        s.views = 2;
    else
        s.views = 1;
    s.divisor = FLOAT_COMPONENT(s.views);
    s.half = screen;
    if (onlineSessionActive()) {
        s.divisor = 1;
        s.half = 0;
    }
    apiTransform4(&point, &point, &world);
    apiTransform4(&point, &point, &view);
    s.depth = FLOAT_COMPONENT(point.z);
    PROJECT_CHARGE();
    s.vertex.x = 0;
    s.vertex.y = 0;
    s.vertex.z = 0;
    s.vertex.u = (randomBelow(41) + point.x - 20) * 2 / s.divisor;
    s.vertex.v = randomBelow(41) + point.y - 20;
    s.vertex.color = 0xffc0c0c0;
    for (s.ring = 0; s.ring < 8; ++s.ring) {
        s.count = 1;
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS((drawCaptureMesh<TriangleFan, BlendOne>)));
        appendEffectFloat(s.depth);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        // Each fan after the first starts at the previous fan's last vertex.
        APPEND_WORLD_VERTEX(s.vertex);
        for (s.step = 1; s.step < 18; ++s.step) {
            s.angle = wrapAngle(s.step * 0.39269909f + rings->angle[s.ring]);
            point.x = s.vertex.x = cosine(s.angle) * rings->radius;
            point.y = s.vertex.y = -sine(s.angle) * rings->radius;
            point.z = 0;
            point.w = 1;
            apiTransform4(&point, &point, &world);
            apiTransform4(&point, &point, &view);
            PROJECT_CHARGE();
            s.vertex.u = point.x * 2 / s.divisor;
            s.vertex.v = FLOAT_COMPONENT(point.y);
            s.vertex.color = 0xc0c0c0;
            APPEND_WORLD_VERTEX(s.vertex);
            ++s.count;
        }
        appendEffectWord(s.count);
        endEffect();
    }
}
