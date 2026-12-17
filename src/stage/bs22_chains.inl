// Guard input uses the digital direction. The other path checks the
// stick and allows action changes to take priority over the X press.
#ifdef BS22_GUARD
#define READER(name) bs22Guard##name
#define STRIKE (actor->pressedButtons & ButtonX)
#define BACK (actor->buttons & Down)
#define START_BACK BACK
#else
#define READER(name) bs22##name
#define STRIKE (!tryChainAction(actor) && (actor->pressedButtons & ButtonX))
#define BACK useDirectionalAttack(actor)
#define START_BACK ((actor->buttons & RightTrigger) && BACK)
#endif

void READER(Fifth)(Actor *actor)
{
    if (STRIKE) {
        QUEUE_CLIP(120, idleActor, actor->attack.nextPhase = 5, 8);
    }
}

void READER(Fourth)(Actor *actor)
{
    if (STRIKE) {
        if (BACK) {
            QUEUE_CLIP(120, idleActor, actor->attack.nextPhase = 4, 8);
        } else {
            QUEUE_CLIP(119, READER(Fifth), actor->attack.nextPhase = 4, 8);
        }
    }
}

void READER(Third)(Actor *actor)
{
    if (STRIKE) {
        QUEUE_CLIP(118, READER(Fourth), actor->attack.nextPhase = 3, 8);
    }
}

void READER(Finish)(Actor *actor)
{
    if (STRIKE) {
        QUEUE_CLIP(120, idleActor, actor->attack.nextPhase += 1, 8);
    }
}

void READER(RepeatInput)(Actor *actor)
{
    if (STRIKE) {
        if (BACK) {
            if (actor->attack.nextPhase < 4) {
                QUEUE_CLIP(118, READER(RepeatInput), actor->attack.nextPhase += 1, 10);
            }
        } else {
            QUEUE_CLIP(120, idleActor, actor->attack.nextPhase += 1, 8);
        }
    }
}

void READER(AfterRepeat)(Actor *actor)
{
    if (STRIKE) {
        if (BACK) {
            QUEUE_CLIP(118, pollChainAction, actor->attack.nextPhase = 3, 10);
        } else {
            QUEUE_CLIP(119, READER(Finish), actor->attack.nextPhase = 3, 8);
        }
    }
}

void READER(AfterBack)(Actor *actor)
{
    if (STRIKE) {
        if (BACK) {
            QUEUE_CLIP(118, READER(RepeatInput), actor->attack.nextPhase = 2, 10);
        } else {
            QUEUE_CLIP(119, READER(Third), actor->attack.nextPhase = 2, 8);
        }
    }
}

void READER(Second)(Actor *actor)
{
    if (STRIKE) {
        if (BACK) {
            QUEUE_CLIP(118, READER(AfterRepeat), actor->attack.nextPhase = 2, 10);
        } else {
            QUEUE_CLIP(119, READER(Finish), actor->attack.nextPhase = 2, 8);
        }
    }
}

void READER(Combo)(Actor *actor)
{
    int i;
    switch (actor->phase) {
    case 0:
        if (START_BACK) {
            actor->attack.animation = 117;
            actor->attack.readInput = READER(AfterBack);
            actor->attack.nextWindow = &bs22Windows[1];
            actor->attack.window = &bs22Windows[1];
            actor->attack.nextPhase = 1;
            actor->attack.holdTime = 1;
            actor->attack.blend = 10;
            actor->events = bs22Back;
        } else {
            actor->attack.animation = 116;
            actor->attack.readInput = READER(Second);
            actor->attack.nextWindow = bs22Windows;
            actor->attack.window = bs22Windows;
            actor->attack.nextPhase = 1;
            actor->attack.holdTime = 0;
            actor->attack.blend = 8;
            actor->events = bs22First;
        }
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        i = 0;
        do {
            actor->attack.counters[i] = 0;
            ++i;
        } while (i < 3);
        break;
    case 2: case 3: case 4: case 5:
        switch (actor->animation) {
        case 116: actor->events = bs22First; break;
        case 117: actor->events = bs22Back; break;
        case 118: actor->events = bs22Repeat; break;
        case 119: actor->events = bs22Strike; break;
        case 120: actor->events = bs22Finisher; break;
        }
    }
    playFrameEvents(actor, actor->events);
#ifdef BS22_GUARD
    stepGuardChain(actor);
#else
    stepAttackChain(actor);
#endif
}

#undef READER
#undef STRIKE
#undef BACK
#undef START_BACK
