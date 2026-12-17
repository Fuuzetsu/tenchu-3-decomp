#include "combat_decisions.h"

unsigned fightEm09(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    if (!canEngageTarget(actor))
        return cmd;
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        cmd = respondToTargetAim(actor, 0, 0, 0);
        if (cmd)
            return 0;
        if (actor->behaviorPhase > 5 && actor->targetDistance > 800.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorFrame = 0;
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsGuard(actor, 0, 500.0f);
            break;
        case 10:
            WAIT_FOR_FACING()
            SELECT_MODE(em09Tactics, 400.0f, 800.0f);
            break;
        case 12:
            SELECT_MOVEMENT(em09Tactics, 400.0f, 800.0f, 30);
            break;
        case 13:
            if (actor->behaviorTimer-- > 0) {
                cmd = retreatFromTarget(actor);
            } else {
                FACE_OPPONENT();
                actor->behaviorPhase = 0;
            }
            break;
        case 40:
            action = selectRangeTactic(actor, &em09Tactics.attack, 400.0f, 800.0f);
            actor->combatFlags |= InhibitPatrolAction;
            switch (action) {
            case 0:
                cmd = ButtonX;
                actor->behaviorPhase = 35;
                FACE_OPPONENT();
                break;
            case 1:
                // Use the regular attack while effect slot 3 is occupied.
                if (!actor->enemyEffects[3]) {
                    cmd = LeftTrigger | ButtonX;
                    actor->behaviorPhase = 36;
                } else {
                    cmd = ButtonX;
                    actor->behaviorPhase = 35;
                    FACE_OPPONENT();
                }
                break;
            case 2:
                actor->queuedInput = 1;
                actor->behaviorPhase = 10;
                break;
            ATTACK_ALTERNATIVES();
            }
            break;
        case 41:
            if (actor->flags & 32)
                break;
            ++actor->behaviorPhase;
        case 42:
            if (actor->flags & AnimationBlending)
                break;
            FACE_OPPONENT();
            actor->queuedInput = 4;
            actor->behaviorPhase = 10;
            break;
        case 20:
            if (actor->behaviorTimer-- > 0) {
                cmd = actor->behaviorInput;
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 1.0471976f);
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 30:
            turnTowardTarget(actor);
            if (actor->behaviorTimer-- > 0) {
                if (actor->targetDistance < 200.0f)
                    cmd = Down;
                else
                    cmd = actor->behaviorInput;
            } else {
                actor->behaviorPhase = 0;
            }
            break;
        case 35:
            if (actor->flags & AnimationBlending)
                break;
            if (randomBelow(100) > 80 && actor->targetDistance <= 500.0f) {
                cmd = LeftTrigger | ButtonX;
                actor->behaviorPhase = 36;
                break;
            }
            actor->behaviorPhase = 10;
            break;
        case 36:
            if (actor->flags & AnimationBlending)
                break;
            if (randomBelow(100) > 80) {
                actor->behaviorPhase = 37;
                actor->blockedFrames = 10;
            } else {
                actor->behaviorPhase = 10;
                break;
            }
        case 37:
            cmd = Down;
            if (++actor->blockedFrames < 30)
                break;
            actor->queuedInput = 1;
            actor->behaviorPhase = 10;
        }
    }
    return cmd;
}
