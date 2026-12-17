#include "combat_decisions.h"

#define EM00_TYPE47
#define AIM_RANGE 1500.0f
#define PROFILE em00Type47Tactics
unsigned fightEm00Type47(Actor *actor)
#include "guard_ranged.inl"
#undef EM00_TYPE47

#define AIM_RANGE 500.0f
#define PROFILE em00Type50Tactics
unsigned fightEm00Type50(Actor *actor)
#include "guard_ranged.inl"

#define AIM_RANGE 500.0f
#define PROFILE em00Type109Tactics
unsigned fightEm00Type109(Actor *actor)
#include "guard_ranged.inl"

#define EM05_TYPE58
#define PROFILE em05Type58Tactics
unsigned fightEm05Type58(Actor *actor)
#include "guard_ranged.inl"
#undef EM05_TYPE58

#define EM18_TYPE74
#define PROFILE em18Type74Tactics
unsigned fightEm18Type74(Actor *actor)
#include "guard_ranged.inl"
#undef EM18_TYPE74

unsigned fightEm11Type66(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    if (!canEngageTarget(actor)) {
        if (actor->flags9c)
            return cmd;
        if (actor->behaviorTimer-- < 0 && !(actor->combatFlags & InhibitPatrolAction)) {
            cmd = ButtonX;
            actor->behaviorPhase = 35;
            actor->attackVariant = 0;
            actor->behaviorTimer = 60;
        }
        return cmd;
    }
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase != 20 && actor->behaviorPhase != 30 &&
            actor->behaviorPhase > 5 && actor->targetDistance > 1500.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorFrame = 0;
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsGuard(actor, 1, 1500.0f);
            break;
        case 10:
            aligned = facingTarget(actor, 1.0471976f);
            if (!aligned) {
                actor->behaviorTimer = randomBelow(120) + 120;
                actor->behaviorPhase = 20;
                actor->behaviorInput = 0;
                break;
            }
            SELECT_MODE(em11Type66Tactics, 400.0f, 1500.0f);
            break;
        case 12:
            SELECT_MOVEMENT(em11Type66Tactics, 400.0f, 1500.0f, 30);
            break;
        case 13:
            if (actor->behaviorTimer-- > 0) {
                cmd = retreatFromTarget(actor);
            } else {
                FACE_OPPONENT();
                actor->behaviorPhase = 0;
            }
            break;
        case 40:
            action = selectRangeTactic(actor, &em11Type66Tactics.attack, 400.0f, 1500.0f);
            switch (action) {
            case 0: FACE_AND_PRESS(ButtonX, 90); break;
            case 1:
                actor->queuedInput = 2;
                actor->behaviorPhase = 35;
                actor->behaviorTimer = 90;
                FACE_OPPONENT();
                break;
            case 2: FACE_AND_PRESS(LeftTrigger | ButtonX, 90); break;
            case 3: FACE_AND_PRESS(ButtonX, 90); break;
            case 4:
                actor->behaviorPhase = 41;
                actor->behaviorTimer = 40;
                break;
            case 5: FACE_AND_PRESS(ButtonB, randomBelow(100)); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        case 41:
            if (actor->behaviorTimer-- > 0)
                cmd = Down;
            actor->queuedInput = 2;
            actor->behaviorPhase = 35;
            actor->behaviorTimer = 90;
            break;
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
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 1.0471976f);
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 35:
            actor->behaviorPhase = 10;
            break;
        default:
            actor->behaviorPhase = 10;
        }
    }
    return cmd;
}
