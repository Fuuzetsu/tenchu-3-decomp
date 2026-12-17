{
    int action, aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    if (!canEngageTarget(actor))
        return cmd;
    defenderFlags = actorState(actor->enemyTarget);
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase > 5 && actor->behaviorPhase != 30 && actor->targetDistance > 600.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorFrame = 0;
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsGuard(actor, 1, 400.0f);
            break;
        case 10:
            aligned = facingTarget(actor, 1.0471976f);
            if (!aligned) {
                actor->behaviorTimer = randomBelow(100) + 20;
                actor->behaviorPhase = 20;
                actor->behaviorInput = 0;
            }
            SELECT_MODE(PROFILE, 380.0f, 600.0f);
            break;
        case 12:
            SELECT_MOVEMENT(PROFILE, 380.0f, 600.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &PROFILE.attack, 380.0f, 600.0f);
            if (defenderFlags == 0x400) {
                actor->behaviorPhase = 12;
                return 0;
            }
            switch (action) {
            case 0:
                cmd = ButtonX;
                actor->behaviorPhase = 35;
                FACE_OPPONENT();
                break;
            case 1:
                actor->behaviorPhase = 42;
                actor->behaviorTimer = 0;
                break;
            case 2:
                actor->behaviorPhase = 41;
                actor->behaviorTimer = 60;
                break;
            ATTACK_ALTERNATIVES();
            }
            break;
        case 41:
            // Retreat only if the timer was zero before this tick.
            if (!actor->behaviorTimer--) {
#ifdef EM07
                turnAwayFromTarget(actor);
                cmd = Up;
                if (actor->flags & MovementBlocked) {
                    if (actor->blockedFrames++ > 5) {
                        actor->blockedFrames = 0;
                        cmd |= randomInt() & 1 ? Right : Left;
                    }
                } else {
                    actor->blockedFrames = 0;
                }
#else
                cmd = retreatFromTarget(actor);
#endif
            } else {
                ++actor->behaviorPhase;
            }
            break;
        case 42:
            if (actor->targetDistance < 200.0f) {
                if (randomBelow(100) > 70) {
                    actor->behaviorPhase = 41;
                    actor->behaviorTimer = 60;
                    break;
                }
                cmd = ButtonX;
                actor->behaviorPhase = 35;
                FACE_OPPONENT();
                break;
            }
            ++actor->behaviorPhase;
            break;
        case 43:
            cmd = LeftTrigger | ButtonX;
            actor->behaviorPhase = 35;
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
#undef PROFILE
