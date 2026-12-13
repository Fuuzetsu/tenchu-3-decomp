// Common draw, short tap and sustained aim transitions for the bow
// and blowpipe. The callers supply the release and recovery phases.
    case 0:
        actor->stateFlags = 16;
        resetAimView(actor);
        actor->flags |= 32;
        actor->lighting.motionFlags |= 1;
#ifdef FIRE_ARROW
        playActorAnimation(actor, 202, actor->itemMotion.blendFrames);
#else
        playActorAnimation(actor, 200, actor->itemMotion.blendFrames);
        actor->interactionItem = spawnItem(actor, 7, 0);
#endif
        actor->phaseFrame = 0;
        ++actor->phase;
        actor->itemMotion.aimTime = 0;
        return;
    case 1:
        if (actor->itemMotion.aimTime++ > (gameFlags & Timing50Hz ? 50 : 60) / 12) {
            actor->cameraMode = aimMode;
            actor->phase = 2;
            break;
        }
        if (!(actor->buttons & ButtonY))
            actor->phase = 2;
    case 2:
        if (actor->flags & AnimationEnded)
            actor->phase = 3;
        break;
    case 3:
        if (!(actor->buttons & ButtonY) || actor->cameraMode != aimMode) {
#ifdef FIRE_ARROW
            playActorAnimation(actor, 203, 0);
#else
            playActorSound(12, actor);
            actor->itemMotion.dart = spawnItem(actor, 55, 0);
            playActorAnimation(actor, 201, 0);
#endif
            actor->lighting.motionFlags &= ~1;
            actor->phase = 4;
            actor->flags |= 0x100;
            actor->viewHeading = actor->lighting.rotation.y;
            if (actor->playerIndex < 2) {
                if (actor->cameraMode == aimMode)
                    lockPlayerView(actor->playerIndex);
                if (cameraState(actor->playerIndex) == 2) {
                    actor->turnGoal = headingTo((*actor->cameraSlot)->target.x, (*actor->cameraSlot)->target.z,
                                                (*actor->cameraSlot)->eye.x, (*actor->cameraSlot)->eye.z);
                    turnToAim(actor);
                }
            }
#ifdef FIRE_ARROW
            else if (actor->enemyTarget) {
                actor->turnGoal = headingTo(actor->enemyTarget->position.x, actor->enemyTarget->position.z,
                                            actor->stagePosition.x, actor->stagePosition.z);
                turnToAim(actor);
            }
            s.animation = &actor->animations[actor->animation];
            actor->itemMotion.releaseFrame = s.animation->modelId == 6 ? 0 : 10;
#else
            animation = &actor->animations[actor->animation];
            switch (animation->modelId) {
            default: actor->itemMotion.releaseFrame = 12; break;
            case 6: actor->itemMotion.releaseFrame = 25;
            }
#endif
            return;
        }
        break;
