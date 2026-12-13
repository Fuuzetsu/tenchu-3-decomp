#include "controller.h"
#include "cut_quad.h"
#include "gatotu.h"
#include "screen.h"
#include "screen_capture.h"

extern int effectViewIndex;

void renderGatotuSmoke(GatotuCharge *effect, GatotuSmoke *smoke, int view)
{
    float top = 160.5f / 256, bottom = top + 31.0f / 256;
    ApiMatrix camera, world;
    effectView(view, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    for (int i = 0; i < 32; ++i) {
        if (!smoke->phase[i])
            continue;
        if (!smoke->timer[i])
            continue;
        float left = ((smoke->tile[i] * 32 << 4) + 8) / 4096.0f;
        float right = left + 31.0f / 256;
        unsigned color = toARGB((unsigned(smoke->alpha[i]) << 24) | 0x141215);
        float x = cosine(smoke->angle[i]) * smoke->radius[i];
        float y = sine(smoke->angle[i]) * smoke->radius[i];
        TexturedPoint vertices[4];
        vertices[0].set(-x, y, 0, color, left, top);
        vertices[1].set(y, x, 0, color, right, top);
        vertices[2].set(-y, -x, 0, color, left, bottom);
        vertices[3].set(x, -y, 0, color, right, bottom);
        world.rows[3].x = FLOAT_COMPONENT(smoke->position[i].x);
        world.rows[3].y = -smoke->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(smoke->position[i].z);
        ApiVector4 point(0, 0, 0, 1);
        QUEUE_EFFECT_QUAD(view, world, camera, point, vertices, drawTextureQuad<BlendOne>, 6, continue);
    }
}

#define GLOW_VIEW() \
    float left = 224.5f / 256, right = left + 31.0f / 256; \
    float top = 64.5f / 256, bottom = top + 31.0f / 256; \
    ApiMatrix camera, world; \
    effectView(view, &camera); \
    apiInverse(&world, 0, &camera); \
    world.rows[3].w = 1

#define GLOW_FACE(center, opacity, size, skip) \
    unsigned color = toARGB((unsigned(opacity) << 24) | 0x464447); \
    float radius = size; \
    TexturedPoint vertices[4]; \
    vertices[0].set(-radius, radius, 0, color, left, top); \
    vertices[1].set(radius, radius, 0, color, right, top); \
    vertices[2].set(-radius, -radius, 0, color, left, bottom); \
    vertices[3].set(radius, -radius, 0, color, right, bottom); \
    ApiVector4 point; \
    point.x = FLOAT_COMPONENT(center.x); \
    point.y = FLOAT_COMPONENT(center.y); \
    point.z = FLOAT_COMPONENT(center.z); \
    world.rows[3].x = point[0]; \
    world.rows[3].y = -point[1]; \
    world.rows[3].z = point[2]; \
    point.x = point.y = point.z = 0; \
    point.w = 1; \
    QUEUE_EFFECT_QUAD(view, world, camera, point, vertices, drawTextureQuad<BlendOne>, 6, skip)

void renderGatotuGlow(GatotuCharge *effect, GatotuGlow *glow, int view)
{
    GLOW_VIEW();
    GLOW_FACE(effect->base, glow->alpha, FLOAT_COMPONENT(glow->radius), return);
}

void renderGatotuSparks(GatotuCharge *effect, GatotuSparks *sparks, int view)
{
    GLOW_VIEW();
    for (int i = 0; i < 10; ++i) {
        if (!sparks->phase[i])
            continue;
        GLOW_FACE(sparks->position[i], sparks->alpha[i], 3, continue);
    }
}

void renderGatotuFlash(GatotuRelease *effect, GatotuFlash *flash, int view)
{
    GLOW_VIEW();
    GLOW_FACE(flash->center, flash->alpha, FLOAT_COMPONENT(flash->radius), return);
}

void renderGatotuFan(GatotuRelease *effect, GatotuFan *fan)
{
    ApiMatrix world, view, projection;
    ApiVector4 point;
    TexturedPoint face[3];
    effectProjection(effectViewIndex, &projection);
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    face[0].color = 0x80ffffff;
    face[1].color = face[2].color = 0xffffff;
    float views, divisor;
    int half;
    if (gameFlags & SplitScreen)
        views = 2;
    else
        views = 1;
    divisor = FLOAT_COMPONENT(views);
    half = effectViewIndex;
    if (onlineSessionActive()) {
        divisor = 1;
        half = 0;
    }
    for (int i = 0; i < 3; ++i) {
        point.x = face[i].x = fan->points[i].x;
        point.y = face[i].y = -fan->points[i].y;
        point.z = face[i].z = fan->points[i].z;
        point.w = 1;
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        apiTransform4(&point, &point, &projection);
        if (point.w != 0.0f) {
            point.x /= point.w;
            point.y /= point.w;
        }
        point.x = captureWidth / 4 * point.x + captureWidth / 4 + half * (captureWidth / 2);
        point.y = -(captureHeight / 2) * point.y + captureHeight / 2;
        face[i].u = point.x * 2 / divisor + 5;
        face[i].v = point.y + 5;
    }
    point.x = (face[0].x + face[1].x + face[2].x) / 3;
    point.y = (face[0].y + face[1].y + face[2].y) / 3;
    point.z = (face[0].z + face[1].z + face[2].z) / 3;
    point.w = 1;
    apiTransform4(&point, &point, &world);
    apiTransform4(&point, &point, &view);
    if (rejectEffect(effectViewIndex, point))
        return;
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS((drawCaptureMesh<TriangleStrip, InverseSourceAlpha>)));
    appendEffectFloat(point.z);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    APPEND_WORLD_VERTEX(face[0]);
    APPEND_WORLD_VERTEX(face[1]);
    APPEND_WORLD_VERTEX(face[2]);
    appendEffectWord(3);
    endEffect();
}

void renderGatotuBeam(GatotuRelease *effect, GatotuBeam *beam)
{
    ApiMatrix camera, world;
    ApiVector4 test;
    TexturedPoint face[4];
    effectView(effectViewIndex, &camera);
    apiIdentity(&world);
#define BEAM_POINT(n, p) \
    face[n].x = FLOAT_COMPONENT(p.x); \
    face[n].y = -p.y; \
    face[n].z = FLOAT_COMPONENT(p.z)
    BEAM_POINT(0, beam->end);
    BEAM_POINT(1, beam->end);
    BEAM_POINT(2, beam->start);
    BEAM_POINT(3, beam->start);
#undef BEAM_POINT
    face[0].y -= 20;
    face[1].y += 20;
    face[2].y -= 20;
    face[3].y += 20;
    face[0].u = face[1].u = 255.5f / 256;
    face[2].u = face[3].u = 128.5f / 256;
    face[0].v = face[2].v = 240.5f / 256;
    face[1].v = face[3].v = 255.5f / 256;
    face[0].color = face[1].color = (unsigned(beam->alpha) << 24) | 0x808080;
    face[2].color = face[3].color = 0x808080;
    test.x = (face[0].x + face[1].x + face[2].x + face[3].x) / 4;
    test.y = (face[0].y + face[1].y + face[2].y + face[3].y) / 4;
    test.z = (face[0].z + face[1].z + face[2].z + face[3].z) / 4;
    test.w = 1;
    QUEUE_EFFECT_QUAD(effectViewIndex, world, camera, test, face, drawTextureQuad<InverseSourceAlpha>, 8, return);
}
