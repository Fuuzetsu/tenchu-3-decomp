#include "boss_decisions.h"

unsigned fightBs04(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    BOSS_ENGAGEMENT();
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase < 40 && actor->targetDistance > 1800.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 0, 800.0f);
            break;
        case 10:
            COUNTER_INCOMING()
            TURN_BEFORE_CHOICE(aligned)
            SIDESTEP_OR_WAIT()
            SELECT_MODE(bs04Tactics, 600.0f, 1800.0f);
            break;
        case 12:
            SELECT_MOVEMENT(bs04Tactics, 600.0f, 1800.0f, 30);
            SELECT_DISTANCE_ACTION()
            break;
        case 13:
            BOSS_RETREAT()
            break;
        case 40:
            action = selectRangeTactic(actor, &bs04Tactics.attack, 600.0f, 1800.0f);
            switch (action) {
            case 0: startBossAttack(actor, &cmd); break;
            case 1: startFacingSpecial(actor, &cmd); break;
            case 2: beginBossFollowup(actor, &cmd); break;
            case 3: startBossAction58(actor, &cmd); break;
            case 4: prepareBs04Attack(actor, &cmd); break;
            case 5: startBossGrab(actor, &cmd); break;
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
            actor->queuedInput = 0x20000;
            ++actor->behaviorPhase;
            break;
        case 52:
            if (actor->flags & 32)
                break;
            ++actor->behaviorPhase;
        case 53:
            if (actor->flags & AnimationBlending)
                break;
            ++actor->behaviorPhase;
        case 54:
            action = randomBelow(100);
            if (actor->targetDistance < 400.0f) {
                if (action >= 70) {
                    actor->queuedInput = 4;
                    actor->behaviorPhase = 10;
                } else {
                    actor->queuedInput = 0x20000;
                    actor->behaviorPhase = 10;
                }
            } else if (actor->targetDistance < 600.0f) {
                if (action >= 70) {
                    actor->queuedInput = 4;
                    actor->behaviorPhase = 10;
                } else {
                    actor->queuedInput = 0x20000;
                    actor->behaviorPhase = 10;
                }
            } else {
                if (action >= 90) {
                    cmd = 0x40000000;
                } else if (action >= 60) {
                    actor->queuedInput = 4;
                    actor->behaviorPhase = 10;
                } else {
                    startBossAction58(actor, &cmd);
                }
            }
            break;
        case 20:
            TRACK_DURING_MOVEMENT()
            break;
        case 30:
            DEFEND_DURING_MOVE(600.0f)
            break;
        case 35:
            actor->behaviorPhase = 0;
            cmd = actor->behaviorInput;
        }
    }
    return cmd;
}
