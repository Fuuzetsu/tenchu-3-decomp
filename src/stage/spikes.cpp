#include "stage_traps.h"
#include "camera_control.h"
#include "item_manager.h"
#include "model_draw.h"
#include "replay_effects.h"

void fireSpike(TrapBody *trap)
{
    Vec4 point, startColor, edgeB, left, endColor;
    switch (trap->phase) {
    case 0:
        initBody(trap, &trap->position, &trap->model->rotation, 15, -20, 10032);
        trap->bodyType = 0;
        trap->shape = 2;
        trap->flags9a = 0;
        trap->flags9b = 0;
        trap->impactTime = 160;
        trap->damageFlags = 1;
        trap->damage = 15;
        trap->model->lightScale.w = 128;
        trap->flags &= ~(TrapVisible | TrapShadow | TrapDetonated | TrapReset | TrapLaunch);
        trap->range -= 140;
        ++trap->phase;
    case 1:
        copyVector(&trap->model->position, trap->origin);
        copyVector(&trap->model->rotation, &trap->rotation);
        copyVector(&trap->model->rotation, &trap->rotation);
        trap->model->position.x += sine(trap->model->rotation.y) * 90;
        trap->model->position.z += cosine(trap->model->rotation.y) * 90;
        left.x = -2;
        left.y = 0;
        left.z = 0;
        left.w = 1;
        edgeB.x = 2;
        edgeB.y = 0;
        edgeB.z = 0;
        edgeB.w = 1;
        startColor.x = 32;
        startColor.y = 32;
        startColor.z = 32;
        startColor.w = 128;
        endColor.x = 32;
        endColor.y = 32;
        endColor.z = 32;
        endColor.w = 0;
        initMotionTrail(trap->trail, &left, &edgeB, &startColor, &endColor);
        trap->flags |= TrapVisible;
        ++trap->phase;
    case 2:
        if (!(trap->flags & TrapLaunch))
            return;
        trap->timer = 3;
        ++trap->phase;
    case 3:
        trap->model->position.x -= sine(trap->model->rotation.y) * 30;
        trap->model->position.z -= cosine(trap->model->rotation.y) * 30;
        if (--trap->timer > 0)
            break;
        trap->flags &= ~TrapReset;
        trap->travel = 0;
        trap->timer = 30;
        trap->flags |= TrapShadow;
        ++trap->phase;
    case 4:
        if (--trap->timer > 0)
            break;
        trap->flags |= TrapTrail;
        registerTrap(trap);
        ++trap->phase;
    case 5:
        trap->travel += 60;
        if (trap->travel > trap->range) {
            trap->travel = trap->range;
            ++trap->phase;
            trap->flags &= ~TrapLaunch;
        }
        scaleXYZ(&point, trap->direction, trap->travel);
        addVector(&trap->model->position, trap->origin, &point);
        trap->model->position.w = 1;
        copyVector(&trap->position, &trap->model->position);
        offsetTrapTip(trap);
        break;
    case 6:
        playItemSound(trap, 18, 3, 10);
        copyVector(&point, trap->end);
        point.x += sine(trap->model->rotation.y) * 25;
        point.z += cosine(trap->model->rotation.y) * 25;
        createItemLight(&point);
        unregisterTrap(trap);
        startSpikeWobble(trap);
        if (trap->index == 0 || trap->index == 2)
            shakeCamera(-1, 0, 0, trap->end);
        trap->flags &= ~TrapTrail;
        ++trap->phase;
    case 7:
        wobbleSpike(trap);
        trap->model->lightScale.w -= 1;
        if (10 > trap->model->lightScale.w) {
            trap->flags &= ~(TrapShadow | TrapVisible);
            ++trap->phase;
        }
        break;
    case 8:
        trap->model->lightScale.w = 128;
        trap->flags |= TrapReset;
        copyVector(&trap->model->position, trap->origin);
        copyVector(&trap->position, trap->origin);
        trap->phase = 1;
        return;
    }
    trap->model->position.w = 1;
    advanceModelAnimation(trap->model);
    updateModelBounds(trap->model);
    if (drawModel(trap->model, 0x1002) != -1 && (trap->flags & TrapTrail))
        drawMotionTrail(trap->trail, &trap->model->transform);
}

void extendSpike(TrapBody *trap)
{
    Vec4 offset;
    switch (trap->phase) {
    case 0:
        initBody(trap, &trap->position, &trap->model->rotation, 20, -20, 10032);
        trap->bodyType = 0;
        trap->shape = 2;
        trap->flags9a = 0;
        trap->flags9b = 0;
        trap->impactTime = 160;
        trap->damageFlags = 1;
        trap->damage = 15;
        trap->model->lightScale.w = 128;
        unregisterTrap(trap);
        trap->flags &= ~(TrapVisible | TrapShadow | TrapDetonated | TrapReset | TrapLaunch);
        copyVector(&trap->model->rotation, &trap->rotation);
        copyVector(&trap->model->position, trap->origin);
        trap->flags |= TrapShadow | TrapVisible;
        ++trap->phase;
    case 1:
        if (!(trap->flags & TrapLaunch))
            break;
        registerTrap(trap);
        trap->flags &= ~TrapReset;
        trap->travel = 0;
        ++trap->phase;
    case 2:
        if (--trap->timer > 0)
            break;
        ++trap->phase;
    case 3:
        trap->travel += 60;
        if (trap->travel >= trap->range) {
            trap->travel = trap->range;
            ++trap->phase;
            trap->flags &= ~TrapLaunch;
        }
        scaleXYZ(&offset, trap->direction, trap->travel);
        addVector(&trap->model->position, trap->origin, &offset);
        trap->model->position.w = 1;
        copyVector(&trap->position, &trap->model->position);
        offsetTrapTip(trap);
        break;
    case 4:
        unregisterTrap(trap);
        if (trap->end) {
            playItemSound(trap, 18, 3, 10);
            createItemLight(trap->end);
        }
        unregisterTrap(trap);
        if (!trap->index)
            shakeCamera(-1, 0, 0, trap->end);
        ++trap->phase;
        break;
    case 5:
        trap->travel -= 2;
        if (0 >= trap->travel) {
            trap->travel = 0;
            ++trap->phase;
        }
        scaleXYZ(&offset, trap->direction, trap->travel);
        addVector(&trap->model->position, trap->origin, &offset);
        trap->model->position.w = 1;
        copyVector(&trap->position, &trap->model->position);
        offsetTrapTip(trap);
        break;
    case 6:
        trap->flags |= TrapReset;
        trap->phase = 1;
    }
    advanceModelAnimation(trap->model);
    updateModelBounds(trap->model);
    drawModel(trap->model, 0x1002);
}
