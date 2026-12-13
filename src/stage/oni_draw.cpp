#include "controller.h"
#include "screen_capture.h"
#include "cut_quad.h"
#include "model_motion.h"
#include "oni_effect.h"
#include "screen.h"
#include "view.h"

extern int effectViewIndex;

void renderOniDrop(OniDrop *drop, int view)
{
    ApiMatrix world, camera;
    ApiVector4 test(0, 0, 0, 1);
    TexturedPoint face[4];
    effectView(view, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].x = FLOAT_COMPONENT(drop->position.x);
    world.rows[3].y = -drop->position.y;
    world.rows[3].z = FLOAT_COMPONENT(drop->position.z);
    world.rows[3].w = 1;
    face[0].x = -0.6f;
    face[0].y = -0.6f;
    face[1].x = 0.6f;
    face[1].y = -0.6f;
    face[2].x = -0.6f;
    face[2].y = 0.15f;
    face[3].x = 0.6f;
    face[3].y = 0.15f;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].u = face[2].u = 128.5f / 256;
    face[1].u = face[3].u = 143.5f / 256;
    face[0].v = face[1].v = 32.5f / 256;
    face[2].v = face[3].v = 47.5f / 256;
    face[0].color = face[1].color = face[2].color = face[3].color = 0x80800000;
    QUEUE_EFFECT_QUAD(view, world, camera, test, face, drawTextureQuad<InverseSourceAlpha>, 2, return);
}

void renderOniBand(OniBand *band)
{
    // The original constructs a third matrix even though this mesh uses identity.
    ApiMatrix world, camera, transform;
    ApiVector4 test;
    Vec4 offset;
    Matrix4 around, attachment;
    TexturedPoint out;
    int j;
    effectView(effectViewIndex, &camera);
    apiIdentity(&world);
    offset.x = 0;
    offset.y = FLOAT_COMPONENT(band->radius);
    offset.z = FLOAT_COMPONENT(band->offset);
    offset.w = 1;
    applyRotationZ(&around, &identity, wrapAngle(band->angle));
    attachmentMatrix(&attachment, band->model, 14, 0);
    multiplyMatrices(&around, &attachment, &around);
    applyMatrix(&offset, &around, &offset);
    test.x = FLOAT_COMPONENT(offset.x);
    test.y = -offset.y;
    test.z = FLOAT_COMPONENT(offset.z);
    test.w = 1;
    apiTransform4(&test, &test, &world);
    apiTransform4(&test, &test, &camera);
    if (rejectEffect(effectViewIndex, test))
        return;
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS((drawTextureMesh<TriangleStrip, InverseSourceAlpha>)));
    appendEffectFloat(test.z);
    appendEffectWord(8);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    out.color = 0x7c0b070a;
    for (j = 0; j < 12; ++j) {
        offset.x = 0;
        offset.y = FLOAT_COMPONENT(band->radius);
        offset.z = (j % 2) * -20.0f + band->offset;
        offset.w = 1;
        applyRotationZ(&around, &identity, wrapAngle((j / 2) / 5.0f * 6.2831855f + band->angle));
        multiplyMatrices(&around, &attachment, &around);
        applyMatrix(&offset, &around, &offset);
        out.x = FLOAT_COMPONENT(offset.x);
        out.y = -offset.y;
        out.z = FLOAT_COMPONENT(offset.z);
        out.u = (j / 2 * 6 + 128.5f) / 256;
        out.v = (band->tile * 16 + 128.5f + j % 2 * 16) / 256;
        APPEND_WORLD_VERTEX(out);
    }
    appendEffectWord(j);
    endEffect();
}

void renderOniFire(OniFire *fire, int view)
{
    ApiMatrix world, camera;
    ApiVector4 test;
    TexturedPoint face[4];
    effectView(view, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].v = face[1].v = 160.5f / 256;
    face[2].v = face[3].v = 191.5f / 256;
    for (int i = 0; i < 20; ++i) {
        if (!fire->phase[i])
            continue;
        if (!fire->life[i])
            continue;
        test = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(fire->position[i].x);
        world.rows[3].y = -fire->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(fire->position[i].z);
        face[0].x = -cosine(fire->angle[i]) * fire->radius[i];
        face[0].y = -sine(fire->angle[i]) * fire->radius[i];
        face[1].x = sine(fire->angle[i]) * fire->radius[i];
        face[1].y = -cosine(fire->angle[i]) * fire->radius[i];
        face[2].x = -sine(fire->angle[i]) * fire->radius[i];
        face[2].y = cosine(fire->angle[i]) * fire->radius[i];
        face[3].x = cosine(fire->angle[i]) * fire->radius[i];
        face[3].y = sine(fire->angle[i]) * fire->radius[i];
        face[0].u = face[2].u = (fire->tile[i] * 32.0f + 0.5f) / 256;
        face[1].u = face[3].u = face[0].u + 31.0f / 256;
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(fire->alpha[i] / 10) << 24) | 0x8358a5;
        QUEUE_EFFECT_QUAD(view, world, camera, test, face, drawTextureQuad<BlendOne>, 6, continue);
    }
}

void renderOniMirror(OniMirror *mist, int viewIndex)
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
    for (int i = 0; i < 10; ++i) {
        if (!mist->phase[i])
            continue;
        world.rows[3].x = FLOAT_COMPONENT(mist->position[i].x);
        world.rows[3].y = -mist->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(mist->position[i].z);
        v[0].x = -mist->radius[i];
        v[1].x = 0;
        v[2].x = 0;
        v[3].x = FLOAT_COMPONENT(mist->radius[i]);
        v[0].y = 0;
        v[1].y = -mist->radius[i];
        v[2].y = FLOAT_COMPONENT(mist->radius[i]);
        v[3].y = 0;
#include "capture_quad.inl"
    }
}

#define SAMPLE_EDGE(edge, first, last) \
    cubicSpline(&s.point, s.t, &ribbon->edge[side][first], &ribbon->edge[side][segment], \
                &ribbon->edge[side][segment + 1], &ribbon->edge[side][last])

void renderOniAura(OniAura *ribbon, int side)
{
    ApiMatrix world, view, projection;
    ApiVector4 point;
    effectProjection(effectViewIndex, &projection);
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS((drawCaptureMesh<TriangleStrip, InverseSourceAlpha>)));
    appendEffectFloat(0);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    {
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
        for (segment = 0; segment < 7; ++segment) {
            for (s.index = 0; s.index < ribbon->subdivisions * 2; ++s.index) {
#include "ribbon_sample.inl"
#define RIBBON_HALF s.half
#include "ribbon_project.inl"
#undef RIBBON_HALF
                // The original fade uses the product of the two loop indices.
                s.vertex.color = (unsigned((ribbon->subdivisions * 7 * 2 -
                    (segment * s.index + s.index)) * 2 - 2) << 24) | 0xe0e0e0;
                APPEND_WORLD_VERTEX(s.vertex);
            }
        }
        appendEffectWord(segment * s.index);
    }
    endEffect();
}
