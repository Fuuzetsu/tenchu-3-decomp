#ifdef BS16_GRAB
void bs16Grab(Actor *actor)
#else
void bs00Grab(Actor *actor)
#endif
{
    Actor *target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 0x2020;
        endAttack(actor);
        releaseActorAnchors(actor);
#ifndef BS16_GRAB
        setActorAnchors(actor, 0);
#endif
        playActorAnimation(actor, 189, 8);
        ++actor->phase;
        break;
    case 1:
        ++actor->phase;
    case 2:
#ifdef BS16_GRAB
        playFrameEvents(actor, actor->type->eventLists[11]);
#else
        playFrameEvents(actor, actor->type->eventLists[8]);
#endif
        if (!(actor->flags & AnimationEnded))
            break;
        unpairActors(actor);
        actor->phase = 100;
    case 100:
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~0x2020;
#ifdef BS16_GRAB
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, wrapAngle(-1.2217305f));
#else
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 0.5235988f);
#endif
        actor->lighting.motionFlags |= 0x300;
        releaseActorAnchors(actor);
        finishActorAction(actor, 59);
    }
}
