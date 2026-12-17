#include "actor_events.h"
#include "enemy_behavior.h"
#include "screen.h"

unsigned retreatFromTarget(Actor *actor)
{
    unsigned buttons = 0;
    float height;
    turnAwayFromTarget(actor);
    buttons = Up;
    if (actor->flags & MovementBlocked) {
        if (glancingContact(actor))
            return buttons;
        if (actor->combatFlags & InhibitAutoJump)
            return buttons;
        if (actor->blockedFrames++ > 5) {
            actor->blockedFrames = 0;
            height = actor->position.y - floorHeightAhead(actor, 120.0f);
            if (height >= 50.0f && height <= 340.0f)
                buttons |= ButtonA;
            buttons |= randomInt() & 1 ? Right : Left;
        }
    } else {
        actor->blockedFrames = 0;
    }
    return buttons;
}

unsigned tryLowHealthRetreat(Actor *actor)
{
    unsigned buttons = 0;
    if (!(missionFlags & 2)) {
        if (!actor->retreatState) {
            if (actor->health < actor->maxHealth * 0.3f) {
                if (randomBelow(100) < 20) {
                    if (actor->enemyTarget->health > actor->enemyTarget->maxHealth * 0.4f) {
                        actor->retreatFrame = 0;
                        actor->retreatState = 1;
                        int sound = randomInt() & 1 ? 3749 : 3763;
                        playActorSound(sound, actor);
                    }
                } else {
                    actor->retreatState = -1;
                }
            }
        } else if (actor->retreatState > 0) {
            if (++actor->retreatFrame < (gameFlags & Timing50Hz ? 500 : 600))
                buttons = retreatFromTarget(actor);
            else
                actor->retreatState = -1;
        }
    }
    return buttons;
}

int playStanceAnimation(Actor *actor, int alertClip, int idleClip)
{
    int action, face;
    if (actor->combatFlags & AlertStance) {
        playActorAnimation(actor, alertClip, actor->enemyDelay);
        action = 1;
        face = 1;
    } else {
        playActorAnimation(actor, idleClip, actor->enemyDelay);
        action = 2;
        face = 0;
    }
    playModelChannel(&actor->lighting, 0, face, 1);
    playModelChannel(&actor->lighting, 1, 2, 1);
    return action;
}
