#include "boss_decisions.h"

unsigned fightBs22(Actor *actor)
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
            USE_TACTICS(bs22Tactics);
        }
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase < 40 && actor->targetDistance > 450.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 1, 300.0f);
            break;
        case 10:
            TURN_BEFORE_CHOICE(inFront)
            SIDESTEP_OR_WAIT()
            action = selectRangeTactic(actor, active.choice, 350.0f, 450.0f);
            actor->behaviorPhase = action ? 40 : 12;
            break;
        case 12:
            action = selectRangeTactic(actor, active.movement, 350.0f, 450.0f);
            startEnemyTactic(actor, action, 30);
            break;
        case 13:
            BOSS_RETREAT()
            break;
        case 40:
            action = selectRangeTactic(actor, active.attack, 350.0f, 450.0f);
            switch (action) {
            case 0:
                rollBs22Attack(actor, &cmd);
                if ((defenderFlags & 0x100) && actor->playerDistance[0] < 200.0f) {
                    odds = randomBelow(100);
                    if (odds < 15)
                        startBossAction58(actor, &cmd);
                }
                break;
            case 1:
                rollBs22BackAttack(actor, &cmd);
                if ((defenderFlags & 0x100) && actor->playerDistance[0] < 200.0f) {
                    odds = randomBelow(100);
                    if (odds < 30)
                        rollBs22Attack(actor, &cmd);
                }
                break;
            case 2: startBossAction59(actor, &cmd); break;
            case 3: setupBossAction20(actor, &cmd); break;
            case 4: startBossAction58(actor, &cmd); break;
            case 5: startBossGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        BOSS_FOLLOWUP(4);
        case 20:
            TRACK_DURING_MOVEMENT()
            break;
        case 30:
            EVADE_DURING_MOVE(350.0f)
            break;
        case 35:
            actor->behaviorPhase = 0;
            cmd = actor->behaviorInput;
        }
    }
    return cmd;
}
