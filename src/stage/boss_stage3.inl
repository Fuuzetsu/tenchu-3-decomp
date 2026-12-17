// Stage 3 has two retreat points per boss. Choose the one farther
// from the target and use the shorter turn to approach or back up.
if (currentStage == 3) {
    if (actor->behaviorPhase != 2) {
        if (defenderFlags & 0x800000) {
            actor->behaviorPhase = 2;
            actor->behaviorTimer = RETREAT_TIME;
            if (absoluteValue(distanceXZ(&points[0], &actor->enemyTarget->position)) >=
                absoluteValue(distanceXZ(&points[1], &actor->enemyTarget->position))) {
                actor->attackVariant = 0;
                heading = headingTo(&points[0], &actor->position);
                if (absoluteValue(heading - wrapAngle(actor->lighting.rotation.y)) < 1.5707964f)
                    actor->advanceToPoint = 1;
                else
                    actor->advanceToPoint = 0;
            } else {
                actor->attackVariant = 1;
                heading = headingTo(&points[1], &actor->position);
                if (absoluteValue(heading - wrapAngle(actor->lighting.rotation.y)) < 1.5707964f)
                    actor->advanceToPoint = 1;
                else
                    actor->advanceToPoint = 0;
            }
            goto decide;
        }
        if (actor->combatFlags & TargetVisible) {
            turnTowardTarget(actor);
        } else {
            actor->behaviorPhase = 0;
            actor->alertState = 2;
            actor->behaviorTimer = 0;
            playActorVoice(actor, 2);
            return cmd;
        }
    } else {
        if (actor->advanceToPoint)
            delta = headingTo(&points[actor->attackVariant], &actor->position) - actor->lighting.rotation.y;
        else
            delta = headingTo(&actor->position, &points[actor->attackVariant]) - actor->lighting.rotation.y;
        if (delta > 3.1415927f)
            delta -= 6.2831855f;
        else if (delta < -3.1415927f)
            delta += 6.2831855f;
        actor->lighting.rotation.y += delta * 0.05f;
    }
} else {
    if (actor->combatFlags & TargetVisible) {
        turnTowardTarget(actor);
    } else {
        actor->behaviorPhase = 0;
        actor->alertState = 2;
        actor->behaviorTimer = 0;
        playActorVoice(actor, 2);
        return cmd;
    }
}
#undef RETREAT_TIME
