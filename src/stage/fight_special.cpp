#include "combat_decisions.h"

unsigned fightEm08(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    if (!canEngageTarget(actor))
        return cmd;
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(500.0f, 3);
        if (actor->behaviorPhase > 5 && actor->targetDistance > 700.0f && actor->behaviorPhase != 41)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorFrame = 0;
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsGuard(actor, 0, 600.0f);
            break;
        case 10:
            aligned = facingTarget(actor, 1.0471976f);
            if (!aligned) {
                actor->behaviorTimer = randomBelow(100) + 20;
                actor->behaviorPhase = 20;
            }
            SELECT_MODE(em08Tactics, 400.0f, 700.0f);
            break;
        case 12:
            SELECT_MOVEMENT(em08Tactics, 400.0f, 700.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &em08Tactics.attack, 400.0f, 700.0f);
            switch (action) {
            case 0: FACE_AND_PRESS(ButtonX, 90); break;
            case 1: actor->behaviorPhase = 41; break;
            case 2:
                cmd = LeftTrigger | ButtonX;
                actor->behaviorPhase = 35;
                actor->behaviorTimer = 90;
                break;
            case 3:
                actor->queuedInput = 2;
                actor->behaviorTimer = randomBelow(100) + 20;
                actor->behaviorPhase = 20;
                break;
            case 4:
                actor->queuedInput = 1;
                actor->behaviorTimer = randomBelow(100) + 20;
                actor->behaviorPhase = 20;
                break;
            case 5: FACE_AND_PRESS(ButtonB, randomBelow(100)); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        DELAYED_FOLLOWUP();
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
            if (actor->behaviorTimer-- > 0) {
                cmd = actor->behaviorInput;
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 1.0471976f);
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 35:
            actor->behaviorPhase = 10;
        }
    }
    return cmd;
}

unsigned fightEm10(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    if (!canEngageTarget(actor))
        return cmd;
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        RESTART_OUT_OF_RANGE(700.0f);
        switch (actor->behaviorPhase) {
        PURSUE_AND_CHOOSE(em10Tactics, 500.0f, 400.0f, 700.0f);
        case 40:
            action = selectRangeTactic(actor, &em10Tactics.attack, 400.0f, 700.0f);
            switch (action) {
            case 0: FACE_AND_PRESS(ButtonX, 90); break;
            case 1:
                cmd = ButtonX | Up;
                actor->behaviorInput = cmd;
                actor->behaviorPhase = 35;
                actor->behaviorTimer = 90;
                FACE_OPPONENT();
                break;
            case 2:
                cmd = LeftTrigger | ButtonX;
                actor->behaviorPhase = 35;
                actor->behaviorTimer = 90;
                break;
            case 3: actor->behaviorPhase = 41; break;
            case 4:
                actor->queuedInput = 2;
                actor->behaviorPhase = 35;
                FACE_OPPONENT();
                break;
            case 5: FACE_AND_PRESS(ButtonB, randomBelow(100)); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        DELAYED_FOLLOWUP();
        TURN_OR_BACKSTEP();
        case 35:
            actor->behaviorPhase = 10;
        }
    }
    return cmd;
}

unsigned fightEm23(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    if (!canEngageTarget(actor))
        return cmd;
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        RESTART_OUT_OF_RANGE(450.0f);
        switch (actor->behaviorPhase) {
        PURSUE_AND_CHOOSE(em23Tactics, 400.0f, 350.0f, 450.0f);
        case 40:
            action = selectRangeTactic(actor, &em23Tactics.attack, 350.0f, 450.0f);
            switch (action) {
            case 0: FACE_AND_PRESS(ButtonX, 90); break;
            case 1:
                cmd = ButtonX | Up;
                actor->behaviorInput = cmd;
                actor->behaviorPhase = 35;
                actor->behaviorTimer = 90;
                FACE_OPPONENT();
                break;
            case 2:
                cmd = LeftTrigger | ButtonX;
                actor->behaviorPhase = 35;
                actor->behaviorTimer = 90;
                break;
            case 3: actor->behaviorPhase = 41; break;
            case 4: FACE_AND_PRESS(ButtonB, randomBelow(100)); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        DELAYED_FOLLOWUP();
        TURN_OR_BACKSTEP();
        case 35:
            cmd = actor->behaviorInput;
            actor->behaviorPhase = 10;
        }
    }
    return cmd;
}

