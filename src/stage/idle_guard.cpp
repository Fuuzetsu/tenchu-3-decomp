#include "enemy_responses.h"
#include "model_draw.h"
#include "screen.h"

#define RESUME_PATROL()                                        \
    switchEnemyBehavior(actor, -1, behavior);                  \
    actor->group = 16;                                         \
    stageActors.hitFlags |= 1;                                 \
    actor->enemyMode = 0;                                      \
    if (actor->enemyScripts && actor->enemyScripts[0])          \
        actor->combatFlags |= HasPatrol

unsigned idleStageGuard(Actor *actor)
{
    unsigned buttons = 0;
    int behavior;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            actor->conversation.frame = 0;
            actor->conversation.visibleFrames = 0;
            actor->hitFlags = 1;
            playModelChannel(&actor->lighting, 0, 0, 1);
            actor->group = 128;
            ++actor->behaviorPhase;
            switch (actor->enemyVariant & 3) {
            case 0: case 3:
                playActorAnimation(actor, 191, 10);
                playModelChannel(&actor->lighting, 1, 4, 1);
                ++actor->behaviorPhase;
                break;
            case 1:
                playActorAnimation(actor, 192, 10);
                playModelChannel(&actor->lighting, 1, 0, 1);
                break;
            case 2:
                playActorAnimation(actor, 194, 10);
                playModelChannel(&actor->lighting, 1, 0, 1);
            }
            break;
        case 2:
            if (actor->flags & AnimationEnded) {
                if (++actor->conversation.frame > 5) {
                    playActorAnimation(actor, 193, 4);
                    playModelChannel(&actor->lighting, 1, 4, 1);
                    actor->conversation.frame = 0;
                } else {
                    playActorAnimation(actor, 191, 4);
                    playModelChannel(&actor->lighting, 1, 3, 1);
                }
            }
        }
        behavior = 23;
        if (!((actor->actorIndex + renderFrame) & 31)) {
            if ((actor->actorIndex + renderFrame) & 32) {
                // Only the alternate scan checks for a fallen actor.
            } else if (findNearbyFallen(&actor->routeTarget, actor)) {
                actor->combatFlags |= FoundFallen;
                actor->behaviorPhase = 0;
                RESUME_PATROL();
            }
        }
        if ((stageActors.alertLevel == 8 && actor->targetDistance < 500.0f) || (stageActors.hitFlags & 1)) {
            if (turnToFaceTarget(actor, 1.0471976f)) {
                RESUME_PATROL();
            }
        } else if (actor->combatFlags & PlayerContact) {
            if (turnToFaceTarget(actor, 1.0471976f)) {
                actor->alertRange = 500.0f;
                actor->alertState = 4;
                actor->combatFlags |= TurnOnLoss;
                RESUME_PATROL();
            }
        } else if (actor->combatFlags & TargetVisible) {
            if (++actor->conversation.visibleFrames > 60) {
                actor->alertState = 4;
                RESUME_PATROL();
            }
        }
    }
    return buttons;
}

#undef RESUME_PATROL
