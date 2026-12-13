#include "special_damage.h"
#include "effect_surface.h"
#include "send_effect.h"
#include "screen.h"

Task *createSpecialDamage(ModelLighting *model, short scale, short duration)
{
    SpecialDamage *current;
    int i;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 11;
        event.option = effectModelId(model);
        event.value[3] = scale;
        event.value[4] = duration;
        recordEffect(&event, 1);
    }
    current = (SpecialDamage *)createTask(updateSpecialDamage, 23000, sizeof(SpecialDamage), "SPdmg");
    if (current) {
        current->alternate = drawSpecialDamage;
        current->group = 17;
        current->model = model;
        current->scale = scale;
        for (i = 0; i < 3; ++i) {
            current->joint[i] = 20;
            current->phase[i] = 0;
            current->delay[i] = 0;
        }
        current->time = duration;
        current->color = 0xb2806e;
        current->alpha = 4;
    }
    return current;
}

void updateSpecialDamage(void *data)
{
    SpecialDamage *lightning = (SpecialDamage *)data;
    int index, j;
    float heading, advance;
    float r = lightning->scale * 2 + 20.0f;
    Vec4 normal, offset;
    if ((stageSignals & EndStage) || !lightning->time || (lightning->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    for (index = 0; index < 3; ++index) {
        jointPosition(&lightning->center[index], lightning->model, lightning->joint[index]);
        switch (lightning->phase[index]) {
        case 0:
            if (lightning->delay[index]) {
                --lightning->delay[index];
            } else {
                // The new joint takes effect on the next update.
                lightning->joint[index] = (short)(randomBelow(22) + 8);
                normal.x = (randomUnit() + -0.5f) * 6.2831855f;
                normal.y = (randomUnit() + -0.5f) * 6.2831855f;
                normal.z = (randomUnit() + -0.5f) * 6.2831855f;
                normal.w = 0;
                heading = (randomUnit() + -0.5f) * 6.2831855f;
                advance = randomUnit() * 0.2f + 0.2f;
                for (j = 0; j < 10; ++j) {
                    copyVector(&lightning->point[index][j], &lightning->center[index]);
                    lightning->point[index][j].x += sine(heading) * r;
                    lightning->point[index][j].z += cosine(heading) * r;
                    alignEffectCorner(&lightning->point[index][j], &lightning->center[index],
                                      &lightning->point[index][j], &normal);
                    heading = wrapAngle(heading + advance);
                }
                lightning->width[index][0] = 0.1f;
                for (j = 1; j < 10; ++j)
                    lightning->width[index][j] = randomUnit() * 2 + 0.2f + lightning->scale * 0.5f;
                lightning->life[index] = (short)(randomBelow(5) + 2);
                ++lightning->phase[index];
            }
            break;
        case 1:
            for (j = 0; j < 10; ++j) {
                offset.x = (randomUnit() + -0.5f) * 8;
                offset.y = (randomUnit() + -0.5f) * 8;
                offset.z = (randomUnit() + -0.5f) * 8;
                offset.w = 0;
                addVector(&lightning->point[index][j], &lightning->point[index][j], &offset);
                subtractVector(&offset, &lightning->center[index], &lightning->previous[index]);
                addVector(&lightning->point[index][j], &lightning->point[index][j], &offset);
            }
            if (lightning->life[index])
                --lightning->life[index];
            else {
                lightning->phase[index] = 0;
                lightning->delay[index] = (short)randomBelow(60);
            }
        }
        copyVector(&lightning->previous[index], &lightning->center[index]);
    }
    if (lightning->time)
        --lightning->time;
    drawSpecialDamage(data);
}

void drawSpecialDamage(void *data)
{
    SpecialDamage *effect = (SpecialDamage *)data;
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        drawDamageArcs(effect, screen);
        drawDamageLights(effect, screen);
    }
}
