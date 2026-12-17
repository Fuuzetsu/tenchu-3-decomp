#include "boss_decisions.h"

unsigned fightBs03(Actor *actor)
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
        switch (actor->enemyTarget->type->character) {
        case 0:
            USE_TACTICS(bs03Tactics1);
            break;
        case 1: case 2:
            USE_TACTICS(bs03Tactics2);
        }
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase < 40 && actor->targetDistance > 1800.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 1, 800.0f);
            break;
        case 10:
            TURN_BEFORE_CHOICE(inFront)
            SIDESTEP_OR_WAIT()
            action = selectRangeTactic(actor, active.choice, 360.0f, 1800.0f);
            actor->behaviorPhase = action ? 40 : 12;
            break;
        case 12:
            action = selectRangeTactic(actor, active.movement, 360.0f, 1800.0f);
            startEnemyTactic(actor, action, 30);
            SELECT_DISTANCE_ACTION()
            break;
        case 40:
            action = selectRangeTactic(actor, active.attack, 360.0f, 1800.0f);
            switch (action) {
            case 0: startBossAttack(actor, &cmd); break;
            case 1: startFacingSpecial(actor, &cmd); break;
            case 2: startBossAction57(actor, &cmd); break;
            case 3: startBossAction59(actor, &cmd); break;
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
            DEFEND_DURING_MOVE(360.0f)
            break;
        case 35:
            actor->behaviorPhase = 0;
            cmd = actor->behaviorInput;
        }
    }
    return cmd;
}
