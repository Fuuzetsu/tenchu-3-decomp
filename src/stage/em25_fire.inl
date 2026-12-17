void FIRE(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
#ifdef BURST
        // The mask skips bursts of three and four.
        actor->attack.burstSize = (randomInt() & 5) + 1;
#endif
        actor->phaseFrame = 0;
        playActorAnimation(actor, 116, 8);
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        ++actor->phase;
    case 2:
        turnTowardTarget(actor);
        if (actor->attack.timer++ < (gameFlags & Timing50Hz ? 25 : 30))
            break;
        fireEm25Shot(actor, 4);
        playActorAnimation(actor, 117, 0);
        ++actor->phase;
    case 3:
        turnTowardTarget(actor);
        if (!(actor->flags & AnimationEnded))
            break;
#ifdef BURST
        if (++actor->attack.step < actor->attack.burstSize) {
            actor->phase = 2;
            break;
        }
#endif
        actor->lighting.motionFlags &= ~1;
        playActorAnimation(actor, 118, 0);
        ++actor->phase;
    case 4:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        finishActorAction(actor, 52);
    }
}
