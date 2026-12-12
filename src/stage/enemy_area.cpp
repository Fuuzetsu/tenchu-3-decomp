#include "body_list.h"
#include "doors.h"
#include "enemy.h"

int enemyInRange(Actor *actor, float limit, int includeAlert)
{
    if (actor->enemyMode)
        return 1;
    if (includeAlert) {
        if (actor->alertState || actor->playerDistance[0] <= limit || actor->playerDistance[1] <= limit)
            return 1;
    } else {
        if (actor->playerDistance[0] <= limit || actor->playerDistance[1] <= limit)
            return 1;
    }
    return 0;
}

int updateEnemyArea(Actor *actor)
{
    int visible = 1;
    int active = areaIsActive(&actor->stagePosition, &actor->areaLayer);
    if (!active) {
        if (actor->areaGrace > 0) {
            --actor->areaGrace;
            active = 1;
        }
    } else {
        actor->areaGrace = 10;
    }
    if (actor->combatFlags & ForceInactiveArea) {
        active = 0;
        actor->areaGrace = 0;
    }
    if (active) {
        if (actor->combatFlags & OutsideActiveArea) {
            if (actor->combatFlags & RestoreRegistration) {
                registerActor(actor);
                actor->flags &= ~ActorDetached;
            } else if (actor->alertState == 16 && actor->category < 9000) {
                registerFallenActor(actor);
            }
            actor->combatFlags &= ~(OutsideActiveArea | RestoreRegistration);
        }
    } else {
        visible = 0;
        if (!(actor->combatFlags & OutsideActiveArea)) {
            actor->combatFlags |= OutsideActiveArea;
            if (!(actor->flags & ActorDetached)) {
                unregisterActor(actor);
                actor->flags |= ActorDetached;
                actor->combatFlags |= RestoreRegistration;
            } else if (actor->alertState == 16 && actor->category < 9000) {
                unregisterFallenActor(actor);
            }
            if (enemyExitActions[actor->type->character])
                enemyExitActions[actor->type->character](actor);
        }
    }
    return visible;
}

void drawEnemy(void *task)
{
    Actor *actor = (Actor *)task;
    if (!updateEnemyArea(actor))
        return;
    if (currentStage != 3 && gameplaySuspended())
        return;
    if (!enemyInRange(actor, 3500.0f, 0))
        return;
    drawActorModel(&actor->lighting, 3);
}
