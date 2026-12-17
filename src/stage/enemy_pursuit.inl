#ifdef BOSS_PURSUIT
unsigned pursueAsBoss(Actor *actor, int allowJump, float range)
#else
unsigned pursueAsGuard(Actor *actor, int allowJump, float range)
#endif
{
#ifdef BOSS_PURSUIT
    float ahead;
#endif
    float delta;
    unsigned movement = 0;
    unsigned targetState;
    float dist;
#ifndef BOSS_PURSUIT
    float deltaY;
#endif
    if (actor->combatFlags & TargetVisible) {
#ifdef BOSS_PURSUIT
        if (actor->targetDistance < range) {
            actor->blockedFrames = 0;
            actor->behaviorPhase = 10;
            return movement;
        }
#else
        if (actor->targetDistance < range || holdEnemyPosition(actor)) {
            actor->behaviorPhase = 10;
            return 0;
        }
#endif
    }
    targetState = actorState(actor->enemyTarget);
    delta = actor->enemyTarget->position.y - actor->position.y;
    dist = horizontalDistanceSquared(&actor->enemyTarget->position, &actor->position);
    if (delta > -350.0f && (targetState & 0x200)) {
        movement = Up;
    } else if (dist < 14400.0f) {
        SIDESTEP();
    } else {
        movement = Up;
    }
    if (actor->flags & MovementBlocked) {
        if (glancingContact(actor))
            return movement;
        if (actor->blockedFrames++ > (gameFlags & Timing50Hz ? 25 : 30)) {
            actor->blockedFrames = 0;
            if (actor->combatFlags & InhibitAutoJump) {
                SIDESTEP();
            }
#ifdef BOSS_PURSUIT
            // Bosses compare the floor's absolute Y with -30.
            ahead = floorHeightAhead(actor, 120.0f);
            if ((ahead <= -30.0f || absoluteValue(delta) >= 50.0f) &&
#else
            deltaY = floorHeightAhead(actor, 120.0f) - actor->position.y;
            if ((deltaY <= -60.0f || delta <= -60.0f) &&
#endif
                !(targetState & 0x200) && allowJump) {
                actor->combatFlags |= TargetVisible;
                if (!(movement & Down))
                    movement |= ButtonA;
            } else {
                if (canSeeActor(&actor->targetDistance, actor, actor->enemyTarget, 0))
                    actor->combatFlags |= TargetVisible;
                else
                    actor->combatFlags &= ~TargetVisible;
            }
        }
    } else {
        actor->blockedFrames = 0;
    }
    return movement;
}
