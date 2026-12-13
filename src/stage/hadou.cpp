#include "hadou.h"
#include "screen.h"
#include "send_effect.h"
#include "view.h"

Task *createHadou(Vec4 *position)
{
    Hadou *current = (Hadou *)createTask(updateHadou, 23000, sizeof(Hadou), "Hadou");
    int i;
    if (current) {
        current->alternate = drawHadou;
        current->group = 17;
        current->source = position;
        copyVector(&current->center, current->source);
        copyVector(&current->previous, &current->center);
        current->radius = 0;
        current->released = 0;
        current->life = 30;
        current->core.phase = 0;
        current->halo.phase = 0;
        for (i = 0; i < 4; ++i) {
            current->arcs.angle[i] = 0;
            current->arcs.unusedAngle[i] = 0;
            current->arcs.delay[i] = 0;
            current->arcs.phase[i] = 0;
        }
        if (onlineSessionActive()) {
            if (isSessionHost()) {
                current->id = allocateEffectId();
                if (current->id != 255) {
                    LongEffect event;
                    memset(&event, 0, sizeof(event));
                    event.type = 60;
                    event.option = current->id;
                    packEffectPosition(event.value, position);
                    recordEffect(&event, 0);
                }
            } else {
                current->id = recordedEffectId;
            }
        }
    } else {
        // The retail allocation failure path attempts this store through null.
        current->id = 255;
    }
    return current;
}

void releaseHadou(Hadou *effect)
{
    effect->released = 1;
    if (onlineSessionActive() && isSessionHost() && effect->id != 255) {
        LongEffect event;
        freeEffectId(effect->id);
        memset(&event, 0, sizeof(event));
        event.type = 62;
        event.option = effect->id;
        recordEffect(&event, 0);
    }
}

void updateHadou(void *data)
{
    Hadou *current = (Hadou *)data;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    if (onlineSessionActive()) {
        if (isSessionHost() && !current->released) {
            if (current->id != 255) {
                LongEffect event;
                memset(&event, 0, sizeof(event));
                event.type = 61;
                event.option = current->id;
                packEffectPosition(event.value, current->source);
                recordEffect(&event, 0);
            }
        } else if (!recordedTimers[current->id]) {
            current->released = 1;
        }
    }
    if (current->life && current->released)
        --current->life;
    copyVector(&current->previous, &current->center);
    if (current->life == 30)
        copyVector(&current->center, current->source);
    if (current->life == 30 && current->radius < 27)
        current->radius += 0.9f;
    else if (current->life < 30)
        current->radius += 0.9f;
    updateHadouHalo(current, &current->halo);
    updateHadouCore(current, &current->core);
    updateHadouArcs(current, &current->arcs);
}

void drawHadou(void *data)
{
    Hadou *current = (Hadou *)data;
    drawHadouShell(current, &current->halo, 1);
    drawHadouShell(current, &current->core, 0);
    drawHadouArcs(current, &current->arcs);
}

void updateHadouCore(Hadou *effect, HadouShell *shell)
#include "hadou_shell.inl"

#define OUTER_HALO
void updateHadouHalo(Hadou *effect, HadouShell *shell)
#include "hadou_shell.inl"

void drawHadouShell(Hadou *effect, HadouShell *shell, int outer)
{
    int count = 1, i;
    Vec4 axis;
    if (!shell->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        if (!i)
            subtractVector(&axis, &primaryCamera->eye, &effect->center);
        else
            subtractVector(&axis, &secondaryCamera->eye, &effect->center);
        normalizedVector(&axis, &axis);
        scaleXYZ(&axis, &axis, shell->radius * 0.25f);
        addVector(&shell->center[0], &effect->center, &axis);
        addVector(&shell->center[1], &shell->center[0], &axis);
        addVector(&shell->center[2], &shell->center[1], &axis);
        renderHadouShell(effect, shell, i, outer);
    }
}
