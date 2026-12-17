#include "boss_decisions.h"

unsigned fightBs00(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    BOSS_ENGAGEMENT();
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase <= 40 && actor->targetDistance > 1800.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 1, 1000.0f);
            break;
        case 10:
            COUNTER_INCOMING()
            TURN_BEFORE_CHOICE(aligned)
            if (defenderFlags & 0x800000) {
                START_SIDESTEP();
                break;
            }
            SELECT_MODE(bs00Tactics, 300.0f, 1800.0f);
            break;
        case 12:
            SELECT_MOVEMENT(bs00Tactics, 300.0f, 1800.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &bs00Tactics.attack, 300.0f, 1800.0f);
            switch (action) {
            case 0: startBossAttack(actor, &cmd); break;
            case 1: queueFacingAction57(actor, &cmd); break;
            case 2: queueFacingAction58(actor, &cmd); break;
            case 3: prepareFacingFollowup(actor, &cmd); break;
            case 4: startBossGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        BOSS_FOLLOWUP(4);
        case 20:
            TRACK_DURING_MOVEMENT()
            break;
        case 30:
            DEFEND_DURING_MOVE(300.0f)
            break;
        case 35:
            actor->behaviorPhase = 0;
            cmd = actor->behaviorInput;
        }
    }
    return cmd;
}

unsigned fightBs16(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    BOSS_ENGAGEMENT();
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase <= 40 && actor->targetDistance > 800.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 1, 250.0f);
            break;
        case 10:
            COUNTER_INCOMING()
            TURN_BEFORE_CHOICE(aligned)
            if (defenderFlags & 0x800000) {
                START_SIDESTEP();
                break;
            }
            SELECT_MODE(bs16Tactics, 300.0f, 800.0f);
            break;
        case 12:
            SELECT_MOVEMENT(bs16Tactics, 300.0f, 800.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &bs16Tactics.attack, 300.0f, 800.0f);
            switch (action) {
            case 0: startBossAttack(actor, &cmd); break;
            case 1: prepareFacingFollowup(actor, &cmd); break;
            case 2: chooseBs16Special(actor, &cmd); break;
            case 3: startBossGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        BOSS_FOLLOWUP(4);
        case 20:
            TRACK_DURING_MOVEMENT()
            break;
        case 30:
            DEFEND_DURING_MOVE(300.0f)
            break;
        case 35:
            actor->behaviorPhase = 0;
            cmd = actor->behaviorInput;
        }
    }
    return cmd;
}

unsigned fightBs17(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    BOSS_ENGAGEMENT();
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
            COUNTER_INCOMING()
            TURN_BEFORE_CHOICE(aligned)
            if (defenderFlags & 0x800000) {
                START_SIDESTEP();
                break;
            }
            SELECT_MODE(bs17Tactics, 350.0f, 800.0f);
            break;
        case 12:
            SELECT_MOVEMENT(bs17Tactics, 350.0f, 800.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &bs17Tactics.attack, 350.0f, 800.0f);
            switch (action) {
            case 0: startBossAttack(actor, &cmd); break;
            case 1: holdBossSpecial(actor, &cmd); break;
            case 2: prepareBs17Followup(actor, &cmd); break;
            case 3: startBossGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        BOSS_FOLLOWUP(2);
        case 45:
            if (actor->flags & 32)
                break;
            if (actor->flags & AnimationBlending)
                break;
            actor->behaviorPhase = 41;
            break;
        case 20:
            TRACK_DURING_MOVEMENT()
            break;
        case 30:
            DEFEND_DURING_MOVE(350.0f)
            break;
        case 35:
            actor->behaviorPhase = 0;
            cmd = actor->behaviorInput;
        }
    }
    return cmd;
}
