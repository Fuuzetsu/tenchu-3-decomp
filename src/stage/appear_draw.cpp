#include "appear.h"
#include "cut_quad.h"

void drawAppearSpot(Appearance *effect)
{
    AppearSpot *spot = &effect->spot;
    (void)spot;
    renderAppearSpot(effect);
}

void drawAppearRing(Appearance *effect)
{
    AppearRing *ring = &effect->ring;
    (void)ring;
    renderAppearRing(effect);
}

void drawAppearCloud(Appearance *effect)
{
    AppearCloud *cloud = &effect->cloud;
    (void)cloud;
    renderAppearCloud(effect);
}

void renderAppearSpot(Appearance *effect)
{
    AppearSpot *emitter = &effect->spot;
    ApiMatrix world, camera;
    ApiVector4 origin;
    TexturedPoint points[4];
    int frame;
    effectView(0, &camera);
    apiIdentity(&world);
    world.rows[3].x = FLOAT_COMPONENT(effect->origin.x);
    world.rows[3].y = -effect->origin.y;
    world.rows[3].z = FLOAT_COMPONENT(effect->origin.z);
    points[0].x = -emitter->size;
    points[0].z = -emitter->size;
    points[1].x = FLOAT_COMPONENT(emitter->size);
    points[1].z = -emitter->size;
    points[2].x = -emitter->size;
    points[2].z = FLOAT_COMPONENT(emitter->size);
    points[3].x = FLOAT_COMPONENT(emitter->size);
    points[3].z = FLOAT_COMPONENT(emitter->size);
    points[0].y = points[1].y = points[2].y = points[3].y = effect->origin.y - 1;
    frame = randomBelow(4);
    points[0].u = frame * 0.125f;
    points[0].v = 0;
    points[1].u = frame * 0.125f + 0.125f;
    points[1].v = 0;
    points[2].u = frame * 0.125f;
    points[2].v = 0.125f;
    points[3].u = frame * 0.125f + 0.125f;
    points[3].v = 0.125f;
    points[0].color = points[1].color = points[2].color = points[3].color = unsigned(emitter->alpha) << 24;
    origin = ApiVector4(0, 0, 0, 1);
    EMIT_CUT_QUAD(world, camera, origin, points, InverseSourceAlpha, 6, return);
}

// Each pair covers the base and rim at one angle. Thirty-three
// pairs trace the same sixteen segments twice and close the strip.
void renderAppearRing(Appearance *effect)
{
    AppearRing *emitter = &effect->ring;
    ApiMatrix world;
    int j;
    apiIdentity(&world);
    world.rows[3].x = FLOAT_COMPONENT(effect->origin.x);
    world.rows[3].y = -effect->origin.y;
    world.rows[3].z = FLOAT_COMPONENT(effect->origin.z);
    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS((drawTextureMesh<TriangleStrip, InverseSourceAlpha>)));
    appendEffectFloat(0);
    appendEffectWord(2);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    for (j = 0; j < 66; ++j) {
        Vec4 point;
        TexturedPoint vertex;
        if (!(j % 2)) {
            point.x = sine(wrapAngle((j / 2) * 6.2831855f / 16)) * 80;
            point.z = cosine(wrapAngle((j / 2) * 6.2831855f / 16)) * 80;
            point.y = 0;
        } else {
            point.x = sine(wrapAngle((j / 2) * 6.2831855f / 16)) * 80;
            point.z = cosine(wrapAngle((j / 2) * 6.2831855f / 16)) * 80;
            point.y = FLOAT_COMPONENT(emitter->height[(j / 2) % 16]);
        }
        vertex.x = FLOAT_COMPONENT(point.x);
        vertex.y = -point.y;
        vertex.z = FLOAT_COMPONENT(point.z);
        vertex.u = (((j / 2) % 2) * 31 + 192.5f) / 256;
        vertex.v = (127 - (j % 2) * 63 + 0.5f) / 256;
        if (!(j % 2))
            vertex.color = unsigned(emitter->alpha) << 24;
        else
            vertex.color = 0;
        APPEND_WORLD_VERTEX(vertex);
    }
    appendEffectWord(j);
    endEffect();
}

void renderAppearCloud(Appearance *effect)
{
    AppearCloud *emitter = &effect->cloud;
    ApiMatrix inverseView, camera;
    ApiVector4 origin;
    TexturedPoint points[4];
    int j;
    effectView(0, &camera);
    apiInverse(&inverseView, 0, &camera);
    inverseView.rows[3].w = 1;
    points[0].z = points[1].z = points[2].z = points[3].z = 0;
    points[0].u = points[2].u = 0.5f / 256;
    points[1].u = points[3].u = 31.5f / 256;
    points[0].v = points[1].v = 224.5f / 256;
    points[2].v = points[3].v = 255.5f / 256;
    for (j = 0; j < 20; ++j) {
        float sinAngle, cosAngle, height, r;
        if (!emitter->phase[j])
            continue;
        if (!emitter->alpha[j])
            continue;
        sinAngle = sine(emitter->angle[j]);
        cosAngle = cosine(emitter->angle[j]);
        height = -10;
        r = FLOAT_COMPONENT(emitter->radius[j]);
        inverseView.rows[3].x = sinAngle * r + effect->origin.x;
        inverseView.rows[3].y = -(height + effect->origin.y);
        inverseView.rows[3].z = cosAngle * r + effect->origin.z;
        points[0].x = -emitter->size[j];
        points[0].y = -emitter->size[j];
        points[1].x = FLOAT_COMPONENT(emitter->size[j]);
        points[1].y = -emitter->size[j];
        points[2].x = -emitter->size[j];
        points[2].y = FLOAT_COMPONENT(emitter->size[j]);
        points[3].x = FLOAT_COMPONENT(emitter->size[j]);
        points[3].y = FLOAT_COMPONENT(emitter->size[j]);
        points[0].color = points[1].color = points[2].color = points[3].color =
            unsigned(emitter->alpha[j] >> 1) << 24;
        origin = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(inverseView, camera, origin, points, BlendOne, 6);
    }
}
