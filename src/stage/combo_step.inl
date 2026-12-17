// Players can fall off a ledge during a swing. Other actors follow the
// animation right through its last frame and release the vertical anchor too.
#ifdef PLAYER_COMBO
void stepPlayerCombo(Actor *actor)
#else
void stepEnemyCombo(Actor *actor)
#endif
{
    float x, z;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        playActorAnimation(actor, actor->attack.animation, actor->attack.startBlend);
        actor->attack.timer = 0;
        actor->attack.step = 0;
#ifdef PLAYER_COMBO
        startActorDrop(actor);
#endif
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->events);
#ifdef PLAYER_COMBO
        switch (stepJumpDrop(actor, 10, 0.2f)) {
        case 1:
            finishActorDrop(actor);
#else
        if (actor->flags & AnimationEnded) {
#endif
            actor->stateFlags &= ~0x100;
            actor->flags &= ~32;
            if (actor->flags & AnchorsSet)
#ifdef PLAYER_COMBO
                releaseHorizontalAnchors(actor);
#else
                releaseActorAnchors(actor);
#endif
            if (actor->flags & 0x400000) {
                oppositeMotionOffset(actor, 0, &x, &z);
                actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
                actor->lighting.position.x -= x;
                actor->lighting.position.z -= z;
                actor->cameraMode = 10;
                actor->flags &= ~0x400000;
            }
            actor->lighting.motionFlags |= 0x300;
            finishActorAction(actor, actor->landingBlend);
#ifdef PLAYER_COMBO
            break;
        case 2:
            setActorAction(actor, 28);
#endif
        }
    }
}
