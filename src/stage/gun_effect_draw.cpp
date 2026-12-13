#include "cut_quad.h"
#include "gun_effect.h"
#include "packet_api.h"
#include "screen.h"

extern int effectViewIndex;

void drawGunFlash(void *data)
{
    GunFlash *current = (GunFlash *)data;
    int count = 1, i;
    if (current->timer > 15)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderGunFlash(current, i);
}

void drawGunSmoke(void *data)
{
    GunSmoke *current = (GunSmoke *)data;
    int count = 1, i;
    if (current->timer > 100)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderGunSmoke(current, i);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 0);
}

void drawGunFireTrail(void *data)
{
    GunFireTrail *current = (GunFireTrail *)data;
    int count = 1, i;
    if (current->timer > 15)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderGunFireTrail(current, i);
}

void drawGunSmokeTrail(void *data)
{
    GunSmokeTrail *current = (GunSmokeTrail *)data;
    int count = 1, i;
    if (current->timer > 60)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderGunSmokeTrail(current, i);
}

void drawGunSparks(void *data)
{
    GunSparks *current = (GunSparks *)data;
    int count = 1, i;
    if (!current->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderGunSparks(current);
    }
}

void renderGunFlash(GunFlash *flash, int view)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    effectView(view, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].v = face[1].v = 96.5f / 256;
    face[2].v = face[3].v = 127.5f / 256;
    for (int i = 0; i < 10; ++i) {
        test = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(flash->position[i].x);
        world.rows[3].y = -flash->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(flash->position[i].z);
        face[0].x = -flash->radius[i] * cosine(flash->angle[i]);
        face[1].x = flash->radius[i] * cosine(flash->angle[i]);
        face[2].x = -flash->radius[i] * cosine(flash->angle[i]);
        face[3].x = flash->radius[i] * cosine(flash->angle[i]);
        face[0].y = -flash->radius[i] * sine(flash->angle[i]);
        face[1].y = -flash->radius[i] * sine(flash->angle[i]);
        face[2].y = flash->radius[i] * sine(flash->angle[i]);
        face[3].y = flash->radius[i] * sine(flash->angle[i]);
        face[0].u = face[2].u = (flash->tile[i] * 32.0f + 0.5f) / 256;
        face[1].u = face[3].u = face[0].u + 31.0f / 256;
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(flash->alpha[i]) << 24) | 0x605050;
        apiTransform4(&test, &test, &world);
        apiTransform4(&test, &test, &viewMatrix);
        if (rejectEffect(view, test))
            continue;
        beginEffect(view);
        if (i < 5)
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        else
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(test.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(face, APPEND_WORLD_VERTEX);
        endEffect();
    }
}

void renderGunSmoke(GunSmoke *smoke, int view)
{
    ApiMatrix world, camera;
    ApiVector4 center, test;
    test = center = ApiVector4(0, 0, 0, 1);
    int i;
    for (i = 0; i < 10; ++i) {
        center.x += smoke->position[i].x;
        center.y += -smoke->position[i].y;
        center.z += smoke->position[i].z;
    }
    center.x /= 10;
    center.y /= 10;
    center.z /= 10;
    center.w = 1;
    effectView(view, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].x = FLOAT_COMPONENT(center.x);
    world.rows[3].y = FLOAT_COMPONENT(center.y);
    world.rows[3].z = FLOAT_COMPONENT(center.z);
    world.rows[3].w = 1;
    TexturedPoint face[4];
    face[0].v = face[1].v = 32.5f / 256;
    face[2].v = face[3].v = 63.5f / 256;
    apiTransform4(&test, &test, &world);
    apiTransform4(&test, &test, &camera);
    if (rejectEffect(view, test))
        return;
    beginEffect(view);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
    appendEffectFloat(test.z);
    appendEffectWord(6);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    int drawn;
    i = 0;
    drawn = 0;
    for (; i < 10; ++i) {
        if (!smoke->phase[i])
            continue;
        if (!smoke->life[i])
            continue;
        face[0].x = smoke->position[i].x - smoke->radius[i] - center.x;
        face[0].y = -smoke->position[i].y - center.y;
        face[0].z = smoke->position[i].z - center.z;
        face[1].x = smoke->position[i].x - center.x;
        face[1].y = -smoke->position[i].y + smoke->radius[i] - center.y;
        face[1].z = smoke->position[i].z - center.z;
        face[2].x = smoke->position[i].x - center.x;
        face[2].y = -smoke->position[i].y - smoke->radius[i] - center.y;
        face[2].z = smoke->position[i].z - center.z;
        face[3].x = smoke->position[i].x + smoke->radius[i] - center.x;
        face[3].y = -smoke->position[i].y - center.y;
        face[3].z = smoke->position[i].z - center.z;
        face[0].u = face[2].u = (smoke->tile[i] * 32.0f + 0.5f) / 256;
        face[1].u = face[3].u = face[0].u + 31.0f / 256;
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(smoke->alpha[i]) << 24) | 0x0a0a0a;
        APPEND_WORLD_VERTEX(face[0]);
        APPEND_WORLD_VERTEX(face[1]);
        APPEND_WORLD_VERTEX(face[3]);
        APPEND_WORLD_VERTEX(face[2]);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
}

void renderGunFireTrail(GunFireTrail *trail, int view)
{
#define TRAIL_SLOTS 5
#define TRAIL_TOP 96.5f
#define TRAIL_ALPHA(i) trail->alpha[i]
#include "gun_trail_draw.inl"
}

void renderGunSmokeTrail(GunSmokeTrail *trail, int view)
{
#define TRAIL_SLOTS 20
#define TRAIL_TOP 32.5f
#define TRAIL_ALPHA(i) (trail->alpha[i] / 2)
#include "gun_trail_draw.inl"
}

void renderGunSparks(GunSparks *sparks)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test(0, 0, 0, 1);
    ScreenPoint line[2];
    effectView(effectViewIndex, &viewMatrix);
    apiIdentity(&world);
    apiTransform4(&test, &test, &viewMatrix);
    if (rejectEffect(effectViewIndex, test))
        return;
    line[0].color = 0x20ff9000;
    line[1].color = 0x80ff9000;
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
    appendEffectFloat(test.z);
    appendEffectWord(WorldColorFormat);
    appendEffectWord(sizeof(ScreenPoint));
    appendEffectMatrix(&world);
    int i, drawn;
    i = 0;
    drawn = 0;
    for (; i < 10; ++i) {
        line[0].x = FLOAT_COMPONENT(sparks->position[i].x);
        line[0].y = -sparks->position[i].y;
        line[0].z = FLOAT_COMPONENT(sparks->position[i].z);
        line[1].x = FLOAT_COMPONENT(sparks->anchor[i].x);
        line[1].y = -sparks->anchor[i].y;
        line[1].z = FLOAT_COMPONENT(sparks->anchor[i].z);
        APPEND_SOLID_VERTEX(line[0]);
        APPEND_SOLID_VERTEX(line[1]);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
}
