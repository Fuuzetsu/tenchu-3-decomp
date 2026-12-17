#ifdef BS02_GUARD
void bs02GuardCombo(Actor *actor)
#elif defined(BS02_ATTACK58)
void bs02Attack58(Actor *actor)
#else
void bs02Combo(Actor *actor)
#endif
{
    int i;
    switch (actor->phase) {
    case 0:
#ifdef BS02_GUARD
        if (actor->buttons & Up) {
            START_FORWARD(bs02GuardSecond);
        } else if (actor->buttons & Down) {
            START_SLIDE(bs02GuardSlide);
        } else {
            START_OPENING(bs02GuardSecond);
        }
#elif defined(BS02_ATTACK58)
        START_SLIDE(bs02RepeatSlide);
#else
        if ((actor->buttons & RightTrigger) && useDirectionalAttack(actor)) {
            START_FORWARD(bs02AfterForward);
        } else {
            START_OPENING(bs02AfterOpening);
        }
#endif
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
        case 117: actor->events = bs02Opening; break;
        case 116: actor->events = bs02Forward; break;
        case 121:
            if (actor->lighting.frame <= 16) {
                addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
                actor->slideSpeed *= 0.94f;
            }
            actor->events = bs02Slide;
            break;
        case 119: actor->events = bs02Finish;
        }
    }
    playFrameEvents(actor, actor->events);
#ifdef BS02_GUARD
    stepGuardChain(actor);
#else
    stepAttackChain(actor);
#endif
}
