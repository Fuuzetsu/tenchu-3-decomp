#include "actor_events.h"
#include "enemy.h"
#include "model_draw.h"
#include "screen.h"

#define ADVANCE_COMMAND()                 \
    ++actor->commandIndex;                \
    actor->scriptFlags &= ~CommandStarted

#define WAIT_COMMAND()                    \
    if (actor->commandTime-- > 0)         \
        break;                            \
    ADVANCE_COMMAND()

#define BRANCH_COMMAND()                      \
    actor->scriptIndex = step->angle;         \
    actor->commandIndex = step->option;       \
    step->x = 0;                              \
    actor->scriptFlags &= ~CommandStarted

// The two long animation commands defer most patrol interruptions.
#define CAN_INTERRUPT (actor->commandId != 14 && actor->commandId != 7)

unsigned playEnemyScript(Actor *actor)
{
    unsigned mask = 0;
    EnemyCommand *step;
    float distance, angle, height;
    switch (actor->behaviorPhase) {
    case 0:
        actor->scriptFlags &= ~CommandStarted;
        actor->behaviorFrame = 0;
        ++actor->behaviorPhase;
    case 1:
        if (!(actor->scriptFlags & CommandStarted))
            startEnemyCommand(actor);
        step = &actor->enemyScripts[actor->scriptIndex][actor->commandIndex];
        switch (actor->commandId) {
        case 1:
            WAIT_COMMAND();
            break;
        case 3: case 4: case 8:
            if (absoluteValue(wrapAngle(actor->lighting.rotation.y - actor->routeHeading)) > 0.05235988f) {
                mask = actor->scriptFlags & TurnPositive ? 8 : 4;
                break;
            }
            actor->lighting.rotation.y = actor->routeHeading;
            WAIT_COMMAND();
            break;
        case 5: case 11:
            distance = horizontalDistanceSquared(&actor->routeTarget, &actor->position);
            if (distance < 1600.0f) {
                WAIT_COMMAND();
                break;
            }
            height = actor->position.y - floorHeightAhead(actor, 120.0f);
            mask = (actor->commandId == 11 ? 0x1000 : 0) | 1;
            angle = headingTo(&actor->routeTarget, &actor->position);
            if (absoluteValue(actor->lighting.rotation.y - angle) > 0.0872664675f) {
                if (turnInput(actor, angle) & 8)
                    mask |= 8;
                else
                    mask |= 4;
            }
            if (actor->enemyFlags & 1) {
                if (actor->flags & MovementBlocked) {
                    ++actor->blockedFrames;
                    if (actor->blockedFrames > 15) {
                        if (!(actor->combatFlags & InhibitAutoJump) && height >= 50.0f && height <= 340.0f) {
                            mask |= 0x100;
                            break;
                        }
                        actor->blockedFrames = 0;
                        actor->combatFlags |= RecoverMovement;
                        actor->recoveryFrames = gameFlags & Timing50Hz ? 300 : 360;
                        actor->blockedFrames = 0;
                    }
                } else {
                    actor->blockedFrames = 0;
                }
            } else {
                if (actor->flags & MovementBlocked) {
                    if (height >= 50.0f && height <= 110.0f) {
                        mask |= 0x100;
                        break;
                    }
                    if (actor->blockedFrames++ > 90) {
                        actor->blockedFrames = 0;
                        actor->combatFlags |= RecoverMovement;
                        actor->recoveryFrames = gameFlags & Timing50Hz ? 300 : 360;
                        break;
                    }
                } else {
                    actor->blockedFrames = 0;
                }
            }
            break;
        case 2:
            if (!(actor->combatFlags & InhibitPatrolAction)) {
                mask = 0x8000000;
                actor->behaviorPhase = 5;
            }
            break;
        case 6:
            if (!(actor->combatFlags & InhibitPatrolAction)) {
                mask = 0x10000000;
                actor->behaviorPhase = 5;
            }
            break;
        case 12:
            if (!(actor->combatFlags & InhibitPatrolAction)) {
                actor->queuedInput = 0x100;
                ++actor->commandIndex;
            }
            break;
        case 13:
            if (!(actor->combatFlags & InhibitPatrolAction)) {
                mask = 0x102;
                ADVANCE_COMMAND();
            }
            break;
        case 7:
            playActorAnimation(actor, 166, 12);
            blendModelChannel(&actor->lighting, 0, 1, 5.0f);
            playModelChannel(&actor->lighting, 1, 2, 0);
            actor->behaviorPhase = 70;
            break;
        case 14:
            playActorAnimation(actor, 197, 10);
            actor->behaviorPhase = 50;
            break;
        case 17:
            WAIT_COMMAND();
            break;
        // The command stream is writable. Commands 19 through 22 use
        // the position word as a counter or clear it when branching.
        case 19:
            if (step->x++ < step->frames) {
                ADVANCE_COMMAND();
                break;
            }
            BRANCH_COMMAND();
            break;
        case 20:
            if (!(stageActors.scriptSignal & (1 << step->frames))) {
                ADVANCE_COMMAND();
                break;
            }
            BRANCH_COMMAND();
            break;
        case 21:
            if (!(actor->combatFlags & InhibitPatrolAction)) {
                mask = 0x101;
                ADVANCE_COMMAND();
            }
            break;
        case 22:
            if (step->x++ >= step->frames) {
                ++actor->commandIndex;
                step->x = 0;
                actor->scriptFlags &= ~CommandStarted;
                break;
            }
            actor->commandIndex = step->angle;
            actor->scriptFlags &= ~CommandStarted;
            break;
        case 23:
            if (!(actor->combatFlags & InhibitPatrolAction)) {
                playActorAnimation(actor, 164, 10);
                actor->behaviorPhase = 60;
            }
        }
        break;
    case 5:
        if (!(actor->flags & AnimationEnded))
            break;
        ++actor->behaviorPhase;
    case 6:
        WAIT_COMMAND();
        actor->behaviorPhase = 1;
        break;
    case 10:
        if (actor->behaviorTimer-- > 0) {
            mask = actor->behaviorInput;
            if (actor->flags & MovementBlocked)
                ++actor->behaviorTimer;
        } else {
            actor->behaviorPhase = 1;
        }
        break;
    case 20:
        if (actor->behaviorTimer-- > 0) {
            mask = 0;
        } else {
            actor->behaviorTimer = randomBelow(20) + 45;
            playModelChannel(&actor->lighting, 1, 2, 1);
            actor->behaviorPhase = 10;
        }
        break;
    case 50:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 198, 0);
        blendModelChannel(&actor->lighting, 0, 1, 5.0f);
        playModelChannel(&actor->lighting, 1, 2, 0);
        ++actor->behaviorPhase;
        break;
    case 51:
        if (!actor->commandTime) {
            playActorAnimation(actor, 196, 8);
            actor->lighting.motionFlags |= 1;
            actor->commandTime = -1;
            ++actor->behaviorPhase;
        } else if (actor->commandTime < 0) {
            actor->commandTime = -1;
            if (actor->commandCounter++ > 1200) {
                actor->commandTime = (short)randomBelow(120);
                actor->commandCounter = 0;
            }
        }
        if (actor->targetDistance <= 300.0f)
            --actor->commandTime;
        break;
    case 52:
        if (actor->lighting.frame == 30)
            playActorSound(3888, actor);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->lighting.motionFlags &= ~1;
        playActorAnimation(actor, 198, 0);
        actor->behaviorPhase = 51;
        break;
    case 60:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 205, 0);
        actor->lighting.motionFlags |= 1;
        ++actor->behaviorPhase;
        break;
    case 61:
        if (!(actor->flags & AnimationEnded))
            break;
        if (actor->commandCounter++ < 2) {
            actor->behaviorPhase = 60;
            break;
        }
        actor->commandCounter = 0;
        ++actor->behaviorPhase;
    case 62:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 206, 0);
        actor->lighting.motionFlags |= 1;
        ++actor->behaviorPhase;
        break;
    case 63:
        if (!(actor->flags & AnimationEnded))
            break;
        if (actor->commandCounter++ < 5) {
            actor->behaviorPhase = 62;
            break;
        }
        playActorAnimation(actor, 207, 0);
        actor->behaviorPhase = 5;
        break;
    case 70:
        if (actor->commandTime-- > 0)
            break;
        actor->behaviorPhase = 5;
    }

    if (CAN_INTERRUPT) {
        if (checkEnemyTarget(actor)) {
            actor->combatFlags |= 32;
            actor->behaviorPhase = 0;
            goto done;
        }
        if (itemEffectActive() && (actor->category < 5100 || actor->category > 5300)
            && actor->lighting.modelId != 41 && actor->lighting.modelId != 55
            && actor->lighting.modelId != 56 && actor->lighting.modelId != 57) {
            actor->combatFlags |= 16;
            actor->behaviorPhase = 0;
            goto done;
        }
        if (checkEnemyLight(actor)) {
            actor->behaviorPhase = 0;
            goto done;
        }
    }
    if ((actor->combatFlags & TargetVisible) && CAN_INTERRUPT) {
        turnTowardTarget(actor);
        actor->alertRange = 800.0f;
        actor->alertState = 4;
        actor->combatFlags |= HasSearchPoint;
        actor->behaviorPhase = 0;
        actor->behaviorTimer = 0;
        goto done;
    }
    if (actor->combatFlags & PlayerContact) {
        if (CAN_INTERRUPT) {
            turnTowardTarget(actor);
            actor->alertRange = 500.0f;
            actor->alertState = 2;
            actor->behaviorTimer = 0;
            recordNoise(&actor->position, 1500.0f * 1500.0f);
            mask = 64;
            actor->behaviorPhase = 0;
        } else {
            actor->alertState = 2;
            actor->behaviorTimer = 0;
            actor->combatFlags |= 0x8000;
            ++actor->commandIndex;
            if (actor->commandId != 14)
                actor->behaviorPhase = 0;
            else
                actor->behaviorPhase = 200;
            recordNoise(&actor->position, 1500.0f * 1500.0f);
        }
        goto done;
    }
    if (actor->combatFlags & OtherActorContact) {
        // Both random durations advance the generator. Only the second survives.
        actor->behaviorTimer = randomBelow(45) + 23;
        actor->behaviorInput = randomInt() & 1 ? 4 : 8;
        actor->behaviorTimer = randomBelow(45) + 23;
        actor->behaviorPhase = 10;
        actor->behaviorInput |= 1;
    }
    if (stageActors.alertLevel == 8 && actor->targetDistance < 2000.0f) {
        mask = 64;
        if (actor->combatFlags & TargetVisible) {
            actor->alertState = 8;
            actor->combatFlags &= ~HasSearchPoint;
        } else {
            actor->alertState = 2;
        }
        actor->behaviorTimer = 0;
        actor->behaviorPhase = 0;
    } else if (CAN_INTERRUPT && (actor->combatFlags & TargetVisible)) {
        actor->alertState = 4;
        actor->behaviorPhase = 0;
    }

    // Stagger the two searches by actor index, alternating every 32 frames.
    if (CAN_INTERRUPT && !((actor->actorIndex + renderFrame) & 31)) {
        if ((actor->actorIndex + renderFrame) & 32) {
            if (findNearbyObject(&actor->routeTarget, actor)) {
                actor->combatFlags |= FoundObject;
                actor->behaviorPhase = 0;
            }
        } else {
            if (findNearbyFallen(&actor->routeTarget, actor)) {
                actor->combatFlags |= FoundFallen;
                actor->behaviorPhase = 0;
            }
        }
    }
done:
    return mask;
}
