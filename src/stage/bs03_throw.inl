// The BS04 variant inserts a second fall and landing before recovery.
#ifdef BS04_THROW
void bs04Grab(Actor *actor)
#else
void bs03Grab(Actor *actor)
#endif
{
    Actor *target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        actor->cameraMode = 49;
        actor->shotId = 32;
        endAttack(actor);
        releaseActorAnchors(actor);
        playActorAnimation(actor, 189, 8);
        ++actor->phase;
        break;
    case 1:
#ifndef BS04_THROW
        playActorSound(67, actor);
#endif
        ++actor->phase;
    case 2:
#ifdef BS04_THROW
        playFrameEvents(actor, actor->type->eventLists[9]);
#endif
        target = actor->grabPartner;
        if (grabTargetReleased(actor, target))
            actor->phase = 100;
        if (!(actor->flags & AnimationEnded))
            break;
        unpairActors(actor);
        actor->phase = 100;
    case 100:
        releaseActorAnchors(actor);
#ifdef BS04_THROW
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, -0.98960173f);
#else
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 0.7853982f);
#endif
        actor->combatFlags &= ~0x30040;
        finishActorAction(actor, 59);
    }
}

#define LAND_ON_SIDE(down, up, turn, delayFrames)                           \
    actor->stateFlags = 0x801000;                                          \
    actor->impact.downAnimation = down;                                    \
    actor->impact.getUpAnimation = up;                                     \
    actor->impact.knockedDown = 1;                                         \
    actor->impact.drift = 0;                                               \
    actor->impact.delay = 0;                                               \
    actor->enemyDelay = delayFrames;                                        \
    releaseActorAnchors(actor);                                            \
    actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, turn); \
    playActorAnimation(actor, actor->impact.downAnimation, 0);              \
    actor->phaseFrame = 0;                                                 \
    ++actor->phase

#define RECOVER()                                 \
    switch (actor->type->character) {             \
    case 0: case 1: case 2:                      \
        playerKnockdown(actor);                  \
        break;                                   \
    default:                                     \
        enemyKnockdown(actor);                   \
    }

#define BREAK_FREE(camera)                                                \
    actor->cameraMode = camera;                                           \
    actor->flags &= ~0x2000100;                                           \
    actor->stateFlags = 0x1200;                                           \
    actor->combatFlags &= ~64;                                            \
    actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f); \
    applyHitReaction(actor, actor->grabPartner, 0x8f0002);                 \
    actor->updateAction(actor)

#ifdef BS04_THROW
void bs04Held(Actor *actor)
#else
void bs03Held(Actor *actor)
#endif
{
    Vec4 landingJoint;
    Actor *attacker = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
#ifndef BS04_THROW
        actor->cameraMode = 0;
#endif
        actor->stateFlags = 0x4800200;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        pairActors(attacker, actor);
#ifdef BS04_THROW
        actor->cameraMode = 49;
        actor->shotId = 32;
#endif
        copyVector(&actor->lighting.position, &attacker->lighting.position);
        actor->lighting.rotation.y = turnHeading(attacker->rotation.y, 0);
        actor->viewHeading = turnHeading(attacker->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x101;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 190, 8);
        ++actor->phase;
        break;
    case 2:
        if (actor->flags & AnimationEnded) {
            startActorDrop(actor);
            actor->flags &= ~0x2000;
            ++actor->phase;
            break;
        }
        if (grabHolderReleased(actor, attacker))
            actor->phase = 13;
        break;
    case 3:
        if (stepActorDrop(actor, 10, 0.2f)) {
            actor->cameraMode = 0;
            finishActorDrop(actor);
            spawnMaterialEffect(actor, &actor->position);
            shakeCamera(-1, 2, 0, &actor->stagePosition);
#ifdef BS04_THROW
            damageActor(actor, 15, attacker);
#else
            damageActor(actor, 20, attacker);
#endif
            playActorSound(8, actor);
            playActorVoice(actor, 9);
#ifdef BS04_THROW
            actor->lighting.motionFlags |= 1;
            releaseHorizontalAnchors(actor);
#else
            if (isPlayerActor(actor))
                vibrate(actor->playerIndex, 1, 100, 3);
            actor->lighting.motionFlags |= 1;
            releaseActorAnchors(actor);
#endif
            jointPosition(&landingJoint, &actor->lighting, 1);
            actor->lighting.position.x = landingJoint.x;
            actor->lighting.position.z = landingJoint.z;
#ifdef BS04_THROW
            setActorAnchors(actor, 0);
#endif
            playSharedAnimation(actor, 191, 0);
            actor->lighting.position.y = actor->landingPosition.y;
            actor->stateFlags = 0x801200;
            ++actor->phase;
        }
        break;
    case 4:
        if (!(actor->flags & AnimationEnded))
            break;
#ifdef BS04_THROW
        releaseHorizontalAnchors(actor);
        startActorDrop(actor);
        playSharedAnimation(actor, 192, 0);
        ++actor->phase;
    case 5:
        if (!stepActorDrop(actor, 2, 0.2f))
            break;
        finishActorDrop(actor);
        spawnMaterialEffect(actor, &actor->position);
        shakeCamera(-1, 2, 0, &actor->stagePosition);
        playActorSound(8, actor);
        releaseActorAnchors(actor);
        playSharedAnimation(actor, 193, 0);
        ++actor->phase;
    case 6:
        if (!(actor->flags & AnimationEnded))
            break;
        LAND_ON_SIDE(41, 42, -1.3439035f, 0);
    case 7:
#else
        LAND_ON_SIDE(41, 42, -0.43633232f, 60);
    case 5:
#endif
        RECOVER();
        break;
    case 13:
        reattachActor(actor);
        BREAK_FREE(10);
    }
}
