// Five of the versus character types use a shorter idle that skips
// the long wait animation and the special attack checks.
#ifdef SHORT_IDLE
void versusIdle(Actor *actor)
#else
void playerIdle(Actor *actor)
#endif
{
    int anim;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 0);
        actor->stateFlags = 0;
        resetActionState(actor);
#ifdef SHORT_IDLE
        ++actor->phase;
        updateFallAttachment(actor);
        break;
#else
        actor->attack.animation = 0;
        actor->attack.extraAnimation = 0;
        ++actor->phase;
    case 1:
        if (actor->flags & AnimationBlending)
            return;
        ++actor->phase;
    case 2:
        switch (actor->type->character) {
        case Rikimaru: case Ayame: case Tesshu:
            if (cameraState(actor->playerIndex) == 1 || (playerCameraFlags(actor->playerIndex) & LockView)) {
                actor->phaseFrame = 0;
                break;
            }
            if (actor->phaseFrame++ > 360) {
                playActorAnimation(actor, 1, 8);
                ++actor->phase;
                actor->attack.readInput = 0;
            }
            break;
        }
        break;
    case 3:
        playFrameEvents(actor, idleShiftEvents);
        if ((actor->flags & AnimationEnded) || cameraState(actor->playerIndex) == 1) {
            playActorAnimation(actor, 0, 8);
            actor->phase = 2;
            actor->phaseFrame = 0;
        }
        break;
#endif
    }
    if (tryGrabInput(actor))
        return;
    if (tryHeldBlock(actor))
        return;
#ifndef SHORT_IDLE
    if (tryFeignDeath(actor))
        return;
#endif
    if (actor->buttons & LeftTrigger) {
        if (!tryWallCling(actor, 0, actor->lighting.rotation.y)) {
            playActorAnimation(actor, 135, 4);
            setActorAction(actor, 16);
        }
        return;
    }
    if (actor->stickSpeed > 0 && !(actor->buttons & WhiteButton)) {
        setActorAction(actor, 5);
        return;
    }
    if ((actor->recentButtons & ButtonY) && useActorItem(actor))
        return;
    if (actor->buttons & RightTrigger) {
        if (actor->stickSpeed > 0 && !(actor->buttons & WhiteButton)) {
            if (actor->buttons & ButtonA) {
                setActorAction(actor, 19);
                return;
            }
        } else if (actor->recentButtons & ButtonA) {
            setActorAction(actor, 36);
            return;
        }
    } else if (actor->recentButtons & ButtonA) {
        if (!actor->stickSpeed || (actor->buttons & WhiteButton)) {
            setActorAction(actor, 30);
            return;
        }
        actor->lighting.rotation.y = actor->stickHeading;
        setActorAction(actor, 31);
        return;
    }
    if (actor->recentButtons & ButtonX) {
#ifdef SHORT_IDLE
        setActorAction(actor, 60);
#else
        if (!tryJumpAttack(actor)) {
            if (actor->stickSpeed > 0)
                actor->lighting.rotation.y = actor->stickHeading;
            setActorAction(actor, 60);
        }
#endif
        return;
    }
    if (!turnToLockTarget(actor, 0.41887903f)) {
        anim = actor->animation == 1;
        if ((actor->buttons & RightTrigger) && !cameraState(actor->playerIndex)) {
            if (actor->stickAxes.axis[0] <= 0) {
                turnActor(actor, gameFlags & Timing50Hz ? -0.031415928f : -0.02617994f);
                anim = 3;
            } else if (actor->stickAxes.axis[0] >= 7) {
                turnActor(actor, gameFlags & Timing50Hz ? 0.031415928f : 0.02617994f);
                anim = 4;
            }
        }
        if (actor->animation != anim)
            playActorAnimation(actor, anim, 8);
    }
}
