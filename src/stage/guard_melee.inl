// Shared by EM02, EM03 and EM04. The shorter range comes with an
// additional attack option, which shifts the last two attack indices.
#ifdef SHORT_RANGE
#define PURSUIT_RANGE 240.0f
#define NEAR_RANGE 200.0f
#define FAR_RANGE 300.0f
#else
#define PURSUIT_RANGE 340.0f
#define NEAR_RANGE 360.0f
#if defined(EM03) || defined(EM28)
#define FAR_RANGE 500.0f
#else
#define FAR_RANGE 450.0f
#endif
#endif
{
    int action;
#ifdef EM03
    float difference;
#endif
    int aligned;
    unsigned cmd = 0;
    if (!canEngageTarget(actor))
        return cmd;
    SAVE_VISIBLE_TARGET()
    if (!(actor->combatFlags & InhibitPatrolAction)) {
#ifdef EM04_TYPE56
        if (actor->health < actor->maxHealth * 0.3f) {
            actor->queuedInput = 2;
            FACE_OPPONENT();
            return 0;
        }
#endif
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase != 30 && actor->behaviorPhase > 5 && actor->targetDistance > FAR_RANGE)
            actor->behaviorPhase = 0;
#ifdef EM03
        difference = actor->enemyTarget->position.y - actor->position.y;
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
                actor->behaviorTimer = randomBelow(100) + 20;
                actor->behaviorPhase = 20;
                actor->behaviorInput = 0;
            }
            // Even after setting a turn timer, these profiles select a new mode.
            SELECT_MODE(PROFILE, NEAR_RANGE, FAR_RANGE);
            break;
        case 12:
            SELECT_MOVEMENT(PROFILE, NEAR_RANGE, FAR_RANGE, 30);
#if !defined(EM03) && !defined(EM28)
            if (action == 8) {
                if (actor->targetDistance > 200.0f)
                    actor->queuedInput = 0x100;
                else
                    actor->queuedInput = 0x200;
            }
#endif
            break;
        case 40:
#ifdef EM04_TYPE55
            if (actor->health < actor->maxHealth * 0.6f && randomBelow(100) < 10 &&
                actor->enemyTarget->health < actor->enemyTarget->maxHealth * 0.5f) {
                actor->queuedInput = 2;
                FACE_OPPONENT();
                return 0;
            }
#endif
            action = selectRangeTactic(actor, &PROFILE.attack, NEAR_RANGE, FAR_RANGE);
            switch (action) {
            case 0:
                cmd = ButtonX;
                actor->behaviorPhase = 35;
                FACE_OPPONENT();
                break;
            case 1:
                actor->behaviorPhase = 41;
                break;
            case 2:
                cmd = LeftTrigger | ButtonX;
                actor->behaviorPhase = 35;
                break;
#ifdef SHORT_RANGE
            case 3:
                actor->queuedInput = 0x1000000;
                actor->behaviorPhase = 35;
                break;
            case 4:
#else
            case 3:
#endif
                cmd = ButtonA | Up;
                actor->behaviorPhase = 45;
                actor->attackVariant = 1;
                FACE_OPPONENT();
                break;
#ifdef SHORT_RANGE
            case 5:
#else
            case 4:
#endif
                FACE_AND_PRESS(ButtonB, randomBelow(100));
                break;
            case 15: cmd = 0x40000000; break;
            case 16: actor->behaviorPhase = 12; break;
            case 17: actor->behaviorPhase = 10;
            }
            break;
        DELAYED_FOLLOWUP();
        case 45:
            cmd = ButtonA | Up;
            actor->behaviorPhase = 10;
            break;
        case 20:
            TRACK_DURING_MOVEMENT()
            break;
        case 30:
            TRACK_DURING_MOVEMENT()
            break;
        case 35:
            actor->behaviorPhase = 10;
        }
    }
    return cmd;
}

#undef PROFILE
#undef PURSUIT_RANGE
#undef NEAR_RANGE
#undef FAR_RANGE
