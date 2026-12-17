// BS13 and BS19 take a timed step before attacking. The step timer
// decrements before the test. Phases 20 and 30 use the old value.
case 41:
    if (--actor->behaviorTimer > 0) {
        cmd = actor->behaviorInput;
        break;
    }
    actor->behaviorPhase = 45;
    break;
case 42:
    if (--actor->behaviorTimer > 0) {
        actor->behaviorInput = Down;
        cmd = Down;
        break;
    }
    actor->behaviorPhase = 45;
    break;
case 45:
    cmd = ButtonX;
    actor->behaviorInput = cmd;
    FACE_OPPONENT();
    actor->behaviorPhase = 35;
    break;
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
    if (actor->behaviorTimer-- > 0) {
        cmd = actor->behaviorInput;
        if (actor->combatFlags & TargetVisible)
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
