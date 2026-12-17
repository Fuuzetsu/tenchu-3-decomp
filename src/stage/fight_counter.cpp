#include "combat_decisions.h"

#define EM07
#define PROFILE em07Tactics
unsigned fightEm07(Actor *actor)
#include "guard_counter.inl"
#undef EM07

#define PROFILE em17Tactics
unsigned fightEm17(Actor *actor)
#include "guard_counter.inl"

unsigned fightEm06(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    if (!canEngageTarget(actor))
        return cmd;
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase > 5 && actor->targetDistance > 450.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorFrame = 0;
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsGuard(actor, 0, 340.0f);
            break;
        case 10:
            aligned = facingTarget(actor, 1.0471976f);
            if (!aligned) {
                actor->behaviorTimer = randomBelow(100) + 20;
                actor->behaviorPhase = 20;
                actor->behaviorInput = 0;
            }
            SELECT_MODE(em06Tactics, 360.0f, 450.0f);
            break;
        case 12:
            SELECT_MOVEMENT(em06Tactics, 360.0f, 450.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &em06Tactics.attack, 360.0f, 450.0f);
            switch (action) {
            case 0:
                cmd = ButtonX;
                actor->behaviorPhase = 12;
                FACE_OPPONENT();
                break;
            case 1:
                actor->behaviorPhase = 41;
                actor->behaviorTimer = 0;
                break;
            case 2:
                actor->behaviorPhase = 45;
                actor->behaviorTimer = 0;
                break;
            case 3:
                cmd = LeftTrigger | ButtonX;
                actor->behaviorPhase = 12;
                FACE_OPPONENT();
                break;
            ATTACK_ALTERNATIVES();
            }
            break;
        case 41:
            if (actor->behaviorTimer++ < 60)
                cmd = retreatFromTarget(actor);
            else
                actor->behaviorPhase = 45;
            break;
        case 42:
            actor->behaviorInput = randomInt() & 1 ? BlackButton | Left : BlackButton | Right;
            ++actor->behaviorPhase;
            break;
        case 43:
            cmd = actor->behaviorInput;
            if (actor->behaviorTimer++ > 60)
                actor->behaviorPhase = 45;
            break;
        case 45:
            cmd = ButtonX;
            actor->behaviorPhase = 35;
            FACE_OPPONENT();
            break;
        case 20:
            if (actor->behaviorTimer-- > 0) {
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 1.0471976f);
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 30:
            if (actor->behaviorTimer-- > 0) {
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 1.0471976f);
                cmd = actor->behaviorInput;
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 35:
            actor->behaviorPhase = 10;
        }
    }
    return cmd;
}
