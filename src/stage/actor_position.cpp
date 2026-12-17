#include "enemy.h"
#include "math_api.h"

float actorBaseHeight(Actor *actor)
{
    float y;
    if (actor->type->character == 103) {
        if (actor->lighting.worldMax.y > actor->lighting.position.y && !(actor->stateFlags & StateLowStance))
            y = actor->lighting.worldMax.y;
        else
            y = actor->lighting.position.y;
        return y;
    }
    return actor->lighting.position.y;
}

void updateActorPosition(Actor *actor)
{
    Actor *subject = actor;
    Vec4 base, head;
    float xRange, extentZ;
    switch (actor->type->appearance) {
    case 41: case 55: case 56: case 57:
        // These models track joint ten and retain the original cylinder.
        if (actor->flags & AnchorsSet) {
            jointPosition(&actor->stagePosition, &actor->lighting, 10);
            base.y = actor->stagePosition.y;
            subtractPositionInPlace(&actor->stagePosition, &actor->anchorA);
            addPosition(&actor->stagePosition, &actor->anchorB);
            actor->stagePosition.y = base.y;
        } else {
            jointPosition(&actor->stagePosition, &actor->lighting, 10);
        }
        return;
    }
    if (actor->flags & AnchorsSet) {
        if ((actor->stateFlags & 4) && actor->animation != 60) {
            copyVector(&actor->stagePosition, &actor->lighting.position);
            actor->stagePosition.y = actor->lighting.worldMax.y;
        } else {
            jointPosition(&actor->stagePosition, &actor->lighting, 1);
            subtractPositionInPlace(&actor->stagePosition, &actor->anchorA);
            addPosition(&actor->stagePosition, &actor->anchorB);
            if (actor->stateFlags & StateOnCeiling)
                actor->stagePosition.y = actor->lighting.worldMin.y + 60.0f;
            else if (actor->stateFlags & 0x204)
                actor->stagePosition.y = actor->lighting.worldMax.y;
            else
                actor->stagePosition.y = actorBaseHeight(actor);
        }
        actor->stagePosition.w = 1.0f;
    } else {
        vectorToApi((ApiVector3 *)&actor->stagePosition, &actor->lighting.position);
        if (actor->stateFlags & 0x204)
            actor->stagePosition.y = actor->lighting.worldMax.y;
    }

    // Up is negative Y. The cylinder starts at the bottom of the
    // model and normally rises to the top of its world bounds.
    if (actor->stateFlags & 4) {
        jointPosition(&head, &actor->lighting, 10);
        actor->height = head.y - actor->stagePosition.y;
    } else if (actor->stateFlags & StateOnCeiling) {
        actor->height = -60.0f;
    } else if (actor->stateFlags & 0x80000000) {
        actor->height = -90.0f;
    } else if (actor->stateFlags & StateLowStance) {
        actor->height = -50.0f;
    } else if (actor->stateFlags & 0x2001020) {
        actor->height = actor->lighting.worldMin.y - actor->stagePosition.y;
        if (actor->height > -60.0f)
            actor->height = -60.0f;
    } else if (!(actor->stateFlags & 0x200)) {
        actor->height = actor->lighting.worldMin.y - actor->stagePosition.y;
        if (actor->lighting.modelId == 23 && actor->action == 18) {
            if (actor->animation == 174 || actor->animation == 176)
                actor->height = -90.0f;
            else if (actor->animation == 175 && actor->lighting.frame < 120)
                actor->height = -90.0f;
        }
    } else if (actor->category == 5100) {
        actor->height = -80.0f;
    } else {
        switch (actor->animation) {
        case 63: case 69:
            actor->height = actor->type->height;
            break;
        default:
            actor->height = actor->lighting.worldMin.y - actor->stagePosition.y;
            if (actor->height > -110.0f)
                actor->height = -110.0f;
        }
    }

    if (actor->stateFlags & 4) {
        if (actor->animation == 60)
            actor->radius = actor->type->radius;
        else
            actor->radius = actor->type->radius * 0.6f;
    } else if (actor->stateFlags & 32) {
        actor->radius = actor->type->radius;
    } else if (actor->stateFlags & 0x888680) {
        switch (actor->action) {
        case 20: case 28:
            actor->radius = actor->type->radius;
            break;
        default:
            xRange = absoluteValue(actor->lighting.worldMin.x - actor->lighting.worldMax.x);
            extentZ = absoluteValue(actor->lighting.worldMin.z - actor->lighting.worldMax.z);
            actor->radius = xRange > extentZ ? xRange : extentZ;
            actor->radius *= 0.5f;
            if (actor->radius < actor->type->radius)
                actor->radius = actor->type->radius;
            else if (actor->radius > actor->type->height * -0.5f)
                actor->radius = actor->type->height * -0.5f;
        }
    } else {
        actor->radius = actor->type->radius;
    }
}
