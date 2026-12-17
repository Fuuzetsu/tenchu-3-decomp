#include "trap_hands.h"
#include "actor_events.h"
#include "screen.h"
#include "terrain.h"

void joinGrip(void *data)
{
    TrapHand *slot = (TrapHand *)data;
    Actor *hero = playerActors[0];
    float angles[3];
    float heading;
    angles[0] = 1.0471976f;
    angles[1] = -1.0471976f;
    angles[2] = 0;
    switch (slot->phase) {
    case 0:
        copyVector(&slot->lighting.position, &hero->stagePosition);
        slot->lighting.position.y = terrainHeight(&slot->lighting.position);
        slot->lighting.position.y += 160;
        heading = wrapAngle(slot->trap->grip->lighting.rotation.y + angles[slot->trap->nextAngle++]);
        slot->lighting.position.x -= sine(heading) * 60;
        slot->lighting.position.z -= cosine(heading) * 60;
        copyVector(&slot->position, &slot->lighting.position);
        slot->lighting.rotation.y = headingXZ(slot->lighting.position.x - hero->stagePosition.x,
                                             slot->lighting.position.z - hero->stagePosition.z);
        slot->flags &= ~HandMotionEnded;
        initModelAnimation(&slot->lighting, 63, 2);
        playActorSound(0xd85, slot);
        ++slot->phase;
    case 1:
        if (slot->flags & HandMotionEnded) {
            slot->flags &= ~HandMotionEnded;
            initModelAnimation(&slot->lighting, 63, 3);
            playActorSound(67, slot);
            ++slot->phase;
        }
        break;
    case 2:
        if (slot->trap->flags & TrapCooling) {
            slot->update = releaseGrip;
            slot->phase = 0;
        }
    }
    animateHand(slot);
}

void reachForPlayer(void *data)
{
    TrapHand *arm = (TrapHand *)data;
    Actor *player = playerActors[0];
    float heading;
    switch (arm->phase) {
    case 0:
        copyVector(&arm->lighting.position, &player->stagePosition);
        arm->lighting.position.y = terrainHeight(&arm->lighting.position);
        arm->lighting.position.y += 160;
        heading = wrapAngle(randomUnit() * 2 * 3.1415927f);
        arm->lighting.position.x -= sine(heading) * 60;
        arm->lighting.position.z -= cosine(heading) * 60;
        copyVector(&arm->position, &arm->lighting.position);
        arm->lighting.rotation.y = headingXZ(arm->lighting.position.x - player->stagePosition.x,
                                            arm->lighting.position.z - player->stagePosition.z);
        arm->flags &= ~HandMotionEnded;
        initModelAnimation(&arm->lighting, 63, 2);
        if (!arm->index)
            playActorSound(0xc92, arm);
        playActorSound(0xd85, arm);
        ++arm->phase;
    case 1:
        if (arm->flags & HandMotionEnded) {
            arm->flags &= ~HandMotionEnded;
            initModelAnimation(&arm->lighting, 63, 5);
            arm->reachTime = 30;
            registerHand(arm);
            ++arm->phase;
        }
        break;
    case 2:
        if (arm->flags & HandCaught) {
            initModelAnimation(&arm->lighting, 63, 3);
            unregisterHand(arm);
            arm->trap->flags |= TrapHolding;
            arm->trap->grip = arm;
            arm->trap->nextAngle = 0;
            arm->flags &= ~HandCaught;
            playActorSound(67, arm);
            ++arm->phase;
            break;
        }
        if (0 >= arm->reachTime || (arm->trap->flags & TrapHolding)) {
            arm->update = withdrawHand;
            unregisterHand(arm);
            arm->phase = 0;
        }
        arm->reachTime -= gameFlags & Timing50Hz ? 1.2f : 1.0f;
        break;
    case 3:
        if (player->action != 89) {
            arm->trap->flags &= ~TrapHolding;
            arm->trap->flags |= TrapCooling;
            arm->trap->cooldown = 120;
            arm->update = releaseGrip;
            playActorSound(67, arm);
            arm->phase = 0;
        }
    }
    animateHand(arm);
}
