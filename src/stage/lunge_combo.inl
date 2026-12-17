{
    switch (actor->phase) {
    case 0:
        if (actor->buttons & Up) {
            actor->attack.animation = 121;
#ifdef EM10
            actor->attack.readInput = em10LungeEnd;
            actor->attack.window = &em10Lunge;
#else
            actor->attack.readInput = em23GuardLungeEnd;
            actor->attack.window = &em23Lunge;
#endif
            actor->attack.blend = 0;
            actor->slideSpeed = 12;
            actor->events = actor->type->eventLists[11];
        } else {
            actor->attack.animation = 116;
#ifdef EM10
            actor->attack.readInput = em10SecondStrike;
            actor->attack.window = &em10First;
#else
            actor->attack.readInput = em23GuardSecondStrike;
            actor->attack.window = &em23First;
#endif
            actor->attack.blend = 0;
            actor->events = actor->type->eventLists[8];
        }
        actor->attack.counters[3] = 0;
        actor->attack.counters[2] = 0;
        actor->attack.counters[1] = 0;
        actor->attack.counters[0] = 0;
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        actor->attack.holdTime = 0;
        actor->attack.hitPlayer = 0;
        break;
    case 1: case 2: case 3: case 4: case 5:
        switch (actor->animation) {
        case 117:
            actor->events = actor->type->eventLists[9];
            break;
        case 118:
            if (!(actor->flags & AnimationEnded))
                break;
            releaseActorAnchors(actor);
            if (randomBelow(100) > 70) {
                playActorAnimation(actor, 119, 2);
                actor->events = actor->type->eventLists[16];
            } else {
                playActorAnimation(actor, 120, 2);
                actor->events = actor->type->eventLists[10];
            }
            setJointAnchors(actor);
            endAttack(actor);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            break;
        case 119:
            if (!(actor->flags & AnimationEnded))
                break;
            endAttack(actor);
            playActorAnimation(actor, 120, 2);
            actor->events = actor->type->eventLists[10];
            break;
        case 120:
            if (actor->lighting.frame < 18) {
                addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
                actor->slideSpeed *= 0.9f;
            }
            break;
        case 121:
            if (actor->lighting.frame < 12) {
                addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
                actor->slideSpeed *= 0.9f;
            }
            break;
        case 122:
            if (actor->lighting.frame < 12) {
                addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
                actor->slideSpeed *= 0.94f;
            }
            actor->events = actor->type->eventLists[12];
        }
    }
    playFrameEvents(actor, actor->events);
    stepGuardChain(actor);
}
