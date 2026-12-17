#ifdef BS05_GUARD
void bs05GuardCombo(Actor *actor)
#else
void bs05Combo(Actor *actor)
#endif
{
    switch (actor->phase) {
    case 0:
        actor->attack.animation = 116;
#ifdef BS05_GUARD
        actor->attack.readInput = readBs05GuardChain;
#else
        actor->attack.readInput = readBs05Chain;
#endif
        actor->attack.nextWindow = &bs05Window;
        actor->attack.window = &bs05Window;
        actor->attack.counters[3] = 0;
        actor->attack.counters[2] = 0;
        actor->attack.counters[1] = 0;
        actor->attack.counters[0] = 0;
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        actor->attack.holdTime = 0;
        actor->attack.hitPlayer = 0;
        actor->attack.blend = 6;
        actor->attack.followup = ChainContinue;
        actor->events = actor->type->eventLists[8];
        break;
    case 2:
        switch (actor->animation) {
        case 116:
            actor->events = actor->type->eventLists[8];
            break;
        case 117:
            actor->events = actor->type->eventLists[9];
        }
    }
    playFrameEvents(actor, actor->events);
#ifdef BS05_GUARD
    stepGuardChain(actor);
#else
    stepAttackChain(actor);
#endif
}
