#include "blood_effects.h"
#include "effect_surface.h"
#include "screen.h"
#include "send_effect.h"
#include "settings.h"
#include "stage_props.h"

int bloodEffectMode()
{
    int mode = 1;
    switch (regionalEffectMode) {
    case 3: mode = 2; break;
    case 4: return 0;
    }
    return mode;
}

void startDeathEffect(Vec4 *position)
{
    createDeathEffect(position);
}

Task *createDeathEffect(Vec4 *position)
{
    DeathEffect *effect;
    if (bloodEffectMode() != 1)
        return 0;
    RECORD_POINT_EFFECT(1, position);
    if (gameFlags & SplitScreen)
        return 0;
    effect = (DeathEffect *)createTask(updateDeathEffect, 8999, sizeof(DeathEffect), "Death");
    if (effect) {
        effect->alternate = drawDeathEffect;
        effect->group = 17;
        copyVector(&effect->position, position);
        effect->phase = 0;
        effect->life = 2600;
    }
    return effect;
}

// Lay out a diamond in XZ before tilting it to the ground.
#define PLACE_STAIN(effect, i)                                            \
    copyVector(&effect->corners[i][0], &effect->center[i]);                \
    copyVector(&effect->corners[i][1], &effect->center[i]);                \
    copyVector(&effect->corners[i][2], &effect->center[i]);                \
    copyVector(&effect->corners[i][3], &effect->center[i]);                \
    effect->corners[i][0].x += effect->radius[i];                          \
    effect->corners[i][1].z += effect->radius[i];                          \
    effect->corners[i][2].z -= effect->radius[i];                          \
    effect->corners[i][3].x -= effect->radius[i];                          \
    for (j = 0; j < 4; ++j)                                              \
        alignEffectCorner(&effect->corners[i][j], &effect->center[i],      \
                          &effect->corners[i][j], &effect->normal[i])

void updateDeathEffect(void *task)
{
    DeathEffect *taskEffect = (DeathEffect *)task;
    int i, j;
    if ((stageSignals & EndStage) || !taskEffect->life) {
        destroyTask((Task *)task);
        return;
    }

    switch (taskEffect->phase) {
    case 0:
        for (i = 0; i < 5; ++i) {
            copyVector(&taskEffect->center[i], &taskEffect->position);
            taskEffect->center[i].x += (-0.5f + randomUnit()) * 60;
            taskEffect->center[i].z += (-0.5f + randomUnit()) * 60;
            if (stageLayout != 2 || !(missionFlags & 1) || currentStage != 0) {
                traceEffectGround(&taskEffect->center[i].y, taskEffect->center[i].x,
                                  taskEffect->center[i].y, taskEffect->center[i].z, &taskEffect->normal[i]);
                if (taskEffect->center[i].y > 0 && taskEffect->center[i].y < 10)
                    taskEffect->center[i].y = 0;
                taskEffect->center[i].y -= 3;
                if (currentStage == 0 || currentStage == 5 || currentStage == 28)
                    taskEffect->center[i].y -= 2;
            } else {
                // Keep the supplied height. This empty test preserves VC7.1 register choice.
                if (taskEffect->center[i].y) {}
                taskEffect->normal[i].x = 0;
                taskEffect->normal[i].y = 1;
                taskEffect->normal[i].z = 0;
                taskEffect->normal[i].w = 0;
            }
            taskEffect->radius[i] = randomUnit() * 16 + 10;
            taskEffect->growth[i] = randomUnit() * 3 + 1;
            PLACE_STAIN(taskEffect, i);
            taskEffect->tile[i] = randomBelow(4);
        }
        taskEffect->alpha = 100;
        taskEffect->expanding = 30;
        ++taskEffect->phase;
        break;
    case 1:
        if (taskEffect->expanding) {
            --taskEffect->expanding;
            for (i = 0; i < 5; ++i) {
                taskEffect->radius[i] += taskEffect->growth[i];
                taskEffect->growth[i] *= 0.94f;
                PLACE_STAIN(taskEffect, i);
            }
        }
        if (taskEffect->life < 100)
            taskEffect->alpha = (unsigned char)taskEffect->life;
        break;
    }
    if (taskEffect->life)
        --taskEffect->life;
    drawDeathEffect(task);
}
