#include "actor_events.h"
#include "guard_dialogue.h"
#include "model_draw.h"
#include "screen.h"
#include "stage_resources.h"

// Scale each clip separately. Applying the conversion to the sum
// would delay some answers by one frame at 50 Hz.
#define LINE_TIME(n) (gameFlags & Timing50Hz ? conversation->frames[n] * 50 / 60 : conversation->frames[n])

#define RESTORE_ROUTE()                                \
    if (actor->enemyScripts && actor->enemyScripts[0])  \
        actor->combatFlags |= HasPatrol

#define END_CONVERSATION()                                              \
    switchEnemyBehavior(actor, -1, conversation->resumeBehavior);        \
    stageActors.hitFlags |= 4;                                          \
    actor->enemyMode = 0;                                               \
    RESTORE_ROUTE();                                                    \
    actor->lighting.motionFlags &= ~1;                                  \
    actor->behaviorPhase = 0;                                           \
    return buttons

unsigned playGuardDialogue(Actor *actor)
{
    Actor *candidate = 0;
    GuardDialogue *conversation = 0;
    unsigned buttons = 0;
    int actorIndex;
    int dialogueIndex = 0;
    dialogueIndex = guardDialogueIndex();
    if (dialogueIndex < 0)
        return 0;
    conversation = &guardDialogues[stageLayout][dialogueIndex];
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            stageActors.dialogueStarted = 0;
            playActorAnimation(actor, 169, 12);
            actor->lighting.motionFlags |= 1;
            playModelChannel(&actor->lighting, 1, 0, 1);
            actor->conversation.frame = 0;
            actor->conversation.visibleFrames = 0;
            actor->conversation.gesture = 0;
            actor->conversation.pause = 0;
            actor->lockTarget = 0;
            actor->hitFlags = 4;
            ++actor->behaviorPhase;
            break;
        case 1:
            for (actorIndex = 0; actorIndex < stageActors.count; ++actorIndex) {
                candidate = stageActors.actors[actorIndex];
                if (candidate && candidate->enemyId == 70) {
                    if (!actor->enemyVariant) {
                        if (candidate->enemyVariant) {
                            actor->lockTarget = candidate;
                            actor->lighting.rotation.y = headingTo(&candidate->position, &actor->position);
                            break;
                        }
                    } else {
                        if (!candidate->enemyVariant) {
                            actor->lockTarget = candidate;
                            actor->lighting.rotation.y = headingTo(&candidate->position, &actor->position);
                            break;
                        }
                    }
                }
            }
            ++actor->behaviorPhase;
        case 2:
            if (actor->enemyVariant) {
                if (!stageActors.dialogueStarted)
                    break;
            } else {
                if (actor->targetDistance > 1000.0f)
                    break;
            }
            ++actor->behaviorPhase;
        case 3:
            if (!actor->enemyVariant) {
                playActorSound(conversation->sounds[0], actor);
                stageActors.dialogueStarted = 1;
                ++actor->behaviorPhase;
            } else {
                if (++actor->conversation.frame > LINE_TIME(0)) {
                    playActorSound(conversation->sounds[1], actor);
                    actor->conversation.frame = 0;
                    ++actor->behaviorPhase;
                }
            }
            break;
        case 4:
            if (!actor->enemyVariant) {
                if (++actor->conversation.frame > LINE_TIME(0) + LINE_TIME(1)) {
                    playActorSound(conversation->sounds[2], actor);
                    actor->conversation.frame = 0;
                    ++actor->behaviorPhase;
                }
            } else {
                if (++actor->conversation.frame > LINE_TIME(1) + LINE_TIME(2)) {
                    playActorSound(conversation->sounds[3], actor);
                    actor->conversation.frame = 0;
                    ++actor->behaviorPhase;
                }
            }
            break;
        case 5:
            if (!actor->enemyVariant) {
                if (++actor->conversation.frame > LINE_TIME(2) + LINE_TIME(3)) {
                    actor->conversation.frame = 0;
                    ++actor->behaviorPhase;
                }
            } else {
                if (++actor->conversation.frame > LINE_TIME(3)) {
                    actor->conversation.frame = 0;
                    ++actor->behaviorPhase;
                }
            }
            break;
        case 6:
            END_CONVERSATION();
        }

        if (!((actor->actorIndex + renderFrame) & 31)) {
            if ((actor->actorIndex + renderFrame) & 32) {
                // This half of the scan cycle ignores bodies.
            } else if (findNearbyFallen(&actor->routeTarget, actor)) {
                actor->combatFlags |= FoundFallen;
                switchEnemyBehavior(actor, -1, conversation->resumeBehavior);
                stageActors.hitFlags |= 4;
                actor->enemyMode = 0;
                actor->behaviorPhase = 0;
                RESTORE_ROUTE();
                actor->lighting.motionFlags &= ~1;
                return buttons;
            }
        }
        if (stageActors.alertLevel != 1) {
            END_CONVERSATION();
        }
        if (actor->combatFlags & PlayerContact) {
            if (turnToFaceTarget(actor, 1.0471976f)) {
                actor->alertRange = 500.0f;
                actor->alertState = 4;
                actor->combatFlags |= TurnOnLoss;
                END_CONVERSATION();
            }
        } else if (actor->combatFlags & TargetVisible) {
            if (++actor->conversation.visibleFrames > 60 || actor->targetDistance < 300.0f) {
                actor->alertState = 4;
                switchEnemyBehavior(actor, -1, conversation->resumeBehavior);
                stageActors.hitFlags |= 4;
                actor->enemyMode = 0;
                RESTORE_ROUTE();
                playActorAnimation(actor, 12, 8);
                actor->lighting.motionFlags &= ~1;
                actor->behaviorPhase = 0;
                return buttons;
            }
        }
        if (actor->lockTarget) {
            candidate = actor->lockTarget;
            if ((stageActors.hitFlags & 4) || (candidate->alertState & 16)) {
                if (candidate->alertState & 16) {
                    actor->alertState = 2;
                    actor->behaviorTimer = 0;
                }
                switchEnemyBehavior(actor, -1, conversation->resumeBehavior);
                actor->enemyMode = 0;
                RESTORE_ROUTE();
                actor->lighting.motionFlags &= ~1;
                actor->behaviorPhase = 0;
                return buttons;
            }
        }

        if (stageActors.dialogueStarted) {
            switch (actor->conversation.gesture) {
            case 0:
                if (!(actor->flags & AnimationEnded))
                    break;
                playActorAnimation(actor, 12, 8);
                actor->conversation.pause = (randomInt() & 90) + 100;
                ++actor->conversation.gesture;
                break;
            case 1:
                if (--actor->conversation.pause > 0)
                    break;
                playActorAnimation(actor, 169, 12);
                actor->lighting.motionFlags |= 1;
                playModelChannel(&actor->lighting, 1, 0, 1);
                actor->conversation.gesture = 0;
            }
        }
    }
    return buttons;
}

#undef LINE_TIME
#undef RESTORE_ROUTE
#undef END_CONVERSATION
