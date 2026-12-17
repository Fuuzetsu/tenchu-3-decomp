void LEAP_ACTION(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x300;
        actor->flags |= 0x80;
        setActorBehavior(actor, 6);
        endAttack(actor);
        playActorAnimation(actor, 116, 0);
        actor->lighting.motionFlags |= 1;
        actor->speedDecay = 6;
        actor->dropSpeed = 7;
        actor->dropAcceleration = 0.02f;
        actor->enemyDelay = 0;
        actor->phaseFrame = 0;
        ++actor->phase;
        break;
    case 1:
        addActorMovement(actor, actor->lighting.rotation.y, actor->speedDecay);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 117, 0);
        beginAttack(actor, 10, 0, 0x50000, 0);
        actor->combatFlags |= 64;
        actor->speedDecay = 12;
        playActorVoice(actor, 15);
        playActorSound(65, actor);
        ++actor->phase;
        break;
    case 2:
        if (actor->flags & ActorLanded) {
            actor->flags &= ~0x60000;
            actor->lighting.motionFlags &= ~1;
            copyVector(&actor->lighting.position, &actor->landingPosition);
            playActorAnimation(actor, 118, 0);
            endAttack(actor);
            setActorAnchors(actor, 118);
            actor->dropSpeed = 0;
            actor->dropAcceleration = 0;
            actor->combatFlags &= ~64;
            ++actor->phase;
            break;
        }
        stepEm12Leap(actor);
        break;
    case 3:
        actor->speedDecay *= 0.89f;
        stepEm12Leap(actor);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 1.5707964f);
        actor->stateFlags &= ~0x200;
        actor->lighting.motionFlags &= ~16;
        finishActorAction(actor, 69);
    }
}