unsigned fightEm25(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    if (!canEngageTarget(actor))
        return cmd;
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        RESTART_OUT_OF_RANGE(1500.0f);
        switch (actor->behaviorPhase) {
        PURSUE_AND_CHOOSE(em25Tactics, 1500.0f, 400.0f, 1500.0f);
        case 13:
            if (actor->behaviorTimer-- > 0) {
                cmd = retreatFromTarget(actor);
            } else {
                FACE_OPPONENT();
                actor->behaviorPhase = 0;
            }
            break;
        case 40:
            action = selectRangeTactic(actor, &em25Tactics.attack, 400.0f, 1500.0f);
            switch (action) {
            case 0: FACE_AND_PRESS(LeftTrigger | ButtonX, 90); break;
            case 1:
                actor->queuedInput = 2;
                actor->behaviorPhase = 35;
                break;
            case 2:
                actor->queuedInput = 0x20000;
                actor->behaviorPhase = 41;
                break;
            case 3: FACE_AND_PRESS(ButtonB, randomBelow(100)); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        case 41:
            if (actor->flags & 32)
                break;
            ++actor->behaviorPhase;
            break;
        case 42:
            if (actor->flags & AnimationBlending)
                break;
            FACE_OPPONENT();
            cmd = LeftTrigger | ButtonX;
            actor->behaviorPhase = 35;
            actor->behaviorTimer = 90;
            break;
        TURN_OR_BACKSTEP();
        case 35:
            actor->behaviorPhase = 10;
        }
    }
    return cmd;
}

// This placement uses the boss pursuit rule and can counter an
// incoming attack before consulting its weighted choices.
unsigned fightEm15(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    if (stageActors.playerEventFlags & 4)
        return cmd;
    defenderFlags = actorState(actor->enemyTarget);
    if (defenderFlags & 0x80) {
        actor->behaviorPhase = 0;
        actor->behaviorTimer = 0;
        return cmd;
    }
    SAVE_VISIBLE_TARGET()
    if (!canEngageTarget(actor))
        return cmd;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase <= 40 && actor->targetDistance > 800.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 1, 300.0f);
            break;
        case 10:
            if (targetAttackMask(actor)) {
                cmd = ButtonB;
                break;
            }
            aligned = facingTarget(actor, 1.0471976f);
            if (!aligned) {
                turnTowardTarget(actor);
                break;
            }
            if (defenderFlags & 0x800000) {
                if (randomBelow(100) > 60) {
                    cmd = 0x40000000;
                    break;
                }
                actor->behaviorInput = randomInt() & 1 ? BlackButton | Left : BlackButton | Right;
                actor->behaviorPhase = 30;
                actor->behaviorTimer = 120;
                break;
            }
            SELECT_MODE(em15Tactics, 400.0f, 800.0f);
            break;
        case 12:
            SELECT_MOVEMENT(em15Tactics, 400.0f, 800.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &em15Tactics.attack, 400.0f, 800.0f);
            switch (action) {
            case 0: actor->behaviorPhase = 41; break;
            case 1:
                actor->queuedInput = 2;
                FACE_OPPONENT();
                break;
            case 2:
                actor->queuedInput = randomInt() & 1 ? 0x40000 : 0x80000;
                FACE_OPPONENT();
                break;
            case 3: FACE_AND_PRESS(ButtonX, 90); break;
            case 5: FACE_AND_PRESS(ButtonB, randomBelow(100)); break;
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
            actor->behaviorPhase = 0;
            cmd = actor->behaviorInput;
        }
    }
    return cmd;
}
