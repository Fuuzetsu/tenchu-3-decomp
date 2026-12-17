#include "actor_events.h"
#include "guard_dialogue.h"
#include "model_draw.h"
#include "stage_scenery.h"

#define RESTORE_ROUTE()                                \
    if (actor->enemyScripts && actor->enemyScripts[0])  \
        actor->combatFlags |= HasPatrol

#define END_EXCHANGE()                               \
    switchEnemyBehavior(actor, -1, behavior);         \
    stageActors.hitFlags |= 4;                        \
    actor->enemyMode = 0;                             \
    RESTORE_ROUTE();                                  \
    actor->behaviorPhase = 0;                         \
    actor->lighting.motionFlags &= ~1;                \
    return command

// Three lines, with the start gated by a scenery event. The delays
// are fixed frame counts even when the game runs at 50 Hz.
unsigned playSceneryDialogue(Actor *actor)
{
    Actor *other = 0;
    unsigned command = 0;
    int index;
    int behavior;
    if (actor->type->character != 46)
        behavior = 25;
    else
        behavior = 23;

    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            playActorAnimation(actor, 169, 12);
            playModelChannel(&actor->lighting, 1, 0, 1);
            stageActors.dialogueStarted = 0;
            actor->conversation.frame = 0;
            actor->conversation.visibleFrames = 0;
            actor->conversation.gesture = 2;
            actor->conversation.pause = 0;
            actor->lockTarget = 0;
            actor->hitFlags = 4;
            ++actor->behaviorPhase;
            break;
        case 1:
            for (index = 0; index < stageActors.count; ++index) {
                other = stageActors.actors[index];
                if (other && other->enemyId == 60) {
                    if (!actor->enemyVariant) {
                        if (other->enemyVariant) {
                            actor->lockTarget = other;
                            break;
                        }
                    } else {
                        if (!other->enemyVariant) {
                            actor->lockTarget = other;
                            break;
                        }
                    }
                }
            }
            ++actor->behaviorPhase;
        case 2:
            if (sceneryEventIndex() <= 0)
                break;
            if (actor->targetDistance > 1200.0f || stageActors.dialogueStarted)
                break;
            ++actor->behaviorPhase;
        case 3:
            if (!actor->enemyVariant) {
                stageActors.dialogueStarted = 1;
                playActorSound(3191, actor);
                actor->conversation.gesture = 0;
                ++actor->behaviorPhase;
            } else {
                if (!stageActors.dialogueStarted)
                    break;
                if (++actor->conversation.frame > 190) {
                    playActorSound(3192, actor);
                    actor->conversation.gesture = 0;
                    actor->conversation.frame = 0;
                    ++actor->behaviorPhase;
                }
            }
            break;
        case 4:
            if (!actor->enemyVariant) {
                if (++actor->conversation.frame > 400) {
                    playActorSound(3193, actor);
                    actor->conversation.gesture = 0;
                    actor->conversation.frame = 0;
                    ++actor->behaviorPhase;
                }
            } else {
                if (++actor->conversation.frame > 210) {
                    actor->conversation.frame = 0;
                    ++actor->behaviorPhase;
                }
            }
            break;
        case 5:
            if (++actor->conversation.frame > 240) {
                actor->conversation.frame = 0;
                ++actor->behaviorPhase;
            }
            break;
        case 6:
            END_EXCHANGE();
        }

        if (!((actor->actorIndex + renderFrame) & 31)) {
            if (findNearbyFallen(&actor->routeTarget, actor)) {
                actor->combatFlags |= FoundFallen;
                switchEnemyBehavior(actor, -1, behavior);
                stageActors.hitFlags |= 4;
                actor->enemyMode = 0;
                actor->behaviorPhase = 0;
                RESTORE_ROUTE();
                actor->lighting.motionFlags &= ~1;
                return command;
            }
        }
        if (stageActors.alertLevel != 1) {
            END_EXCHANGE();
        }
        if (actor->combatFlags & PlayerContact) {
            if (turnToFaceTarget(actor, 1.0471976f)) {
                actor->alertRange = 500.0f;
                actor->alertState = 4;
                actor->combatFlags |= TurnOnLoss;
                END_EXCHANGE();
            }
        } else if (actor->combatFlags & TargetVisible) {
            if (++actor->conversation.visibleFrames > 60 || actor->targetDistance < 300.0f) {
                actor->alertState = 4;
                END_EXCHANGE();
            }
        }
        if (actor->lockTarget) {
            other = actor->lockTarget;
            if ((stageActors.hitFlags & 4) || (other->alertState & 16)) {
                if (other->alertState & 16) {
                    actor->alertState = 2;
                    actor->behaviorTimer = 0;
                }
                switchEnemyBehavior(actor, -1, behavior);
                actor->enemyMode = 0;
                RESTORE_ROUTE();
                actor->behaviorPhase = 0;
                actor->lighting.motionFlags &= ~1;
                return command;
            }
        }
        if (stageActors.dialogueStarted) {
            switch (actor->conversation.gesture) {
            case 0:
                playActorAnimation(actor, 169, 12);
                playModelChannel(&actor->lighting, 1, 0, 1);
                actor->lighting.motionFlags |= 1;
                ++actor->conversation.gesture;
                break;
            case 1:
                if (!(actor->flags & AnimationEnded))
                    break;
                actor->lighting.motionFlags &= ~1;
                playActorAnimation(actor, 12, 8);
                ++actor->conversation.gesture;
            }
        }
    }
    return command;
}

#undef RESTORE_ROUTE
#undef END_EXCHANGE
