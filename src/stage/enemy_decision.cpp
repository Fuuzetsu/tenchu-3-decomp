#include "enemy_behavior.h"
#include "screen.h"

unsigned chooseEnemyInput(Actor *actor)
{
    unsigned buttons = 0;
    EnemyResponses *actions = &enemyResponses[actor->enemyId];

    if (actor->combatFlags & AlertStance) {
        switch (actor->alertState) {
        case 0:
            if (!(missionFlags & 2) && (actor->combatFlags & AlertStance)) {
                buttons = LeftThumb;
                break;
            }
            if ((actor->combatFlags & AlertStance) && (actor->lighting.renderFlags & 0x100000))
                setAttachmentVisibility(&actor->lighting, 1, 0);
            buttons = actions->patrol(actor);
            break;
        case 2:
            if (actor->animation != 9) {
                if ((actor->combatFlags & AlertStance) && (actor->lighting.renderFlags & 0x100000))
                    setAttachmentVisibility(&actor->lighting, 1, 0);
            }
            actor->alertHistory |= SearchedArea;
            buttons = actions->searchArea(actor);
            break;
        case 1:
            actor->alertHistory |= SawAlertOne;
            buttons = actions->patrol(actor);
            break;
        case 4:
            actor->alertHistory |= WatchedTarget;
            buttons = actions->assessThreat(actor);
            break;
        case 8:
            actor->alertHistory |= EnteredCombat;
            if (!(missionFlags & 1)) {
                switch (actor->lighting.modelId) {
                case 15: case 20:
                    break;
                default:
                    if (actor->lighting.renderFlags & 0x100000)
                        setAttachmentVisibility(&actor->lighting, 1, 0);
                }
            }
            if (canRequestAction94(actor))
                actor->queuedInput = 0x80000000;
            buttons = actions->combat(actor);
        }
    } else {
        switch (actor->alertState) {
        case 0:
            if (!(actor->enemyFlags & 0x200))
                selectAlertScript(actor);
            // Investigations preempt scripted movement in this order.
            if (actor->combatFlags & ReturnToPoint) {
                buttons = returnToRoutePoint(actor);
            } else if (actor->combatFlags & FoundFallen) {
                buttons = investigateFallen(actor);
            } else if (actor->combatFlags & FoundObject) {
                buttons = investigateObject(actor);
            } else if (actor->combatFlags & FollowingTarget) {
                buttons = followEnemyTarget(actor);
            } else if (actor->combatFlags & ReactingToItem) {
                buttons = reactToItemEffect(actor);
            } else if (actor->combatFlags & ReactingToLight) {
                buttons = reactToLight(actor);
            } else if ((actor->combatFlags & HasPatrol) && !(actor->combatFlags & RecoverMovement)) {
                buttons = playEnemyScript(actor);
            } else {
                if ((actor->combatFlags & HasPatrol) && actor->recoveryFrames-- < 0 &&
                    !(actor->combatFlags & (InhibitPatrolAction | MovementChanging))) {
                    actor->behaviorPhase = 0;
                    actor->scriptFlags &= ~CommandStarted;
                    actor->combatFlags &= ~RecoverMovement;
                    break;
                }
                actor->enemyFlags |= RestartAtNearest;
                buttons = actions->patrol(actor);
            }
            break;
        case 1:
            buttons = actions->patrol(actor);
            break;
        case 2:
            actor->alertHistory |= SearchedArea;
            actor->enemyFlags |= RestartAtNearest;
            buttons = actions->startSearch(actor);
            break;
        case 4:
            actor->alertHistory |= WatchedTarget;
            actor->enemyFlags |= RestartAtNearest;
            buttons = actions->watchTarget(actor);
            break;
        case 8:
            actor->alertHistory |= EnteredCombat;
            actor->enemyFlags |= RestartAtNearest;
            if (playerActors[0] && eventEligibility(playerActors[0]) != 2 && !(actor->combatFlags & AlertStance))
                buttons = LeftThumb;
            if (gameFlags & SplitScreen) {
                if (playerActors[1] && eventEligibility(playerActors[1]) != 2 && !(actor->combatFlags & AlertStance))
                    buttons = LeftThumb;
            }
        }
    }
    return buttons;
}
