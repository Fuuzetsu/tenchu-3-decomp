#include "boss_decisions.h"

unsigned fightBs13(Actor *actor)
{
    int action, aligned;
    float heightDelta;
    unsigned cmd = 0;
    unsigned defenderFlags;
    if (!canEngageTarget(actor))
        return cmd;
    defenderFlags = actorState(actor->enemyTarget);
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        if (actor->combatFlags & TargetVisible) {
            turnTowardTarget(actor);
        } else {
            if (actor->combatFlags & HasSearchPoint) {
                actor->behaviorPhase = 50;
                actor->combatFlags &= ~HasSearchPoint;
            } else {
                actor->behaviorPhase = 0;
            }
            actor->alertState = 2;
            actor->behaviorTimer = 0;
            playActorVoice(actor, 2);
            return cmd;
        }
        if (actor->behaviorPhase > 5 && actor->targetDistance > 320.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorFrame = 0;
            ++actor->behaviorPhase;
        case 1:
            heightDelta = actor->enemyTarget->position.y - actor->position.y;
            if ((actor->combatFlags & TargetVisible) && actor->targetDistance < 210.0f) {
                actor->behaviorPhase = 10;
                break;
            }
            if (heightDelta > -350.0f || (defenderFlags & 0x200))
                cmd = Up;
            else
                playActorVoice(actor, 5);
            if (actor->flags & MovementBlocked) {
                if (actor->blockedFrames++ > 30) {
                    actor->blockedFrames = 0;
                    if (actor->combatFlags & InhibitAutoJump) {
                        START_SIDESTEP();
                        return actor->behaviorInput;
                    }
                    if (heightDelta <= -80.0f && !(defenderFlags & 0x200)) {
                        actor->combatFlags |= TargetVisible;
                        cmd |= ButtonA;
                    }
                }
            } else {
                actor->blockedFrames = 0;
            }
            break;
        case 10:
            aligned = facingTarget(actor, 1.0471976f);
            if (!aligned) {
                actor->behaviorTimer = randomBelow(100) + 20;
                actor->behaviorPhase = 20;
            }
            SELECT_MODE(bs13Tactics, 220.0f, 320.0f);
            break;
        case 12:
            SELECT_MOVEMENT(bs13Tactics, 220.0f, 320.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &bs13Tactics.attack, 220.0f, 320.0f);
            switch (action) {
            case 0: startBossAttackVariantZero(actor, &cmd); break;
            case 1: startBs13Action57(actor, &cmd); break;
            case 2: prepareBossSidestep(actor, &cmd); break;
            case 3: prepareBossBackstep(actor, &cmd); break;
            case 4: pressFacingGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
#include "boss_step_attack.inl"
        }
    }
    return cmd;
}
