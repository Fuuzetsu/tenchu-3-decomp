#include "boss_decisions.h"

void usePl01Item(Actor *actor, unsigned *)
{
    actor->enemyItemCode = ItemCodeBase + 23;
    addItem(ItemCodeBase + 23, &actor->bag, 1);
    useEnemyItem(actor);
    actor->behaviorPhase = 35;
}

unsigned fightPl20(Actor *actor)
{
    int odds, action, aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    BOSS_ENGAGEMENT();
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase < 40 && actor->targetDistance > 800.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 1, 260.0f);
            break;
        case 10:
            TURN_BEFORE_CHOICE(aligned)
            if (defenderFlags & 0x800000) {
                START_SIDESTEP();
                break;
            }
            SELECT_MODE(pl20Tactics, 260.0f, 800.0f);
            break;
        case 12:
            SELECT_MOVEMENT(pl20Tactics, 260.0f, 800.0f, 30);
            SELECT_DISTANCE_ACTION()
            break;
        case 40:
            action = selectRangeTactic(actor, &pl20Tactics.attack, 260.0f, 800.0f);
            switch (action) {
            case 0: startBossAttack(actor, &cmd); break;
            case 1: prepareDuelFollowup(actor, &cmd); break;
            case 2: startFacingSpecial(actor, &cmd); break;
            case 3: jumpIntoDuelAttack(actor, &cmd); break;
            case 4: prepareDuelCombo(actor, &cmd); break;
            case 5: startDuelGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        BOSS_FOLLOWUP(4);
        case 50:
            if (actor->flags & 32)
                break;
            ++actor->behaviorPhase;
        case 51:
            if (actor->flags & AnimationBlending)
                break;
            FACE_OPPONENT();
            actor->queuedInput = 0x20000;
            ++actor->behaviorPhase;
            break;
        case 52:
            if (actor->flags & 32)
                break;
            if (actor->flags & AnimationBlending)
                break;
            actor->queuedInput = 0;
            odds = randomBelow(100);
            if (odds > 60 || actor->emergencyItem) {
                odds = randomBelow(100);
                if (odds > 75) {
                    actor->enemyItemCode = ItemCodeBase + 23;
                } else if (odds > 50) {
                    if (!(actor->statusFlags & 4)) {
                        actor->enemyItemCode = ItemCodeBase + 14;
                    } else {
                        actor->behaviorPhase = 10;
                        break;
                    }
                } else if (odds > 25) {
                    actor->enemyItemCode = ItemCodeBase + 18;
                } else {
                    actor->enemyItemCode = ItemCodeBase + 11;
                }
            } else {
                if (actor->health < actor->maxHealth * 0.5f) {
                    actor->enemyItemCode = ItemCodeBase + 3;
                    actor->emergencyItem = 1;
                } else {
                    actor->behaviorPhase = 10;
                    break;
                }
            }
            addItem(actor->enemyItemCode, &actor->bag, 1);
            useEnemyItem(actor);
            actor->behaviorPhase = 35;
            break;
        case 20:
            TRACK_DURING_MOVEMENT()
            break;
        case 30:
            EVADE_DURING_MOVE(260.0f)
            break;
        case 35:
            actor->behaviorPhase = 0;
            cmd = actor->behaviorInput;
        }
    }
    return cmd;
}

