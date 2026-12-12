#include "camera_control.h"
#include "linkage.h"
#include "projection.h"
#include "stage.h"

int startDefeatShot(Actor *actor, Actor *target, int mode, int shot)
{
    switch (defeatState(actor)) {
    case 2:
    case 3:
        if (target) {
            actor->shotTarget = target;
            actor->shotSubject = actor;
            actor->cameraMode = mode;
            actor->shotId = shot;
            startCameraShot(actor->playerIndex, actor->shotId, 0,
                            &actor->shotTarget->position, &actor->shotSubject->position,
                            &actor->shotTarget->rotation.y, &actor->shotSubject->rotation.y,
                            &target->lighting.position);
            return 1;
        }
    }
    return 0;
}

void moveActor(Actor *actor, const Vec4 *position)
{
    Vec4 delta;
    subtractPosition(&delta, position, &actor->stagePosition);
    delta.w = 0.0f;
    addVectorInPlace(&actor->stagePosition, &delta);
    addVectorInPlace(&actor->previousPosition, &delta);
    addVectorInPlace(&actor->lighting.position, &delta);
    addVectorInPlace(&actor->position, &delta);
    addVectorInPlace(&actor->anchorB, &delta);
    addVectorInPlace(&actor->anchorA, &delta);
}

void rotateActorAround(Actor *actor, const Vec4 *pivot, float angle)
{
    Vec4 point, vector;
    Matrix4 rot;
    subtractVector(&vector, &actor->lighting.position, pivot);
    applyRotationY(&rot, &identity, angle);
    setProjection(&rot);
    applyProjection(&point, &vector);
    addVectorInPlace(&point, pivot);
    point.y = actor->stagePosition.y;
    moveActor(actor, &point);
    actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + angle);
}

// The last component stores yaw until the pair is copied into the actors.
#define START_PAIR {{1750, -1030, -1080, -1.56f}, {1750, -1000, -1650, -1.56f}}
DATA_SECTION Vec4 pairedStarts[5][2] = {
    START_PAIR, START_PAIR, START_PAIR, START_PAIR, START_PAIR
};

void positionPlayerPair(int index)
{
    int player;
    for (player = 0; player < 2; ++player) {
        playerActors[player]->cameraMode = 48;
        copyVector(&playerActors[player]->stagePosition, &pairedStarts[index][player]);
        playerActors[player]->lighting.rotation.y = playerActors[player]->stagePosition.w;
        playerActors[player]->stagePosition.w = 1.0f;
        copyVector(&playerActors[player]->previousPosition, &playerActors[player]->stagePosition);
        copyVector(&playerActors[player]->lighting.position, &playerActors[player]->stagePosition);
        copyVector(&playerActors[player]->position, &playerActors[player]->stagePosition);
        resetCameraController(cameraControllers[player], &playerActors[player]->stagePosition,
                              playerActors[player]->lighting.rotation.y, 0);
    }
}
