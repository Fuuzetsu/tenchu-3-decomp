#include "actor_events.h"
#include "enemy_responses.h"
#include "screen.h"
#include "stage_resources.h"

void switchEnemyBehavior(Actor *actor, int type, int behavior)
{
    if (type != -1)
        actor->type = actorTypes[type];
    if (behavior != -1) {
        if (!stageLayout && currentStage == 30) {
            if (actor->type->character != 55)
                actor->enemyId = 33;
            else
                actor->enemyId = 32;
        } else {
            actor->enemyId = behavior;
        }
    }
}

int turnToFaceTarget(Actor *actor, float limit)
{
    int facing = 0;
    float angle, rate;
    if (!actor->enemyTarget)
        return facing;
    angle = headingTo(&actor->enemyTarget->position, &actor->position) - actor->lighting.rotation.y;
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    if (gameFlags & Timing50Hz)
        rate = 0.1f * 1.2f;
    else
        rate = 0.1f;
    actor->lighting.rotation.y += angle * rate;
    if (absoluteValue(angle) < limit)
        facing = 1;
    return facing;
}

unsigned jumpIntoCombat(Actor *actor)
{
    unsigned buttons = 0;
    int behavior;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
            actor->behaviorInput = ButtonA;
            actor->buttons = ButtonA;
            buttons = ButtonA;
            playActorSound(3461, actor);
            ++actor->behaviorPhase;
            break;
        case 1:
            // Only these three characters have a return behavior in the game.
            switch (actor->type->character) {
            case 57: behavior = 34; break;
            case 58: behavior = 35; break;
            case 61: behavior = 37;
            }
            switchEnemyBehavior(actor, -1, behavior);
            actor->behaviorPhase = 0;
            return buttons;
        }
    }
    return buttons;
}
