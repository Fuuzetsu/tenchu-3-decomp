// Every second end-of-animation check selects a row. Total presses select the column.
DATA_SECTION short CHANCES[][4] = {
    {0, 30, 50, 80}, {30, 50, 70, 90}, {40, 60, 80, 100}, {50, 70, 90, 100},
    {60, 80, 100, 100}, {70, 90, 100, 100}, {80, 100, 100, 100}
};

void GRAB(Actor *actor)
{
    Actor *target = actor->shotSubject;
    if (actor->phase && actor->phase != 5 && target->phase > 1 &&
        (target->phase == 4 || grabTargetReleased(actor, target))) {
        playActorAnimation(actor, 191, 0);
        actor->combatFlags &= ~64;
        actor->phase = 5;
        return;
    }
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->flags |= 32;
        actor->combatFlags |= 64;
        actor->lighting.motionFlags &= ~1;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 189, 0);
        ++actor->phase;
        break;
    case 1:
#ifdef EM12_TYPE68
        if (actor->lighting.frame > 29) {
            HIT(actor);
            ++actor->phase;
        }
#else
        ++actor->phase;
#endif
    case 2:
#ifndef EM12_TYPE68
        playFrameEvents(actor, actor->type->eventLists[8]);
#endif
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 190, 0);
            ++actor->phase;
        }
        break;
    case 3:
#ifdef EM12_TYPE68
        if (actor->lighting.frame > 58) {
            HIT(actor);
            ++actor->phase;
        }
#else
        playFrameEvents(actor, actor->type->eventLists[9]);
#endif
        break;
    case 5:
#ifndef EM12_TYPE68
        playFrameEvents(actor, actor->type->eventLists[12]);
#endif
        if (actor->flags & AnimationEnded) {
            releaseActorAnchors(actor);
            finishActorAction(actor, 59);
        }
    }
}

void HELD(Actor *actor)
{
    Actor *grabber = actor->shotTarget;
    int attempt;
    short group, random;
    if (actor->phase > 1 && actor->phase < 4 && grabHolderReleased(actor, grabber)) {
        playSharedAnimation(actor, 194, 0);
        actor->combatFlags &= ~64;
        actor->phase = 4;
        return;
    }
    switch (actor->phase) {
    case 0:
        ++actor->phase;
        break;
    case 1:
        actor->stateFlags = 0x4000000;
        actor->flags |= 32;
        actor->lighting.motionFlags &= ~1;
        actor->combatFlags |= 64;
#ifdef EM12_TYPE68
        actor->flags &= ~ActorInEvent;
#endif
        actor->cameraMode = 49;
        actor->shotId = 29;
        copyVector(&actor->lighting.position, &grabber->lighting.position);
        actor->lighting.rotation.y = wrapAngle(grabber->lighting.rotation.y + 3.1415927f);
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 192, 0);
        actor->impact.holdCycles = 0;
        actor->impact.escapePresses = 0;
        pairActors(grabber, actor);
        ++actor->phase;
        break;
    case 2:
#ifndef EM12_TYPE68
        playFrameEvents(actor, grabber->type->eventLists[10]);
#endif
        if (actor->flags & AnimationEnded) {
            playSharedAnimation(actor, 193, 0);
#ifndef EM12_TYPE68
            playActorSound(0xc15, actor);
#endif
            ++actor->phase;
        }
        break;
    case 3:
#ifndef EM12_TYPE68
        playFrameEvents(actor, grabber->type->eventLists[11]);
#endif
        if (actor->pressedButtons & 0xf00)
            ++actor->impact.escapePresses;
        if (1.0f > actor->health) {
            setActorAction(actor, 23);
            break;
        }
        if (actor->flags & AnimationEnded) {
#ifndef EM12_TYPE68
            playActorSound(0xc15, actor);
#endif
            ++actor->impact.holdCycles;
            if (!(actor->impact.holdCycles % 2)) {
                attempt = actor->impact.holdCycles / 2;
                if (actor->impact.escapePresses <= 4)
                    group = 0;
                else if (actor->impact.escapePresses <= 9)
                    group = 1;
                else if (actor->impact.escapePresses <= 19)
                    group = 2;
                else
                    group = 3;
                random = (short)randomBelow(100);
                if (random < CHANCES[attempt][group]) {
                    playSharedAnimation(actor, 194, 0);
                    ++actor->phase;
                }
                actor->flags &= ~AnimationEnded;
            }
        }
        break;
    case 4:
        unpairActors(actor);
        ++actor->phase;
    case 5:
        if (actor->flags & AnimationEnded) {
            releaseActorAnchors(actor);
            finishActorAction(actor, 59);
        }
    }
}

void HIT(Actor *actor)
{
    float amount;
    int killed = 0;
    Actor *victim;
#ifdef EM12_TYPE68
    Vec4 cut;
#endif
    actor->damage = 5;
    actor->damageFlags = 0;
    victim = actor->shotSubject;
    amount = protectedDamage(victim, actor);
    victim->impact.reaction = 0;
    killed = damageActor(victim, amount, actor);
#ifdef EM12_TYPE68
    subtractVector(&cut, &actor->position, &actor->shotSubject->position);
    createCutEffect(victim, &victim->lighting, 4, &cut, 0);
#endif
}

#undef GRAB
#undef HELD
#undef HIT
#undef CHANCES
