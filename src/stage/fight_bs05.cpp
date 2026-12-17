#include "boss_decisions.h"

unsigned fightBs05(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    BOSS_ENGAGEMENT();
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase <= 40 && actor->targetDistance > 600.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 1, 300.0f);
            break;
        case 10:
            COUNTER_INCOMING()
            TURN_BEFORE_CHOICE(aligned)
            SIDESTEP_OR_WAIT()
            SELECT_MODE(bs05Tactics, 350.0f, 600.0f);
            break;
        case 12:
            SELECT_MOVEMENT(bs05Tactics, 350.0f, 600.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &bs05Tactics.attack, 350.0f, 600.0f);
            switch (action) {
            case 0: startBossAttack(actor, &cmd); break;
            case 1: prepareFacingFollowup(actor, &cmd); break;
            case 2: prepareBossAction19(actor, &cmd); break;
            case 3: startBossAction58(actor, &cmd); break;
            case 4: prepareBossAction20(actor, &cmd); break;
            case 5: startBossSpecial(actor, &cmd); break;
            case 6: startBossGrab(actor, &cmd); break;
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
            startBossAttack(actor, &cmd);
            break;
        case 50:
            if (actor->flags & 32)
                break;
            ++actor->behaviorPhase;
        case 51:
            if (actor->flags & AnimationBlending)
                break;
            FACE_OPPONENT();
            if (randomBelow(100) > 75) {
                actor->queuedInput = 2;
                actor->behaviorPhase = 35;
            } else {
                startBossAction58(actor, &cmd);
            }
            break;
        case 20:
            TRACK_DURING_MOVEMENT()
            break;
        case 30:
            turnTowardTarget(actor);
            if (actor->behaviorTimer-- > 0)
                cmd = actor->behaviorInput;
            else
                actor->behaviorPhase = 0;
            break;
        case 35:
            actor->behaviorPhase = 0;
            cmd = actor->behaviorInput;
        }
    }
    return cmd;
}
