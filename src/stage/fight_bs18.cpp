#include "boss_decisions.h"

unsigned fightBs18(Actor *actor)
{
    float delta;
    float heading, range;
    int action;
    float heightDelta;
    int aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    Vec4 points[2] = {{16504, -490, -3564}, {15690, -490, -3606}};
    BOSS_ENGAGEMENT();
    if (!(actor->combatFlags & InhibitPatrolAction)) {
#define RETREAT_TIME 70
#include "boss_stage3.inl"
        if (actor->behaviorPhase > 5 && actor->targetDistance > 600.0f)
            actor->behaviorPhase = 0;
    decide:
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorFrame = 0;
            ++actor->behaviorPhase;
        case 1:
            heightDelta = actor->enemyTarget->position.y - actor->position.y;
            if ((actor->combatFlags & TargetVisible) && actor->targetDistance < 340.0f) {
                actor->blockedFrames = 0;
                actor->behaviorPhase = 10;
                break;
            }
            turnTowardTarget(actor);
            cmd = Up;
            if (actor->flags & MovementBlocked) {
                if (actor->blockedFrames++ > 15) {
                    actor->blockedFrames = 0;
                    if (heightDelta <= -90.0f && !(defenderFlags & 0x200)) {
                        actor->combatFlags |= TargetVisible;
                        cmd |= ButtonA;
                    } else {
                        actor->combatFlags |= TargetVisible;
                        actor->queuedInput = randomInt() & 1 ? 0x80000 : 0x40000;
                    }
                }
            } else {
                actor->blockedFrames = 0;
            }
            break;
        case 2:
            range = absoluteValue(distanceXZ(&points[actor->attackVariant], &actor->position));
            if (range <= 100.0f || --actor->behaviorTimer < 0) {
                actor->behaviorTimer = 40;
                actor->behaviorPhase = 20;
                actor->behaviorInput = 0;
            } else {
                if (actor->advanceToPoint)
                    cmd = Up;
                else
                    actor->queuedInput = 0x20000;
            }
            break;
        case 10:
            TURN_BEFORE_CHOICE(aligned)
            SIDESTEP_OR_WAIT()
            SELECT_MODE(bs18Tactics, 350.0f, 600.0f);
            break;
        case 12:
            SELECT_MOVEMENT(bs18Tactics, 350.0f, 600.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &bs18Tactics.attack, 350.0f, 600.0f);
            switch (action) {
            case 0: startBossAttack(actor, &cmd); break;
            case 1: prepareAction59Followup(actor, &cmd); break;
            case 2: startFacingSpecial(actor, &cmd); break;
            case 3: skipBossAttack(actor, &cmd); break;
            case 4: startFacingAction58(actor, &cmd); break;
            case 5: pressFacingGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        BOSS_FOLLOWUP(4);
        case 20:
            if (actor->behaviorTimer-- > 0) {
                cmd = actor->behaviorInput;
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 1.0471976f);
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 30:
            turnTowardTarget(actor);
            if (actor->behaviorTimer-- > 0) {
                cmd = actor->behaviorInput;
                if (actor->targetDistance < 350.0f && targetAttackMask(actor)) {
                    cmd = ButtonB;
                    break;
                }
            } else {
                actor->behaviorPhase = 0;
            }
            break;
        case 35:
            actor->behaviorPhase = 10;
        }
    }
    return cmd;
}
