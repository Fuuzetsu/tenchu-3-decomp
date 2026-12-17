#include "boss_decisions.h"

unsigned fightBs19(Actor *actor)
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
            cmd = pursueAsBoss(actor, 1, 400.0f);
            break;
        case 10:
            COUNTER_INCOMING()
            TURN_BEFORE_CHOICE(aligned)
            SIDESTEP_OR_WAIT()
            SELECT_MODE(bs19Tactics, 300.0f, 600.0f);
            break;
        case 12:
            SELECT_MOVEMENT(bs19Tactics, 300.0f, 600.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &bs19Tactics.attack, 300.0f, 600.0f);
            switch (action) {
            case 0: startBossAttackVariantZero(actor, &cmd); break;
            case 1: startBossAction58(actor, &cmd); break;
            case 2: prepareBossSidestep(actor, &cmd); break;
            case 3: prepareBossBackstep(actor, &cmd); break;
            case 4: startBs19Special(actor, &cmd); break;
            case 5: startBossAction57(actor, &cmd); break;
            case 6: pressFacingGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
#include "boss_step_attack.inl"
        }
    }
    return cmd;
}
