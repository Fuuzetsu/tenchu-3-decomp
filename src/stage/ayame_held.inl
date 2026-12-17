// BS22 uses the same drop and recovery sequence as Ayame, with
// different shared clips, contact frame, camera and landing pose.
#ifdef BS22_THROW
void bs22Held(Actor *actor)
#else
void ayameHeldAction(Actor *actor)
#endif
{
    Actor *holder = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        endAttack(actor);
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 0);
        actor->flags |= 0x4021a0;
        setActorAnchors(actor, 0);
        actor->lighting.motionFlags |= 0x100;
#ifdef BS22_THROW
        playSharedAnimation(actor, 190, 0);
#else
        playSharedAnimation(actor, 191, 0);
#endif
        actor->combatFlags |= 64;
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        actor->viewHeight = actor->lighting.position.y;
#ifdef BS22_THROW
        actor->cameraMode = 49;
        actor->shotId = 54;
#else
        actor->cameraMode = 0;
#endif
        startActorDrop(actor);
        break;
    case 1:
#ifdef BS22_THROW
        if (actor->lighting.frame >= 72) {
            damageActor(actor, 15, actor->grabPartner);
#else
        if (actor->lighting.frame >= 54) {
            damageActor(actor, 10, actor->grabPartner);
#endif
            if (!isPlayerActor(actor)) {
                displayActorHealth(actor, holder, 1, actorEffect(actor) ? 1 : 0);
            } else if (onlineSessionActive() && holder && isPlayerActor(holder)) {
                displayActorHealth(actor, holder, 1, actorEffect(actor) ? 1 : 0);
            }
            shakeCamera(-1, 1, 0, &actor->lighting.position);
            actor->phase = 2;
        } else if (grabHolderReleased(actor, actor->grabPartner)) {
            actor->phase = 13;
            break;
        }
    case 2:
#ifndef BS22_THROW
        playFrameEvents(actor, ayameHeldEvents);
#endif
        if (stepActorDrop(actor, 0.77f, 0.2f)) {
            finishActorDrop(actor);
            releaseHorizontalAnchors(actor);
            playActorSound(8, actor);
            actor->flags &= ~0x400000;
            actor->combatFlags |= 8;
#ifdef BS22_THROW
            playActorAnimation(actor, 41, 0);
#else
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y - 2.8015938f);
            playActorAnimation(actor, 43, 0);
#endif
            actor->flags &= ~ActorInEvent;
            actor->stateFlags = 0x801400;
            // The timer setter applies a second conversion on a 50 Hz console.
            setKnockdownTime(actor, isPlayerActor(actor) ? (gameFlags & Timing50Hz ? 50 : 60)
                                                         : (gameFlags & Timing50Hz ? 100 : 120));
#ifdef BS22_THROW
            actor->impact.downAnimation = 41;
            actor->impact.getUpAnimation = 42;
            actor->impact.knockedDown = 0;
#else
            actor->impact.downAnimation = 43;
            actor->impact.getUpAnimation = 44;
            actor->impact.knockedDown = 1;
#endif
            actor->impact.drift = 0;
            actor->phaseFrame = 0;
            actor->phase = 3;
        }
        break;
    case 3:
        if (isPlayerActor(actor))
            playerKnockdown(actor);
        else
            enemyKnockdown(actor);
        break;
    case 13:
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        actor->flags &= ~0x2000100;
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x100;
        resetActorAction(actor, 16, 16);
    }
}
