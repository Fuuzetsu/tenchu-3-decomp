#include "controller.h"
#include "cut_quad.h"
#include "kim_to.h"
#include "screen.h"
#include "screen_capture.h"

extern int effectViewIndex;

#define SAMPLE_EDGE(edge, first, last) \
    cubicSpline(&s.point, s.t, &edge[first], &edge[segment], &edge[segment + 1], &edge[last])

void renderTornado(Tornado *effect)
{
    ApiMatrix world, view, projection;
    ApiVector4 point;
    effectProjection(effectViewIndex, &projection);
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    for (int i = 0; i < 12; ++i) {
        if (!effect->phase[i])
            continue;
        beginEffect(effectViewIndex);
        appendEffectWord(EFFECT_ADDRESS((drawCaptureMesh<TriangleStrip, InverseSourceAlpha>)));
        appendEffectFloat(0);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        int segment;
        Vec4 tip[12], inner[12];
        for (segment = 0; segment < 12; ++segment) {
            copyVector(&tip[segment], &effect->outer[i][segment]);
            copyVector(&inner[segment], &effect->inner[i][segment]);
        }
        struct {
            TexturedPoint vertex;
            int half;
            float divisor, views;
            Vec4 point;
            float t;
            int index;
        } s;
        for (segment = 0; segment < 11; ++segment) {
            for (s.index = 0; s.index < 4; ++s.index) {
#define LAST_SPAN 10
#define RIBBON_SUBDIVISIONS 2
#include "ribbon_sample.inl"
#define CURRENT_SAMPLE
#define RIBBON_HALF s.half
#include "ribbon_project.inl"
#undef RIBBON_HALF
#undef CURRENT_SAMPLE
                short alpha = (short)(effect->alpha[i] -
                    (s.index + segment * 2) * effect->alpha[i] / 24);
                s.vertex.color = (unsigned(alpha * 3 / 2) << 24) | 0xaaaaaa;
                APPEND_WORLD_VERTEX(s.vertex);
            }
        }
        appendEffectWord(s.index * segment);
        endEffect();
    }
}

#undef SAMPLE_EDGE
#define SAMPLE_EDGE(edge, first, last) \
    cubicSpline(&s.point, s.t, &ribbon->edge[side][first], &ribbon->edge[side][segment], \
                &ribbon->edge[side][segment + 1], &ribbon->edge[side][last])

void renderKimRibbons(KimTo *effect, KimRibbons *ribbon)
{
    ApiMatrix world, view, projection;
    ApiVector4 point;
    effectProjection(effectViewIndex, &projection);
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    for (int side = 0; side < 2; ++side) {
        beginEffect(effectViewIndex);
        appendEffectWord(EFFECT_ADDRESS((drawCaptureMesh<TriangleStrip, InverseSourceAlpha>)));
        appendEffectFloat(0);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        int segment;
        struct {
            TexturedPoint vertex;
            int half;
            float divisor, views;
            Vec4 point;
            float t;
            int index;
        } s;
        float lastV[2], lastU[2];
        for (segment = 0; segment < 5; ++segment) {
            for (s.index = 0; s.index < ribbon->subdivisions * 2; ++s.index) {
#define LAST_SPAN 4
#include "ribbon_sample.inl"
#define RIBBON_HALF s.half
#include "ribbon_project.inl"
#undef RIBBON_HALF
                unsigned char alpha = (unsigned char)((ribbon->subdivisions * 5 * 2 -
                    (s.index + ribbon->subdivisions * segment * 2)) * 255 /
                    (ribbon->subdivisions * 5 * 2));
                s.vertex.color = (unsigned(alpha) << 24) | 0xc08080;
                APPEND_WORLD_VERTEX(s.vertex);
            }
        }
        appendEffectWord(segment * s.index);
        endEffect();
    }
}

void renderKimRing(KimTo *effect, KimRing *ring)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test(0, 0, 0, 1);
    TexturedPoint face[4];
    effectView(effectViewIndex, &viewMatrix);
    apiIdentity(&world);
    world.rows[3].x = FLOAT_COMPONENT(ring->center.x);
    world.rows[3].y = -ring->center.y;
    world.rows[3].z = FLOAT_COMPONENT(ring->center.z);
    face[0].x = FLOAT_COMPONENT(ring->radius);
    face[1].x = 0;
    face[2].x = 0;
    face[3].x = -ring->radius;
    face[0].y = face[1].y = face[2].y = face[3].y = 0;
    face[0].z = 0;
    face[1].z = FLOAT_COMPONENT(ring->radius);
    face[2].z = -ring->radius;
    face[3].z = 0;
    face[0].u = 0.5f;
    face[0].v = 0.125f;
    face[1].u = 0.625f;
    face[1].v = 0.125f;
    face[2].u = 0.5f;
    face[2].v = 0.25f;
    face[3].u = 0.625f;
    face[3].v = 0.25f;
    face[0].color = face[1].color = face[2].color = face[3].color =
        (unsigned(ring->alpha) << 24) | 0xffffff;
    QUEUE_EFFECT_QUAD(effectViewIndex, world, viewMatrix, test, face, drawTextureQuad<BlendOne>, 6, return);
}

void renderKimDust(KimTo *effect, KimDust *dust, int view)
{
    ApiMatrix world, camera;
    ApiVector4 test;
    test = ApiVector4(0, 0, 0, 1);
    TexturedPoint face[4];
    effectView(view, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].v = face[1].v = 32.5f / 256;
    face[2].v = face[3].v = 63.5f / 256;
    for (int i = 0; i < 20; ++i) {
        if (!dust->phase[i])
            continue;
        test = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(dust->position[i].x);
        world.rows[3].y = -dust->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(dust->position[i].z);
        face[0].x = -dust->radius[i];
        face[0].y = -dust->radius[i];
        face[1].x = -dust->radius[i];
        face[1].y = FLOAT_COMPONENT(dust->radius[i]);
        face[2].x = FLOAT_COMPONENT(dust->radius[i]);
        face[2].y = -dust->radius[i];
        face[3].x = FLOAT_COMPONENT(dust->radius[i]);
        face[3].y = FLOAT_COMPONENT(dust->radius[i]);
        face[0].u = face[2].u = (dust->tile[i] * 32.0f + 0.5f) / 256;
        face[1].u = face[3].u = face[0].u + 31.0f / 256;
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(dust->alpha[i]) << 24) | 0x202020;
        QUEUE_EFFECT_QUAD(view, world, camera, test, face, drawTextureQuad<InverseSourceAlpha>, 6, continue);
    }
}
