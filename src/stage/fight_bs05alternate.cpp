#include "boss_decisions.h"

unsigned fightBs05Alternate(Actor *actor)
{
    int action, inFront;
    BossTacticTables active;
    active.choice = 0;
    active.movement = 0;
    active.attack = 0;
    unsigned cmd = 0;
    unsigned defenderFlags;
    BOSS_ENGAGEMENT();
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        if (!(gameFlags & SplitScreen)) {
            USE_TACTICS(bs05AlternateTactics1);
        } else {
            USE_TACTICS(bs05AlternateTactics2);
        }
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
            TURN_BEFORE_CHOICE(inFront)
            SIDESTEP_OR_WAIT()
            action = selectRangeTactic(actor, active.choice, 350.0f, 600.0f);
            actor->behaviorPhase = action ? 40 : 12;
            break;
        case 12:
            action = selectRangeTactic(actor, active.movement, 350.0f, 600.0f);
            startEnemyTactic(actor, action, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, active.attack, 350.0f, 600.0f);
            switch (action) {
            case 0: startBossAttack(actor, &cmd); break;
            case 1: prepareFacingFollowup(actor, &cmd); break;
            case 2: prepareBossAction19(actor, &cmd); break;
            case 3: prepareBs01Action20(actor, &cmd); break;
            case 4: prepareBossAction20(actor, &cmd); break;
            case 5: startBossAction58(actor, &cmd); break;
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
                startBossAttack(actor, &cmd);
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
