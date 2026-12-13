#include "arm_effect.h"
#include "cut_quad.h"
#include "screen.h"
#include "send_effect.h"
#include "view.h"

extern int effectViewIndex;

Task *createMagicGuard(ModelLighting *model, Vec4 *position, float radius)
{
    MagicGuard *current;
    int i;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 90;
        event.option = effectModelId(model);
        packEffectPosition(event.value, position);
        event.value[3] = (short)radius;
        recordEffect(&event, 1);
    }
    current = (MagicGuard *)createTask(updateMagicGuard, 23000, sizeof(MagicGuard), "MGard");
    if (current) {
        current->alternate = drawMagicGuard;
        current->group = 17;
        current->model = model;
        copyVector(&current->center, position);
        current->radius = radius;
        current->visible = 0;
        current->life = 30;
        for (i = 0; i < 4; ++i) {
            current->rings.angle[0][i] = wrapAngle(i * 3.1415927f / 2);
            current->rings.angle[1][i] = wrapAngle(i * 3.1415927f / 2);
        }
    }
    return current;
}

void updateMagicGuard(void *data)
{
    MagicGuard *current = (MagicGuard *)data;
    if ((stageSignals & EndStage) || !current->life || (current->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    if (current->life)
        --current->life;
    if (!current->visible)
        ++current->visible;
    updateGuardRings(current, &current->rings);
    drawMagicGuard(data);
}

void drawMagicGuard(void *data)
{
    MagicGuard *current = (MagicGuard *)data;
    if (!current->visible)
        return;
    drawGuardRings(current, &current->rings);
}

void updateGuardRings(MagicGuard *effect, GuardRings *rings)
{
    int i, k;
    Matrix4 matrix;
    for (k = 0; k < 4; ++k) {
        rings->angle[0][k] = wrapAngle(rings->angle[0][k] + 0.02f);
        rings->angle[1][k] = wrapAngle(rings->angle[1][k] + 0.04f);
    }
    for (i = 0; i < 2; ++i) {
        for (k = 0; k < 4; ++k) {
            rings->corners[i][k].x = sine(rings->angle[i][k]) * effect->radius;
            rings->corners[i][k].y = cosine(rings->angle[i][k]) * effect->radius;
            rings->corners[i][k].z = rings->corners[i][k].w = 0;
            applyRotationY(&matrix, &identity, effect->model->rotation.y);
            applyMatrix(&rings->corners[i][k], &matrix, &rings->corners[i][k]);
            addVector(&rings->corners[i][k], &rings->corners[i][k], &effect->center);
        }
    }
    rings->alpha = (unsigned char)(effect->life * 4);
}

void drawGuardRings(MagicGuard *effect, GuardRings *rings)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderGuardRings(effect, rings);
    }
}

void renderGuardRings(MagicGuard *effect, GuardRings *rings)
{
    ApiMatrix world, camera;
    ApiVector4 test;
    effectView(effectViewIndex, &camera);
    apiIdentity(&world);
    for (int i = 0; i < 2; ++i) {
        test = ApiVector4(0, 0, 0, 1);
        int j;
        TexturedPoint face[4];
        for (j = 0; j < 4; ++j) {
            test.x += rings->corners[i][j].x;
            test.y += -rings->corners[i][j].y;
            test.z += rings->corners[i][j].z;
        }
        test /= 4;
        test.w = 1;
#define GUARD_CORNER(n, k) \
        face[n].x = rings->corners[i][k].x; \
        face[n].y = -rings->corners[i][k].y; \
        face[n].z = rings->corners[i][k].z
        GUARD_CORNER(0, 0);
        GUARD_CORNER(1, 1);
        GUARD_CORNER(2, 3);
        GUARD_CORNER(3, 2);
#undef GUARD_CORNER
        face[0].u = 0.75f;
        face[0].v = 0.5f;
        face[1].u = 1;
        face[1].v = 0.5f;
        face[2].u = 0.75f;
        face[2].v = 0.75f;
        face[3].u = 1;
        face[3].v = 0.75f;
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(rings->alpha) << 24) | 0x1c2630;
        QUEUE_EFFECT_QUAD(effectViewIndex, world, camera, test, face, drawTextureQuad<BlendOne>, 8, continue);
    }
}
