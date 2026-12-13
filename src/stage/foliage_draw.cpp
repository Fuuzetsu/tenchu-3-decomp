#include "effect_render.h"
#include "effect_vertices.h"
#include "foliage.h"
#include "linkage.h"

DATA_SECTION Vec4 cherryCorners[4] = {
    {3, 0, 0, 0}, {0, 0, 3, 0}, {0, 0, -3, 0}, {-3, 0, 0, 0}
};
DATA_SECTION unsigned short cherryColumns[2] = {520, 520};

DATA_SECTION Vec4 mapleCorners[4] = {
    {16, 0, 0, 0}, {0, 0, 16, 0}, {0, 0, -16, 0}, {-16, 0, 0, 0}
};

#define DRAW_LEAF() \
    apiTransform4(&center, &center, &view); \
    if (rejectEffect(0, center)) \
        continue; \
    beginEffect(0); \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>)); \
    appendEffectFloat(center.z); \
    appendEffectWord(4); \
    appendEffectWord(WorldTextureFormat); \
    appendEffectWord(sizeof(TexturedPoint)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_WORLD_VERTEX); \
    endEffect()

void renderCherryPetals(CherryPetals *effect)
{
    ApiMatrix rotation, view, world;
    ApiVector4 center, origin;
    TexturedPoint v[4];
    origin = ApiVector4(0, 0, 0, 1);
    effectView(0, &view);
    v[0].v = v[2].v = 176.5f / 256;
    v[1].v = v[3].v = 191.5f / 256;
    for (int i = 0; i < 20; ++i) {
        for (int j = 0; j < 4; ++j) {
            apiTranslation(&world, cherryCorners[j].x, cherryCorners[j].y, cherryCorners[j].z);
            apiYawPitchRoll(&rotation, effect->rotation[i].y, effect->rotation[i].x, effect->rotation[i].z);
            world = rotation * world;
            apiTransform4(&center, &origin, &world);
            v[j].x = FLOAT_COMPONENT(center.x);
            v[j].y = FLOAT_COMPONENT(center.y);
            v[j].z = FLOAT_COMPONENT(center.z);
        }
        apiTranslation(&world, effect->position[i].x, -effect->position[i].y, effect->position[i].z);
        v[0].u = v[1].u = cherryColumns[i % 2] / 4096.0f;
        v[2].u = v[3].u = v[0].u + 15.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            ((unsigned(effect->alpha[i]) << 1) << 24) | 0x744444;
        apiTransform4(&center, &origin, &world);
        DRAW_LEAF();
    }
}

void renderMapleLeaves(MapleLeaves *effect)
{
    ApiMatrix base, view, world, rotation;
    ApiVector4 center;
    TexturedPoint v[4];
    effectView(0, &view);
    v[0].v = v[2].v = 0.5f / 256;
    v[1].v = v[3].v = 31.5f / 256;
    for (int i = 0; i < 20; ++i) {
        if (!effect->phase[i])
            continue;
        if (!inMapleRegion(&effect->position[i]))
            continue;
        apiTranslation(&world, effect->position[i].x, -effect->position[i].y, effect->position[i].z);
        apiYawPitchRoll(&rotation, effect->rotation[i].y, effect->rotation[i].x, effect->rotation[i].z);
        world = rotation * world;
        center = ApiVector4(0, 0, 0, 1);
        for (int j = 0; j < 4; ++j) {
            v[j].x = mapleCorners[j].x;
            v[j].y = mapleCorners[j].y;
            v[j].z = mapleCorners[j].z;
            center.x += mapleCorners[j].x;
            center.y += mapleCorners[j].y;
            center.z += mapleCorners[j].z;
        }
        center /= 4;
        center.w = 1;
        apiTransform4(&center, &center, &world);
        v[0].u = v[1].u = (effect->tile[i] * 32 + 128.5f) / 256;
        v[2].u = v[3].u = v[0].u + 31.0f / 256;
        switch (effect->tile[i]) {
        case 0:
            v[0].color = (unsigned(effect->alpha[i]) << 24) | 0x808080;
            break;
        case 1:
            v[0].color = (unsigned(effect->alpha[i]) << 24) | 0xff9128;
            break;
        default:
            if (!(i % 2))
                v[0].color = (unsigned(effect->alpha[i]) << 24) | 0xc3945a;
            else
                v[0].color = (unsigned(effect->alpha[i]) << 24) | 0xc37864;
        }
        v[1].color = v[2].color = v[3].color = v[0].color;
        DRAW_LEAF();
    }
}
