#include "boss_decisions.h"

unsigned fightBs08(Actor *actor)
{
    float delta;
    float heading, range;
    int action;
    float heightDelta;
    int aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    Vec4 points[2] = {{15523, -490, -3107}, {15074, -490, -2312}};
    CHECK_BOSS_TARGET()
    if (!canEngageTarget(actor))
        return cmd;
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        if (actor->enemyId == 17 && actor->health < actor->maxHealth * 0.6f)
            return LeftTrigger | ButtonX;
#define RETREAT_TIME 50
#include "boss_stage3.inl"
        if (actor->behaviorPhase > 5 && actor->targetDistance > 1400.0f)
            actor->behaviorPhase = 0;
        if (actor->behaviorPhase >= 1 && (actor->combatFlags & PlayerContact)) {
            actor->behaviorPhase = 35;
            cmd = randomBelow(100) > 80 ? ButtonX : ButtonB;
        }
    decide:
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorFrame = 0;
            discardItem(ItemCodeBase + 11, &actor->bag);
            discardItem(ItemCodeBase + 9, &actor->bag);
            ++actor->behaviorPhase;
            break;
        case 1:
            heightDelta = actor->enemyTarget->position.y - actor->position.y;
            if ((actor->combatFlags & TargetVisible) && actor->targetDistance < 600.0f) {
                actor->blockedFrames = 0;
                actor->behaviorPhase = 10;
                break;
            }
            turnTowardTarget(actor);
            cmd = Up;
            if (actor->flags & MovementBlocked) {
                if (actor->blockedFrames++ > 15) {
                    actor->blockedFrames = 0;
                    if (heightDelta < -290.0f && !(defenderFlags & 0x200)) {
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
                actor->behaviorTimer = 60;
                actor->behaviorPhase = 20;
            } else {
                if (actor->advanceToPoint)
                    cmd = Up;
                else
                    cmd = Down;
            }
            break;
        case 10:
            TURN_BEFORE_CHOICE(aligned)
            SIDESTEP_OR_WAIT()
            if (actor->enemyId != 17)
                action = selectRangeTactic(actor, &bs08Tactics2.choice, 350.0f, 1400.0f);
            else
                action = selectRangeTactic(actor, &bs08Tactics1.choice, 350.0f, 1400.0f);
            actor->behaviorPhase = action ? 40 : 12;
            break;
        case 12:
            if (actor->enemyId != 17)
                action = selectRangeTactic(actor, &bs08Tactics2.movement, 350.0f, 1400.0f);
            else
                action = selectRangeTactic(actor, &bs08Tactics1.movement, 350.0f, 1400.0f);
            startEnemyTactic(actor, action, 30);
            break;
        case 40:
            if (actor->enemyId != 17)
                action = selectRangeTactic(actor, &bs08Tactics2.attack, 350.0f, 1400.0f);
            else
                action = selectRangeTactic(actor, &bs08Tactics1.attack, 350.0f, 1400.0f);
            switch (action) {
            case 0: queueFacingAction58(actor, &cmd); break;
            case 1: prepareAction59Followup(actor, &cmd); break;
            case 2: useBs08Item(actor, &cmd); break;
            case 3: startFacingSpecial(actor, &cmd); break;
            case 4: startBossAttack(actor, &cmd); break;
            case 5: pressFacingGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        BOSS_FOLLOWUP(4);
        case 20:
            if (actor->behaviorTimer-- > 0) {
                if (actor->targetDistance < 160.0f) {
                    actor->behaviorPhase = 35;
                    turnTowardTarget(actor);
                    cmd = randomBelow(100) > 90 ? ButtonX : ButtonB;
                    break;
                }
                cmd = 0;
                COUNTER_INCOMING()
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 30:
            if (actor->behaviorTimer-- > 0) {
                if (actor->targetDistance < 160.0f) {
                    if (randomBelow(100) < 80)
                        cmd = ButtonB;
                    else
                        cmd = Down;
                } else if (actor->targetDistance < 250.0f) {
                    cmd = Down;
                } else {
                    cmd = actor->behaviorInput;
                }
                if (targetAttackMask(actor)) {
                    if (randomBelow(100) < 70)
                        cmd = ButtonB;
                    else
                        actor->queuedInput = 0x20000;
                    break;
                }
                approachEnemyHeading(actor, 1.0471976f);
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 35:
            actor->behaviorPhase = 10;
            break;
        default:
            actor->lighting.lightScale.y = FLOAT_COMPONENT(0.0f);
        }
    }
    return cmd;
}
