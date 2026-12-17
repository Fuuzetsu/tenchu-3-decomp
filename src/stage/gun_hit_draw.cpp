#include "cut_quad.h"
#include "gun_effect.h"
#include "screen.h"

extern int effectViewIndex;

void drawGunHitFlash(void *data)
{
    GunHitFlash *current = (GunHitFlash *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderGunHitFlash(current, i);
}

void drawGunHitSmoke(void *data)
{
    GunHitSmoke *current = (GunHitSmoke *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderGunHitSmoke(current, i);
}

void drawGunHitSparks(void *data)
{
    GunHitSparks *current = (GunHitSparks *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderGunHitSparks(current);
    }
}

void renderGunHitFlash(GunHitFlash *cloud, int screen)
{
#define SLOTS 10
#define TOP 96.5f
#define BLEND BlendOne
#define TINT 0x606060
#include "gun_hit_quad.inl"
}

void renderGunHitSmoke(GunHitSmoke *cloud, int screen)
{
#define SLOTS 5
#define TOP 32.5f
#define BLEND InverseSourceAlpha
#define TINT 0x101010
#include "gun_hit_quad.inl"
}

void renderGunHitSparks(GunHitSparks *sparks)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test(0, 0, 0, 1);
    int i, drawn;
    ScreenPoint line[2];
    effectView(effectViewIndex, &viewMatrix);
    apiIdentity(&world);
    apiTransform4(&test, &test, &viewMatrix);
    if (rejectEffect(effectViewIndex, test))
        return;
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
    appendEffectFloat(test.z);
    appendEffectWord(WorldColorFormat);
    appendEffectWord(sizeof(ScreenPoint));
    appendEffectMatrix(&world);
    for (i = 0, drawn = 0; i < 20; ++i) {
        if (!sparks->phase[i])
            continue;
        if (!sparks->life[i])
            continue;
        line[0].x = FLOAT_COMPONENT(sparks->point[i][0].x);
        line[0].y = -sparks->point[i][0].y;
        line[0].z = FLOAT_COMPONENT(sparks->point[i][0].z);
        line[1].x = FLOAT_COMPONENT(sparks->point[i][3].x);
        line[1].y = -sparks->point[i][3].y;
        line[1].z = FLOAT_COMPONENT(sparks->point[i][3].z);
        line[0].color = 0xffe890;
        line[1].color = (unsigned(sparks->alpha[i]) << 24) | 0xff8850;
        APPEND_SOLID_VERTEX(line[0]);
        APPEND_SOLID_VERTEX(line[1]);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
}
