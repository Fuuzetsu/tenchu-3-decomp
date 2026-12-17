// The holder follows the same timing for both moves. The victim's
// position, landing damage and health display differ for BS19.
#ifdef BS19_GRAB
void bs19Grab(Actor *actor)
#else
void bs13Grab(Actor *actor)
#endif
{
    Actor *target;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->combatFlags |= 0x30000;
        actor->stateFlags = 0x4000000;
        if (actor->flags & AnchorsSet)
            releaseHorizontalAnchors(actor);
        endAttack(actor);
        actor->cameraMode = 0;
        actor->combatFlags |= 64;
        actor->flags |= 32;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 189, 8);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= 57) {
            actor->flags |= 0x400000;
            ++actor->phase;
        }
    case 2:
#ifdef BS19_GRAB
        playFrameEvents(actor, bs19GrabEvents);
#else
        playFrameEvents(actor, bs13GrabEvents);
#endif
        target = actor->grabPartner;
        if (grabTargetReleased(actor, target))
            actor->phase = 100;
        if (!(actor->flags & AnimationEnded))
            break;
        actor->phase = 100;
    case 100:
        releaseActorAnchors(actor);
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 2.3212879f);
        actor->combatFlags &= ~0x30040;
        finishActorAction(actor, 59);
    }
}

#ifdef BS19_GRAB
void bs19Held(Actor *actor)
#else
void bs13Held(Actor *actor)
#endif
{
    Actor *holder = actor->grabPartner;
    Vec4 joint;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
#ifndef BS19_GRAB
        actor->cameraMode = 0;
#endif
        actor->stateFlags = 0x4800200;
        endAttack(actor);
        actor->flags |= 0x21a0;
        actor->flags |= 0x20a0;
        actor->combatFlags |= 64;
        ++actor->phase;
        break;
    case 1:
#ifdef BS19_GRAB
        actor->cameraMode = 0;
#endif
        actor->lighting.motionFlags |= 0x101;
        copyVector(&actor->lighting.position, &holder->lighting.position);
#ifdef BS19_GRAB
        actor->lighting.rotation.y = actor->grabPartner->rotation.y;
#else
        actor->lighting.rotation.y = holder->rotation.y;
#endif
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 190, 8);
        pairActors(holder, actor);
        ++actor->phase;
        break;
    case 2:
#ifdef BS19_GRAB
        copyVector(&actor->lighting.position, &holder->lighting.position);
#endif
        if (actor->lighting.frame >= 70) {
            startActorDrop(actor);
            unpairActors(actor);
            actor->flags &= ~ActorInEvent;
            ++actor->phase;
            break;
        }
        if (grabHolderReleased(actor, holder))
            actor->phase = 13;
        break;
    case 3:
        if (stepActorDrop(actor, 10, 0.2f)) {
            finishActorDrop(actor);
#ifndef BS19_GRAB
            spawnMaterialEffect(actor, &actor->position);
#endif
            shakeCamera(-1, 1, 0, &actor->stagePosition);
#ifdef BS19_GRAB
            damageActor(actor, 20, holder);
#else
            damageActor(actor, 15, holder);
#endif
            if (!isPlayerActor(actor)) {
                displayActorHealth(actor, actor->grabPartner, 1, actorEffect(actor) ? 1 : 0);
            }
#ifdef BS19_GRAB
            else if (onlineSessionActive() && actor->grabPartner && isPlayerActor(actor->grabPartner)) {
                displayActorHealth(actor, actor->grabPartner, 1, actorEffect(actor) ? 1 : 0);
            }
#endif
            playActorSound(8, actor);
            playActorVoice(actor, 9);
            actor->lighting.motionFlags |= 1;
            jointPosition(&joint, &actor->lighting, 1);
            actor->lighting.position.x = FLOAT_COMPONENT(joint.x);
            actor->lighting.position.z = FLOAT_COMPONENT(joint.z);
            playSharedAnimation(actor, 199, 0);
#ifdef BS19_GRAB
            actor->lighting.position.y = actor->landingPosition.y;
#endif
            actor->stateFlags = 0x801200;
            startActorDrop(actor);
            ++actor->phase;
        }
        break;
    case 4:
        if (!stepActorDrop(actor, 2, 0.2f))
            break;
        finishActorDrop(actor);
        actor->stateFlags = 0x801000;
        actor->impact.downAnimation = 43;
        actor->impact.getUpAnimation = 44;
        actor->impact.knockedDown = 1;
        actor->impact.drift = 0;
        actor->impact.delay = 0;
        actor->enemyDelay = 0;
        releaseActorAnchors(actor);
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, -0.69813174f);
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        actor->phaseFrame = 0;
        actor->phase = 5;
    case 5:
        switch (actor->type->character) {
        case 0: case 1: case 2:
            playerKnockdown(actor);
            break;
        default:
            enemyKnockdown(actor);
        }
        break;
    case 13:
        reattachActor(actor);
        actor->cameraMode = 10;
        actor->flags &= ~0x2000100;
        actor->stateFlags = 0x1200;
        actor->combatFlags &= ~64;
        actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f);
        applyHitReaction(actor, actor->grabPartner, 0x8f0002);
        actor->updateAction(actor);
    }
}
