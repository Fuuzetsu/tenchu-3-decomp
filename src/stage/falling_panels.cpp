#include "camera_control.h"
#include "game_state.h"
#include "ground_effects.h"
#include "model_draw.h"
#include "model_motion.h"
#include "replay_effects.h"
#include "stage.h"
#include "stage_scenery.h"

FallingPanel *createSlidingScreen(const Vec4 *position, int offset)
{
    FallingPanel *current = (FallingPanel *)createTask(updateSlidingScreen, 7000, sizeof(FallingPanel), "husma");
    if (current) {
        current->alternate = drawFallingPanel;
        current->group = 17;
        initLegacyItem(&current->model, (const int *)(stageObjectData + offset), 0, 313, 1);
        copyVector(&current->model.position, position);
        current->timer = (short)(randomBelow(20) + 100);
        current->phase = 0;
    }
    return current;
}

void updateSlidingScreen(void *data)
{
    FallingPanel *current = (FallingPanel *)data;
    Vec4 axis, origin;
    if ((stageSignals & EndStage) || !current->timer) {
        releaseLegacyModel(&current->model);
        destroyTask((Task *)data);
        return;
    }
    if (stageEventIndex == 3 && missionFlags == 2) {
        switch (current->phase) {
        case 0:
            if (current->timer > 100)
                break;
            shakeCamera(-1, 1, 0, &current->model.position);
            current->floorY = current->model.position.y;
            current->startYaw = randomUnit() + -0.5f;
            current->model.rotation.y = current->startYaw;
            current->velocity.x = 0;
            current->velocity.y = -5;
            current->velocity.z = -20;
            current->velocity.w = 0;
            current->spin.x = -0.02f;
            current->spin.y = -FLOAT_COMPONENT(current->startYaw) * 0.1f;
            current->spin.z = 0;
            current->spin.w = 0;
            ++current->phase;
            break;
        case 1:
            current->velocity.z += (randomUnit() + -0.1f) * 0.05f;
            scaleXYZ(&current->velocity, &current->velocity, 0.8f);
            current->velocity.y += 0.2f;
            addVector(&current->model.position, &current->model.position, &current->velocity);
            if (current->model.position.y > current->floorY)
                current->model.position.y = current->floorY;
            current->spin.x += 0.004f;
            current->spin.y *= 0.9f;
            addVector(&current->model.rotation, &current->model.rotation, &current->spin);
            if (current->model.rotation.x > 1.5707964f)
                current->model.rotation.x = 1.5707964f;
            if (current->model.rotation.y < 0 && current->startYaw < 0)
                current->model.rotation.y = 0;
            if (current->model.rotation.y > 0 && current->startYaw > 0)
                current->model.rotation.y = 0;
        }
        drawFallingPanel(data);
        if (current->timer)
            --current->timer;
        if (current->timer == 80) {
            copyVector(&origin, &current->model.position);
            origin.y += 40;
            origin.z -= 100;
            axis.x = 0;
            axis.y = 1;
            axis.z = 0;
            axis.w = 0;
            createWireEffect(&origin, &axis, &current->model);
        }
    }
}

void drawFallingPanel(void *data)
{
    FallingPanel *current = (FallingPanel *)data;
    if (stageEventIndex == 3 && missionFlags == 2) {
        if (current->timer < 40 && current->timer % 4 < 2)
            return;
        advanceModelAnimation(&current->model);
        updateModelBounds(&current->model);
        drawModel(&current->model, 2);
    }
}

FallingPanel *createTransom(const Vec4 *position)
{
    FallingPanel *current = (FallingPanel *)createTask(updateTransom, 7000, sizeof(FallingPanel), "ranma");
    if (current) {
        current->alternate = drawFallingPanel;
        current->group = 17;
        initLegacyItem(&current->model, (const int *)(stageObjectData + 0x4ce80), 0, 322, 1);
        copyVector(&current->model.position, position);
        current->timer = 100;
        current->phase = 0;
    }
    return current;
}

void updateTransom(void *data)
{
    FallingPanel *current = (FallingPanel *)data;
    Vec4 left, right;
    if ((stageSignals & EndStage) || !current->timer) {
        releaseLegacyModel(&current->model);
        destroyTask((Task *)data);
        return;
    }
    if (stageEventIndex == 3 && missionFlags == 2) {
        switch (current->phase) {
        case 0:
            current->floorY = current->model.position.y + 200;
            current->velocity.x = 0;
            current->velocity.y = 0;
            current->velocity.z = 0;
            current->velocity.w = 0;
            current->spin.x = 0;
            current->spin.y = 0;
            current->spin.z = (randomUnit() + -0.5f) * 3.3f;
            current->spin.w = 0;
            ++current->phase;
            break;
        case 1:
            current->velocity.y += 0.1f;
            addVector(&current->model.position, &current->model.position, &current->velocity);
            if (current->model.position.y > current->floorY) {
                current->model.position.y = current->floorY;
                current->velocity.y *= -0.1f;
            }
            current->spin.z *= 0.9f;
            addVector(&current->model.rotation, &current->model.rotation, &current->spin);
        }
        drawFallingPanel(data);
        if (current->timer)
            --current->timer;
        if (!(current->timer % 10) && current->timer >= 40) {
            copyVector(&left, &current->model.position);
            copyVector(&right, &current->model.position);
            left.x -= 450;
            right.x += 450;
            createGroundDust(&left);
            createGroundDust(&right);
        }
        if (current->timer == 40)
            shakeCamera(-1, 1, 0, &current->model.position);
    }
}
