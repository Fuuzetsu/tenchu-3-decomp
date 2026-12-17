{
#ifdef FIRST_CUTOFF
    int roll;
#endif
    int action, aligned;
    unsigned cmd = 0;
    if (!canEngageTarget(actor))
        return cmd;
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(AIM_RANGE, 3);
#if !defined(EM00_VARIANT) && !defined(EM05_TYPE57)
        if (actor->behaviorPhase != 20 && actor->behaviorPhase != 30 &&
            actor->behaviorPhase > 5 && actor->targetDistance > FAR_RANGE && actor->behaviorPhase != 41)
            actor->behaviorPhase = 0;
#else
        if (actor->behaviorPhase > 5 && actor->targetDistance > FAR_RANGE && actor->behaviorPhase != 41)
            actor->behaviorPhase = 0;
#endif
#ifdef EM00_SENTRY
        CHECK_RETREAT();
#endif
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorFrame = 0;
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsGuard(actor, 1, PURSUIT_RANGE);
            break;
        case 10:
#if !defined(EM05_TYPE57) && !defined(SELECT_WHILE_TURNING)
            WAIT_FOR_FACING()
#else
            aligned = facingTarget(actor, 1.0471976f);
            if (!aligned) {
                actor->behaviorTimer = randomBelow(100) + 20;
                actor->behaviorPhase = 20;
            }
#endif
            SELECT_MODE(PROFILE, NEAR_RANGE, FAR_RANGE);
            break;
        case 12:
#ifdef EM00_SENTRY
            SELECT_MOVEMENT(PROFILE, NEAR_RANGE, FAR_RANGE, randomBelow(60) + 30);
#else
            SELECT_MOVEMENT(PROFILE, NEAR_RANGE, FAR_RANGE, 30);
#endif
            break;
        case 40:
            action = selectRangeTactic(actor, &PROFILE.attack, NEAR_RANGE, FAR_RANGE);
            switch (action) {
#ifdef FIRST_CUTOFF
            case 0: case 1:
                FACE_AND_PRESS(ButtonX, 90);
                roll = randomBelow(100);
                actor->attackVariant = 0;
                if (roll < FIRST_CUTOFF)
                    actor->attackVariant = 1;
                else if (roll < SECOND_CUTOFF)
                    actor->attackVariant = 2;
                break;
#else
            case 0: FACE_AND_PRESS(ButtonX, 90); break;
            case 1: FACE_AND_PRESS(ButtonX, 90); break;
#endif
            case 2: actor->behaviorPhase = 41; break;
            case 3:
                actor->queuedInput = 0x20000;
                actor->behaviorPhase = 41;
                break;
            case 4: FACE_AND_PRESS(ButtonB, randomBelow(100)); break;
            case 15: cmd = 0x40000000; break;
            case 16: actor->behaviorPhase = 12; break;
            case 17: actor->behaviorPhase = 10;
            }
            break;
#ifdef EM00_VARIANT
        case 41:
            if (actor->flags & 32)
                break;
            FACE_OPPONENT();
            actor->queuedInput = 4;
            actor->behaviorPhase = 10;
            break;
#else
        DELAYED_FOLLOWUP();
#endif
        case 20:
            if (actor->behaviorTimer-- > 0) {
#ifdef CLOSE_BACKSTEP
                BACKSTEP_IF_CLOSE();
#elif defined(EM05_TYPE57)
                cmd = actor->behaviorInput;
#else
                cmd = 0;
#endif
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 1.0471976f);
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 30:
            if (actor->behaviorTimer-- > 0) {
#ifdef CLOSE_BACKSTEP
                BACKSTEP_IF_CLOSE();
#else
                cmd = actor->behaviorInput;
#ifndef EM05_TYPE57
                if ((cmd & Up) && actor->targetDistance < 170.0f)
                    actor->behaviorPhase = 10;
#endif
#endif
                if (actor->combatFlags & TargetVisible)
#ifdef EM05_TYPE57
                    approachEnemyHeading(actor, 1.0471976f);
#else
                    turnTowardTarget(actor);
#endif
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 35:
            actor->behaviorPhase = 10;
        }
#ifdef REPEAT_WHILE_BUSY
    } else {
        REPEAT_ATTACK_WHILE_BUSY()
#endif
    }
    return cmd;
}

#undef PROFILE
#undef AIM_RANGE
#undef FAR_RANGE
#undef NEAR_RANGE
#undef PURSUIT_RANGE
#undef FIRST_CUTOFF
#undef SECOND_CUTOFF
