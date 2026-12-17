#include "boss_decisions.h"

unsigned fightBs21(Actor *actor)
{
    int odds, action, inFront;
    BossTacticTables active;
    active.choice = 0;
    active.movement = 0;
    active.attack = 0;
    unsigned cmd = 0;
    unsigned defenderFlags;
    BOSS_ENGAGEMENT();
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        // All target characters use the same profile here.
        switch (actor->enemyTarget->type->character) {
        case 0:
        default:
            USE_TACTICS(bs21Tactics);
        }
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase < 40 && actor->targetDistance > 450.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 1, 380.0f);
            break;
        case 10:
            TURN_BEFORE_CHOICE(inFront)
            SIDESTEP_OR_WAIT()
            action = selectRangeTactic(actor, active.choice, 300.0f, 450.0f);
            actor->behaviorPhase = action ? 40 : 12;
            break;
        case 12:
            action = selectRangeTactic(actor, active.movement, 300.0f, 450.0f);
            startEnemyTactic(actor, action, 30);
            break;
        case 13:
            BOSS_RETREAT()
            break;
        case 40:
            action = selectRangeTactic(actor, active.attack, 300.0f, 450.0f);
            switch (action) {
            case 0: rollBs21Attack(actor, &cmd); break;
            case 1: startBossAction58(actor, &cmd); break;
            case 2: startBossAction59(actor, &cmd); break;
            case 3: setupBossAction20(actor, &cmd); break;
            case 4: setupBossAction19(actor, &cmd); break;
            case 5: startBossAction59(actor, &cmd); break;
            case 6: queueBs21Action57(actor, &cmd); break;
            case 7: startBossGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        BOSS_FOLLOWUP(4);
        case 51:
            if (actor->flags & 32)
                break;
            ++actor->behaviorPhase;
        case 52:
            if (actor->flags & AnimationBlending)
                break;
            FACE_OPPONENT();
            odds = randomBelow(100);
            if (odds < 60) {
                actor->queuedInput = 2;
            } else {
                cmd = ButtonB;
                actor->behaviorInput = cmd;
            }
            actor->behaviorPhase = 10;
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
