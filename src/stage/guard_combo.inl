// Each attack selects a variant in steps of 50.
{
#ifndef EM00_TYPE48
    int roll;
#endif
    int action, aligned;
    unsigned cmd = 0;
    if (!canEngageTarget(actor))
        return cmd;
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
#if defined(EM00_TYPE48) || defined(EM11_TYPE65)
        CHECK_AIM(1500.0f, 3);
#else
        CHECK_AIM(500.0f, 3);
#endif
        if (actor->behaviorPhase != 20 && actor->behaviorPhase != 30 &&
            actor->behaviorPhase > 5 && actor->targetDistance > 500.0f)
            actor->behaviorPhase = 0;
#if defined(EM00_TYPE48) || defined(EM18_TYPE75)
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
            aligned = facingTarget(actor, 1.0471976f);
            if (!aligned) {
                actor->behaviorTimer = randomBelow(120) + 120;
                actor->behaviorPhase = 20;
                actor->behaviorInput = 0;
                break;
            }
            SELECT_MODE(PROFILE, 400.0f, 500.0f);
            break;
        case 12:
#ifdef EM00_TYPE48
            SELECT_MOVEMENT(PROFILE, 400.0f, 500.0f, randomBelow(60) + 30);
#else
            SELECT_MOVEMENT(PROFILE, 400.0f, 500.0f, 30);
#endif
            break;
        case 40:
            action = selectRangeTactic(actor, &PROFILE.attack, 400.0f, 500.0f);
            switch (action) {
            case 0: FACE_AND_PRESS(ButtonX, 90); actor->attackVariant = 0; break;
            case 1: FACE_AND_PRESS(ButtonX, 90); actor->attackVariant = 50; break;
            case 2: FACE_AND_PRESS(ButtonX, 90); actor->attackVariant = 100; break;
            case 3: FACE_AND_PRESS(ButtonX, 90); actor->attackVariant = 150; break;
            case 4:
                actor->behaviorPhase = 41;
                actor->behaviorTimer = 40;
                break;
            case 5: FACE_AND_PRESS(ButtonB, randomBelow(100)); break;
            case 15: cmd = 0x40000000; break;
            case 16: actor->behaviorPhase = 12; break;
            case 17: actor->behaviorPhase = 10;
            }
            break;
        case 41:
            // Retail overwrites the backward input on the same frame.
            if (actor->behaviorTimer-- > 0)
                cmd = Down;
            cmd = ButtonX;
            actor->behaviorPhase = 35;
            actor->behaviorTimer = 90;
            actor->attackVariant = 150;
            break;
        case 20:
            if (actor->behaviorTimer-- > 0) {
#ifndef EM00_TYPE48
                if (actor->targetDistance < 140.0f) {
                    cmd = randomBelow(100) > 60 ? ButtonX : ButtonB;
                    actor->behaviorPhase = 35;
                    FACE_OPPONENT();
                    actor->behaviorTimer = randomBelow(100);
                } else
#endif
                {
                    cmd = 0;
                }
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 1.0471976f);
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 30:
            if (actor->behaviorTimer-- > 0) {
#ifdef EM00_TYPE48
                cmd = actor->behaviorInput;
                if ((cmd & Up) && actor->targetDistance < 170.0f)
                    actor->behaviorPhase = 10;
                if (actor->combatFlags & TargetVisible)
                    turnTowardTarget(actor);
#else
                if (actor->targetDistance < 140.0f) {
                    roll = randomBelow(100);
                    if (roll > 70)
                        cmd = Down;
                    else {
                        actor->behaviorPhase = 35;
                        FACE_OPPONENT();
                        actor->behaviorTimer = randomBelow(100);
                        cmd = randomBelow(100) > 40 ? ButtonX : ButtonB;
                    }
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
            break;
        default:
            actor->lighting.lightScale.y = FLOAT_COMPONENT(0.0f);
        }
#if !defined(EM00_TYPE48) && !defined(EM11_TYPE65) && !defined(EM18_TYPE75)
    } else {
        REPEAT_ATTACK_WHILE_BUSY()
#endif
    }
    return cmd;
}

#undef PROFILE
#undef PURSUIT_RANGE
