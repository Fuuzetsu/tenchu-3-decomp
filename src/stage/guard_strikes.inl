{
    switch (actor->phase) {
    case 0:
        actor->attack.animation = 116;
#ifdef EM28
        actor->attack.readInput = isPlayerActor(actor) ? em28PlayerSecond : em28Second;
        actor->attack.nextWindow = em28Windows;
#else
        actor->attack.readInput = em03Second;
        actor->attack.nextWindow = em03Windows;
#endif
        actor->attack.counters[3] = 0;
        actor->attack.counters[2] = 0;
        actor->attack.counters[1] = 0;
        actor->attack.counters[0] = 0;
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        actor->attack.holdTime = 0;
        actor->attack.blend = 8;
        actor->events = actor->type->eventLists[8];
        actor->slideSpeed = 8.5f;
        break;
    case 2:
        actor->events = actor->type->eventLists[9];
        if (actor->lighting.frame <= 16) {
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
            actor->slideSpeed *= 0.94f;
        }
        break;
    case 3:
        actor->events = actor->type->eventLists[10];
        break;
    case 4:
        actor->events = actor->type->eventLists[11];
#ifdef EM28
        break;
    case 5:
        actor->events = actor->type->eventLists[12];
#endif
    }
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}
