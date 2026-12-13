#include "cut_lights.h"
#include "effect_surface.h"
#include "iza_light.h"
#include "mission_event.h"

#define LAST_SAMPLE current->item->trail[(current->item->trailIndex - 1) & 7]

// Trim the newest segment by ten percent at the start and twenty at the end.
#define SAMPLE_TRAIL() \
    copyVector(&current->start, &LAST_SAMPLE[0]); \
    copyVector(&current->end, &LAST_SAMPLE[1]); \
    subtractVector(&offset, &current->end, &current->start); \
    scaleXYZ(&offset, &offset, 0.1f); \
    addVector(&current->start, &current->start, &offset); \
    scaleXYZ(&offset, &offset, 2); \
    subtractVector(&current->end, &current->end, &offset)

Task *createIzaLight(ActorAttachment *item, short option)
{
    IzaLight *current = (IzaLight *)createTask(updateIzaLight, 23000, sizeof(IzaLight), "IzaEf");
    int i;
    Vec4 offset;
    if (current) {
        current->alternate = drawIzaLight;
        current->group = 17;
        current->item = (EquipmentAttachment *)item;
        current->option = option;
        current->cut = eventCut;
        SAMPLE_TRAIL();
        current->trail.phase = 0;
        current->speed = 0.05f;
        for (i = 0; i < 3; ++i) {
            current->arcs.phase[i] = 0;
            current->arcs.delay[i] = 0;
        }
    }
    return current;
}

void updateIzaLight(void *data)
{
    IzaLight *current = (IzaLight *)data;
    Vec4 offset;
    if ((stageSignals & EndStage) || current->cut != eventCut || !(missionFlags & SceneRunning)) {
        destroyTask((Task *)data);
        return;
    }
    SAMPLE_TRAIL();
    subtractVector(&current->span, &current->end, &current->start);
    subtractVector(&offset, &current->end, &current->start);
    scaleXYZ(&offset, &offset, randomUnit());
    addVector(&current->center, &current->start, &offset);
    stepIzaTrail(current, &current->trail);
    stepIzaArcs(current, &current->arcs);
    drawIzaLight(data);
    copyVector(&current->previous, &current->center);
}

void drawIzaLight(void *data)
{
    IzaLight *current = (IzaLight *)data;
    drawIzaTrail(current, &current->trail);
    drawIzaArcs(current, &current->arcs);
}

void stepIzaTrail(IzaLight *effect, IzaTrail *trail)
{
    int i;
    switch (trail->phase) {
    case 0:
        for (i = 0; i < 20; ++i)
            trail->fraction[i] = i / 20.0f;
        trail->alpha = 0;
        trail->time = 60;
        ++trail->phase;
        // fall through
    case 1:
        for (i = 0; i < 20; ++i) {
            trail->fraction[i] += effect->speed;
            if (trail->fraction[i] >= 1)
                trail->fraction[i] -= 1;
        }
        if (trail->alpha < 16 && !(trail->time % 4))
            ++trail->alpha;
        if (trail->time)
            --trail->time;
    }
}

void stepIzaArcs(IzaLight *effect, IzaArcs *bolt)
{
    float advance, heading;
    int index, j;
    Vec4 offset, normal;
    for (index = 0; index < 3; ++index) {
        switch (bolt->phase[index]) {
        case 0:
            if (bolt->delay[index]) {
                --bolt->delay[index];
            } else {
                normal.x = (randomUnit() + -0.5f) * 6.2831855f;
                normal.y = (randomUnit() + -0.5f) * 6.2831855f;
                normal.z = (randomUnit() + -0.5f) * 6.2831855f;
                normal.w = 0;
                heading = (randomUnit() + -0.5f) * 6.2831855f;
                advance = randomUnit() * 0.2f + 0.2f;
                for (j = 0; j < 8; ++j) {
                    copyVector(&bolt->point[index][j], &effect->center);
                    bolt->point[index][j].x += sine(heading) * 10;
                    bolt->point[index][j].z += cosine(heading) * 10;
                    alignEffectCorner(&bolt->point[index][j], &effect->center,
                                      &bolt->point[index][j], &normal);
                    heading = wrapAngle(heading + advance);
                }
                bolt->life[index] = (short)(randomBelow(5) + 2);
                ++bolt->phase[index];
            }
            break;
        case 1:
            for (j = 0; j < 8; ++j) {
                offset.x = (randomUnit() + -0.5f) * 5;
                offset.y = (randomUnit() + -0.5f) * 5;
                offset.z = (randomUnit() + -0.5f) * 5;
                offset.w = 0;
                addVector(&bolt->point[index][j], &bolt->point[index][j], &offset);
                subtractVector(&offset, &effect->center, &effect->previous);
                addVector(&bolt->point[index][j], &bolt->point[index][j], &offset);
            }
            if (bolt->life[index])
                --bolt->life[index];
            else {
                bolt->phase[index] = 0;
                bolt->delay[index] = (short)randomBelow(60);
            }
        }
    }
}
