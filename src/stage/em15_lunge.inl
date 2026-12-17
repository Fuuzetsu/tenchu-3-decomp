void LUNGE(Actor *actor)
{
#ifdef SIDESTEP
    float heading = 0;
#endif
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
#if defined(SIDESTEP)
        actor->slideSpeed = 20;
#elif defined(BACKSTEP)
        actor->slideSpeed = -30;
#else
        actor->slideSpeed = 70;
#endif
        setActorAnchors(actor, 0);
#if defined(SIDESTEP) || defined(BACKSTEP)
        playActorAnimation(actor, 117, 8);
#else
        playActorAnimation(actor, 116, 8);
#endif
        if (actor->lighting.frame == 16)
            playActorSound(24, actor);
        ++actor->phase;
    case 1:
#if defined(SIDESTEP) || defined(BACKSTEP)
        if (actor->lighting.frame >= 9 && actor->lighting.frame <= 27) {
#ifdef SIDESTEP
            turnTowardTarget(actor);
            heading = turnHeading(actor->lighting.rotation.y, SIDESTEP);
            addActorMovement(actor, heading, actor->slideSpeed);
#else
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
#endif
            actor->slideSpeed *= 0.87f;
        }
#endif
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 120, 0);
#ifdef SIDESTEP
        actor->slideSpeed = 70;
#endif
        playActorSound(65, actor);
#ifdef BACKSTEP
        actor->slideSpeed = 70;
#endif
        ++actor->phase;
    case 2:
        playFrameEvents(actor, em15LungeEvents);
        if (actor->lighting.frame > 4) {
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
            actor->slideSpeed *= 0.85f;
        }
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 121, 0);
        ++actor->phase;
    case 3:
        if (actor->lighting.frame < 5) {
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
            actor->slideSpeed *= 0.85f;
        }
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        finishActorAction(actor, 69);
    }
}

#undef LUNGE
