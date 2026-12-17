#ifdef BS06_WARP
void bs06EnemyWarp(Actor *actor)
#else
void bs00Warp(Actor *actor)
#endif
{
    WarpMotion *action = &actor->warp;
    float chosenDistance, candidate;
    int index;
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 0x2820;
        actor->combatFlags |= 0x10040;
        action->point = randomInt() & 7;
#ifdef BS06_WARP
        action->group = currentStage == 4 ? 1 : 0;
        playActorAnimation(actor, 123, 8);
        playActorVoice(actor, 24);
        playActorSound(0xd5c, actor);
        createKWarp(&actor->lighting);
#else
        action->group = 0;
        playActorAnimation(actor, 125, 8);
        playActorSound(0xd6a, actor);
        playActorSound(0xd5c, actor);
        startMagicWarp(&actor->lighting);
#endif
        ++actor->phase;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
#ifdef BS06_WARP
        if (currentStage == 4 || currentStage == 6) {
#else
        if (currentStage == 9) {
#endif
            // The random point supplies a lower bound. Take the first
            // strictly farther point if one exists.
            chosenDistance = horizontalDistanceSquared(&actor->position, &WARP_POINTS[action->group][action->point]);
            index = 0;
            do {
                candidate = horizontalDistanceSquared(&actor->position, &WARP_POINTS[action->group][index]);
                if (candidate > chosenDistance)
                    goto found;
                ++index;
            } while (index < 8);
            index = action->point;
found:
            if (index >= 8)
                index = 0;
            copyVector(&actor->position, &WARP_POINTS[action->group][index]);
            alignActorToBody(actor);
        }
#ifdef BS06_WARP
        playActorAnimation(actor, 120, 8);
        playActorSound(0xd33, actor);
#else
        playActorAnimation(actor, 126, 8);
#endif
        playActorSound(0xd5d, actor);
        actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
        ++actor->phase;
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~0x2820;
        actor->combatFlags &= ~0x10040;
        releaseActorAnchors(actor);
        finishActorAction(actor, 70);
    }
}
