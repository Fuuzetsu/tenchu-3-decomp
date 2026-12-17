{
    int action, aligned;
    unsigned cmd = 0;
    if (!canEngageTarget(actor))
        return cmd;
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        cmd = respondToTargetAim(actor, 0.0f, 60, 0);
        if (cmd)
            return 0;
#ifdef EM12_TYPE67
        if (actor->behaviorPhase != 20 && actor->behaviorPhase != 30 &&
            actor->behaviorPhase > 5 && actor->targetDistance > 450.0f)
#else
        if (actor->behaviorPhase > 5 && actor->targetDistance > 450.0f)
#endif
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorFrame = 0;
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsGuard(actor, 0, 400.0f);
            break;
        case 10:
            WAIT_FOR_FACING()
            SELECT_MODE(PROFILE, 350.0f, 450.0f);
            break;
        case 12:
            SELECT_MOVEMENT(PROFILE, 350.0f, 450.0f, 30);
            break;
        case 40:
            action = selectRangeTactic(actor, &PROFILE.attack, 350.0f, 450.0f);
            switch (action) {
            case 0: FACE_AND_PRESS(ButtonX, 90); break;
            case 4:
#ifdef EM12_TYPE67
                if (actor->type->character == 10) {
                    FACE_AND_PRESS(ButtonX, 90);
                    break;
                }
#endif
                CONTACT_ATTACK();
                break;
            ATTACK_ALTERNATIVES();
            }
            break;
        case 20:
            if (actor->behaviorTimer-- > 0) {
#ifdef EM12_TYPE67
                cmd = 0;
#else
                CHECK_CLOSE_RANGE(75, 0)
#endif
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 1.0471976f);
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 30:
            if (actor->behaviorTimer-- > 0) {
#ifdef EM12_TYPE67
                cmd = actor->behaviorInput;
#else
                CHECK_CLOSE_RANGE(60, actor->behaviorInput)
#endif
                if (actor->combatFlags & TargetVisible)
                    approachEnemyHeading(actor, 1.0471976f);
            } else {
                actor->behaviorPhase = 10;
            }
            break;
        case 34:
            if (!hitPlayerBody(actor)) {
                cmd = ButtonX;
                actor->behaviorPhase = 35;
                actor->behaviorTimer = 10;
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
#undef PROFILE
