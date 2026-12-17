#include "boss_decisions.h"

// BS10 checks aim on a fixed 60-frame interval and bypasses the
// engagement slot check used by most other bosses.
unsigned fightBs10(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    CHECK_BOSS_TARGET()
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        cmd = respondToTargetAim(actor, 500.0f, 60, 3);
        if (cmd)
            return 0;
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase <= 40 && actor->targetDistance > 450.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorFrame = 0;
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 0, 450.0f);
            break;
        case 10:
            WAIT_FOR_FACING()
            SELECT_MODE(bs10Tactics, 350.0f, 450.0f);
            break;
        case 12:
            SELECT_MOVEMENT(bs10Tactics, 350.0f, 450.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &bs10Tactics.attack, 350.0f, 450.0f);
            switch (action) {
            case 0: FACE_AND_PRESS(ButtonX, 90); break;
            case 1: FACE_AND_PRESS(ButtonX, 90); break;
            case 2: actor->behaviorPhase = 41; break;
            case 3:
                actor->queuedInput = 0x20000;
                actor->behaviorPhase = 41;
                break;
            case 4:
                cmd = LeftTrigger | ButtonX;
                actor->behaviorPhase = 35;
                FACE_OPPONENT();
                break;
            case 5: FACE_AND_PRESS(ButtonB, randomBelow(100)); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        DELAYED_FOLLOWUP();
        TURN_OR_BACKSTEP();
        case 35:
            actor->behaviorPhase = 10;
        }
    }
    return cmd;
}
