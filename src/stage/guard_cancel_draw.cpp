#include "cut_quad.h"
#include "guard_cancel.h"
#include "packet_api.h"
#include "screen.h"

extern int effectViewIndex;

void drawGuardFlash(GuardCancel *effect, GuardFlash *flash)
{
    int count = 1, i;
    if (!flash->phase)
        return;
    selectPacketLayer(6, 0);
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderGuardFlash(effect, flash, i);
}

void drawGuardSparks(GuardCancel *effect, GuardSparks *sparks)
{
    int count = 1, i;
    if (!sparks->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderGuardSparks(effect, sparks);
    }
}

void drawGuardWaves(GuardCancel *effect, GuardWaves *waves)
{
    int count = 1, i;
    if (!waves->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        if (waves->alpha)
            renderGuardWaves(effect, waves);
    }
}

void renderGuardFlash(GuardCancel *effect, GuardFlash *flash, int screen)
{
    ApiMatrix world, camera;
    ApiVector4 test(0, 0, 0, 1);
    TexturedPoint face[4];
    effectView(screen, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].x = FLOAT_COMPONENT(effect->center.x);
    world.rows[3].y = -effect->center.y;
    world.rows[3].z = FLOAT_COMPONENT(effect->center.z);
    world.rows[3].w = 1;
    face[0].x = cosine(flash->angle) * 100;
    face[0].y = -sine(flash->angle) * 100;
    face[1].x = -sine(flash->angle) * 100;
    face[1].y = -cosine(flash->angle) * 100;
    face[2].x = sine(flash->angle) * 100;
    face[2].y = cosine(flash->angle) * 100;
    face[3].x = -cosine(flash->angle) * 100;
    face[3].y = sine(flash->angle) * 100;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].u = face[1].u = 0.5f / 256;
    face[2].u = face[3].u = 111.5f / 256;
    face[0].v = face[2].v = 128.5f / 256;
    face[1].v = face[3].v = 239.5f / 256;
    face[0].color = face[1].color = face[2].color = face[3].color =
        (unsigned(flash->alpha) << 24) | 0x808080;
    QUEUE_EFFECT_QUAD(screen, world, camera, test, face, drawTextureQuad<BlendOne>, 8, return);
}

void renderGuardSparks(GuardCancel *effect, GuardSparks *sparks)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test(0, 0, 0, 1);
    int i, drawn;
    ScreenPoint line[2];
    for (i = 0; i < 40; ++i) {
        test.x += sparks->point[i][0].x;
        test.y += -sparks->point[i][0].y;
        test.z += sparks->point[i][0].z;
    }
    test /= 40;
    test.w = 1;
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
    for (i = 0, drawn = 0; i < 40; ++i) {
        if (!sparks->life[i])
            continue;
        line[0].x = FLOAT_COMPONENT(sparks->point[i][0].x);
        line[0].y = -sparks->point[i][0].y;
        line[0].z = FLOAT_COMPONENT(sparks->point[i][0].z);
        line[1].x = FLOAT_COMPONENT(sparks->point[i][1].x);
        line[1].y = -sparks->point[i][1].y;
        line[1].z = FLOAT_COMPONENT(sparks->point[i][1].z);
        line[0].color = (unsigned(sparks->alpha[i]) << 24) | 0xff8850;
        line[1].color = 0xffe890;
        APPEND_SOLID_VERTEX(line[0]);
        APPEND_SOLID_VERTEX(line[1]);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
}

void renderGuardWaves(GuardCancel *effect, GuardWaves *waves)
{
    ApiMatrix world, camera;
    ApiVector4 test;
    effectView(effectViewIndex, &camera);
    apiIdentity(&world);
    for (int i = 0; i < 2; ++i) {
        int j;
        TexturedPoint face[4];
        test = ApiVector4(0, 0, 0, 1);
        for (j = 0; j < 4; ++j) {
            face[j].x = waves->point[i][j].x;
            face[j].y = -waves->point[i][j].y;
            face[j].z = waves->point[i][j].z;
            test.x += face[j].x;
            test.y += face[j].y;
            test.z += face[j].z;
        }
        test /= 4;
        test.w = 1;
        face[0].u = 224.0f / 256;
        face[0].v = 32.0f / 256;
        face[1].u = 1;
        face[1].v = 32.0f / 256;
        face[2].u = 224.0f / 256;
        face[2].v = 64.0f / 256;
        face[3].u = 1;
        face[3].v = 64.0f / 256;
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(waves->alpha) << 24) | 0x1c1c1c;
        QUEUE_EFFECT_QUAD(effectViewIndex, world, camera, test, face,
                          drawTextureQuad<InverseSourceAlpha>, 6, continue);
    }
}
