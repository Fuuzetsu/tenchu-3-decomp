// All except type 74 can still attack when denied a nearby slot.
// Phase 13 retreats before another attempt to close the distance.
{
    int action;
#ifdef EM05_TYPE58
    float difference;
#endif
    int aligned;
    unsigned cmd = 0;
    if (!canEngageTarget(actor)) {
#ifndef EM18_TYPE74
        if (actor->flags9c)
            return cmd;
        if (actor->behaviorTimer-- < 0 && !(actor->combatFlags & InhibitPatrolAction)) {
            cmd = ButtonX;
            actor->behaviorPhase = 35;
            actor->attackVariant = 0;
            actor->behaviorTimer = 60;
        }
#endif
        return cmd;
    }
    if (!(actor->combatFlags & InhibitPatrolAction)) {
#ifdef EM00_TYPE47
        CHECK_RETREAT();
#endif
#ifdef AIM_RANGE
        if (actor->behaviorPhase != 13) {
            CHECK_AIM(AIM_RANGE, 3);
        }
        if (actor->behaviorPhase != 20 && actor->behaviorPhase != 30 &&
            actor->behaviorPhase > 5 && actor->targetDistance > 1500.0f && actor->behaviorPhase != 41)
            actor->behaviorPhase = 0;
#else
        if (actor->behaviorPhase != 13) {
            if (actor->combatFlags & TargetVisible) {
                turnTowardTarget(actor);
            } else {
                actor->behaviorPhase = 0;
                actor->alertState = 2;
                actor->behaviorTimer = 0;
                playActorVoice(actor, 2);
                return cmd;
            }
#ifdef EM18_TYPE74
            if (actor->behaviorPhase != 20 && actor->behaviorPhase != 30 &&
                actor->behaviorPhase > 5 && actor->targetDistance > 1500.0f)
                actor->behaviorPhase = 0;
#else
            if (actor->behaviorPhase > 5 && actor->targetDistance > 1500.0f)
                actor->behaviorPhase = 0;
#endif
        }
#ifdef EM05_TYPE58
        difference = actor->enemyTarget->position.y - actor->position.y;
#endif
#endif
        switch (actor->behaviorPhase) {
        case 2:
            if (actor->behaviorTimer-- > 0)
                break;
        case 0:
            actor->behaviorPhase = 0;
            actor->behaviorFrame = 0;
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsGuard(actor, 1, 1500.0f);
            break;
        case 10:
#ifdef AIM_RANGE
            WAIT_FOR_FACING()
#else
            aligned = facingTarget(actor, 1.0471976f);
            if (!aligned) {
                actor->behaviorTimer = randomBelow(100) + 20;
                actor->behaviorPhase = 20;
            }
#endif
            SELECT_MODE(PROFILE, 400.0f, 1500.0f);
            break;
        case 12:
            SELECT_MOVEMENT(PROFILE, 400.0f, 1500.0f, 60);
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
            action = selectRangeTactic(actor, &PROFILE.attack, 400.0f, 1500.0f);
            switch (action) {
            case 0:
                cmd = ButtonX;
                actor->behaviorPhase = 35;
                actor->behaviorTimer = 60;
                actor->attackVariant = 0;
                break;
            case 1:
                cmd = ButtonX;
                actor->behaviorPhase = 35;
                actor->behaviorTimer = 60;
                actor->attackVariant = 50;
                break;
            case 2:
                cmd = ButtonX;
                actor->behaviorPhase = 35;
                actor->behaviorTimer = 60;
                actor->attackVariant = 100;
                break;
            case 3: actor->behaviorPhase = 41; break;
            case 4:
                cmd = ButtonB;
                actor->behaviorPhase = 35;
                actor->behaviorTimer = 60;
                actor->behaviorTimer = randomBelow(100);
                FACE_OPPONENT();
                break;
            case 15: cmd = 0x40000000; break;
            case 16: actor->behaviorPhase = 12; break;
            case 17: actor->behaviorPhase = 10;
            }
            break;
        case 41:
            if (actor->flags & 32)
                break;
            FACE_OPPONENT();
            cmd = ButtonX;
            actor->behaviorPhase = 35;
            actor->behaviorTimer = 60;
            actor->attackVariant = 50;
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
#ifdef EM00_TYPE47
                if (actor->combatFlags & TargetVisible)
                    turnTowardTarget(actor);
                cmd = actor->behaviorInput;
#else
                if (actor->targetDistance < 140.0f) {
                    cmd = ButtonB;
                    actor->behaviorPhase = 35;
                    FACE_OPPONENT();
                    actor->behaviorTimer = randomBelow(30);
                } else {
                    cmd = actor->behaviorInput;
                }
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 1.0471976f);
#endif
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 35:
            actor->behaviorPhase = 10;
        }
#if !defined(EM00_TYPE47) && !defined(EM05_TYPE58)
    } else {
        REPEAT_ATTACK_WHILE_BUSY()
#endif
    }
    return cmd;
}

#undef PROFILE
#undef AIM_RANGE
