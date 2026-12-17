#include "boss_decisions.h"

unsigned fightBs11(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    BOSS_ENGAGEMENT();
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase < 40 && actor->targetDistance > 2000.0f)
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
            SELECT_MODE(bs11Tactics, 600.0f, 2000.0f);
            break;
        case 12:
            SELECT_MOVEMENT(bs11Tactics, 600.0f, 2000.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &bs11Tactics.attack, 600.0f, 2000.0f);
            switch (action) {
            case 0: startBossAttack(actor, &cmd); break;
            case 1: startFacingSpecial(actor, &cmd); break;
            case 2: startBossAction58(actor, &cmd); break;
            case 3: beginBossFollowup(actor, &cmd); break;
            case 4: startBossGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        BOSS_FOLLOWUP(4);
        case 20:
            if (actor->behaviorTimer-- > 0) {
                cmd = 0;
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 1.0471976f);
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 30:
            if (actor->behaviorTimer-- > 0) {
                cmd = actor->behaviorInput;
                if ((cmd & Up) && actor->targetDistance < 170.0f)
                    actor->behaviorPhase = 10;
                if (actor->combatFlags & TargetVisible)
                    turnTowardTarget(actor);
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 35:
            actor->behaviorPhase = 0;
            cmd = actor->behaviorInput;
        }
    }
    return cmd;
}
