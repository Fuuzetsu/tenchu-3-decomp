#include "audio.h"
#include "camera_control.h"
#include "continue.h"
#include "fade.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "save.h"
#include "stage.h"
#include "stage_scenery.h"

struct CeilingTrap : Task {
    unsigned short phase, step, unknown24;
    unsigned char cameraFinished, unknown27;
    unsigned short timer, unknown2A;
    float speed;
    ModelLighting model;
};

DATA_SECTION Vec4 ceilingStart = {850, -5450, -3202.5f, 1};

void animateCeilingTrap(void *task)
{
    CeilingTrap *trap = (CeilingTrap *)task;
    if (!stageActive)
        return;
    if (!areaIsActive(&trap->model.position, 0))
        return;
    advanceModelAnimation(&trap->model);
    updateModelBounds(&trap->model);
}

void releaseCeilingTrap(void *task)
{
    CeilingTrap *trap = (CeilingTrap *)task;
    switch (trap->phase) {
    case 0:
        releaseLegacyModel(&trap->model);
        ++trap->phase;
        break;
    case 1:
        destroyTask(trap);
    }
}

enum CeilingPhase {
    StartWarning, Rumble, WaitBetweenDrops, DropOneStep, CheckFinalDrop,
    FinalDrop, WaitForExit, FinishTrap, WaitForFade
};

void updateCeilingTrap(void *task)
{
    CeilingTrap *trap = (CeilingTrap *)task;
    if (stageSignals & EndStage) {
        trap->phase = 0;
        trap->update = releaseCeilingTrap;
        trap->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (!inCeilingTrapArea() && trap->phase < CheckFinalDrop) {
        trap->phase = WaitForExit;
        trap->step = 0;
    }
    if (gameSave.data.difficulty <= 0 && playerActors[0]->health == 0 && trap->phase < CheckFinalDrop) {
        if (!(stageSignals & EndStage) && !(stageSignals & 16))
            goto draw;
        if (stageSignals & 16)
            trap->phase = WaitForFade;
    }
    switch (trap->phase) {
    case StartWarning:
        trap->timer = 0;
        ++trap->phase;
        playEffect(0xca2, 0);
    case Rumble:
        if (!(trap->timer % 8))
            shakeCamera(-1, 0, 0, &trap->model.position);
        if (trap->timer++ > 120) {
            trap->step = 0;
            // The first descent skips the normal wait between drops.
            trap->timer = 90;
            ++trap->phase;
        }
        break;
    case WaitBetweenDrops:
        ++trap->timer;
        if (trap->timer > 90) {
            trap->timer = 0;
            trap->speed = 0;
            shakeCamera(-1, 1, 0, &trap->model.position);
            ++trap->phase;
            playEffect(0xc9e, 0);
            if (trap->step == 12) {
                stageEffectFlags |= 0x40000000;
                trap->phase = CheckFinalDrop;
                trap->step = 0;
            }
        }
        break;
    case DropOneStep:
        trap->speed += 0.15f;
        trap->model.position.y += trap->speed;
        if (trap->model.position.y > (trap->step + 1) * 116 - 5450) {
            shakeCamera(-1, 2, 0, &trap->model.position);
            ++trap->step;
            trap->phase = WaitBetweenDrops;
            playEffect(0xca2, 0);
        }
        break;
    case CheckFinalDrop:
        if (stageEffectFlags & 0x20000000) {
            trap->cameraFinished = 0;
            startCameraEvent(0, 11, &trap->cameraFinished, &stage7CameraEye, 0);
            ++trap->phase;
            playEffect(0x3f4, 0);
        } else {
            trap->phase = WaitForExit;
            trap->step = 0;
            break;
        }
    case FinalDrop:
        if (!trap->step) {
            trap->speed += 0.15f;
            trap->model.position.y += trap->speed;
            if (trap->model.position.y > -3750.0f) {
                trap->model.position.y = -3750;
                shakeCamera(-1, 2, 0, &trap->model.position);
                trap->step = 1;
                playEffect(0xca3, 0);
            }
        }
        if (gameSave.data.difficulty <= 0) {
            if (!(stageSignals & EndStage) && !(stageSignals & 16))
                break;
            if (stageSignals & 16) {
                trap->phase = WaitForFade;
                break;
            }
        }
        if (trap->cameraFinished) {
            endCameraEvent(0);
            trap->phase = FinishTrap;
        }
        break;
    case WaitForExit:
        if (trap->step++ > 60)
            ++trap->phase;
        break;
    case WaitForFade:
        if (fadeComplete())
            trap->phase = FinishTrap;
        break;
    default:
        trap->phase = 0;
        trap->update = releaseCeilingTrap;
        trap->alternate = 0;
        return;
    }
draw:
    if (!areaIsActive(&trap->model.position, 0))
        return;
    advanceModelAnimation(&trap->model);
    updateModelBounds(&trap->model);
    drawModel(&trap->model, 2);
}

void createCeilingTrap()
{
    CeilingTrap *trap = (CeilingTrap *)createTask(updateCeilingTrap, 7000, sizeof(CeilingTrap), "CEIL");
    if (trap) {
        trap->phase = 0;
        trap->unknown24 = 0;
        initLegacyItem(&trap->model, (int *)(stageObjectData + 0xe470), 0, 419, 1);
        copyVector(&trap->model.position, &ceilingStart);
        trap->alternate = animateCeilingTrap;
        trap->group = 17;
    }
}