unsigned fightPl01(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    BOSS_ENGAGEMENT();
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase < 40 && actor->targetDistance > 450.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 1, 340.0f);
            break;
        case 10:
            TURN_BEFORE_CHOICE(aligned)
            if (defenderFlags & 0x800000) {
                START_SIDESTEP();
                break;
            }
            SELECT_MODE(pl01Tactics, 360.0f, 450.0f);
            break;
        case 12:
            SELECT_MOVEMENT(pl01Tactics, 360.0f, 450.0f, 30);
            SELECT_DISTANCE_ACTION()
            break;
        case 40:
            action = selectRangeTactic(actor, &pl01Tactics.attack, 360.0f, 450.0f);
            switch (action) {
            case 0: startBossAttack(actor, &cmd); break;
            case 1: prepareDuelFollowup(actor, &cmd); break;
            case 2: actor->behaviorPhase = 45; break;
            case 3: prepareDuelCombo(actor, &cmd); break;
            case 4: preparePl01Finisher(actor, &cmd); break;
            case 5: jumpIntoDuelAttack(actor, &cmd); break;
            case 6: startDuelGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        BOSS_FOLLOWUP(4);
        case 45:
            if (actor->flags & 32)
                break;
            ++actor->behaviorPhase;
        case 46:
            if (actor->flags & AnimationBlending)
                break;
            FACE_OPPONENT();
            actor->queuedInput = 0x8000000;
            ++actor->behaviorPhase;
            break;
        case 47:
            if (actor->flags & 32)
                break;
            if (actor->flags & AnimationBlending)
                break;
            actor->queuedInput = 0;
            usePl01Item(actor, &cmd);
            break;
        case 50:
            if (actor->flags & 32)
                break;
            ++actor->behaviorPhase;
        case 51:
            if (actor->flags & AnimationBlending)
                break;
            FACE_OPPONENT();
            actor->queuedInput = 0x20000;
            ++actor->behaviorPhase;
            break;
        case 52:
            if (actor->flags & 32)
                break;
            if (actor->flags & AnimationBlending)
                break;
            FACE_OPPONENT();
            actor->queuedInput = 0x8000000;
            ++actor->behaviorPhase;
            break;
        case 53:
            if (actor->flags & 32)
                break;
            if (actor->flags & AnimationBlending)
                break;
            actor->queuedInput = 0;
            usePl01Item(actor, &cmd);
            break;
        case 60:
            if (actor->flags & 32)
                break;
            ++actor->behaviorPhase;
        case 61:
            if (actor->flags & AnimationBlending)
                break;
            FACE_OPPONENT();
            actor->queuedInput = 0x20000;
            ++actor->behaviorPhase;
            break;
        case 62:
            if (actor->flags & 32)
                break;
            if (actor->flags & AnimationBlending)
                break;
            FACE_OPPONENT();
            actor->queuedInput = 4;
            actor->behaviorPhase = 10;
            break;
        case 20:
            TRACK_DURING_MOVEMENT()
            break;
        case 30:
            EVADE_DURING_MOVE(360.0f)
            break;
        case 35:
            actor->behaviorPhase = 0;
            cmd = actor->behaviorInput;
        }
    }
    return cmd;
}

unsigned fightPl02(Actor *actor)
{
    int odds, action, aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    BOSS_ENGAGEMENT();
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase < 40 && actor->targetDistance > 800.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 1, 280.0f);
            break;
        case 10:
            TURN_BEFORE_CHOICE(aligned)
            if (defenderFlags & 0x800000) {
                START_SIDESTEP();
                break;
            }
            SELECT_MODE(pl02Tactics, 300.0f, 800.0f);
            break;
        case 12:
            SELECT_MOVEMENT(pl02Tactics, 300.0f, 800.0f, 30);
            SELECT_DISTANCE_ACTION()
            break;
        case 40:
            action = selectRangeTactic(actor, &pl02Tactics.attack, 300.0f, 800.0f);
            switch (action) {
            case 0: startBossAttack(actor, &cmd); break;
            case 1: usePl02Item(actor, &cmd); break;
            case 2: prepareDuelFollowup(actor, &cmd); break;
            case 3: prepareDuelCombo(actor, &cmd); break;
            case 4: startDuelGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        BOSS_FOLLOWUP(4);
        case 50:
            if (actor->flags & 32)
                break;
            ++actor->behaviorPhase;
        case 51:
            if (actor->flags & AnimationBlending)
                break;
            FACE_OPPONENT();
            actor->queuedInput = 0x20000;
            ++actor->behaviorPhase;
            break;
        case 52:
            if (actor->flags & 32)
                break;
            if (actor->flags & AnimationBlending)
                break;
            odds = randomBelow(100);
            if (odds > 60) {
                if (randomInt() & 1)
                    actor->behaviorPhase = 10;
                else
                    usePl02Item(actor, &cmd);
            } else {
                actor->behaviorPhase = 41;
            }
            break;
        case 20:
            TRACK_DURING_MOVEMENT()
            break;
        case 30:
            EVADE_DURING_MOVE(300.0f)
            break;
        case 35:
            actor->behaviorPhase = 0;
            cmd = actor->behaviorInput;
        }
    }
    return cmd;
}
