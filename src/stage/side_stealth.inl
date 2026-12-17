#ifdef FROM_LEFT
void leftStealth(Actor *actor)
#else
void rightStealth(Actor *actor)
#endif
{
    StealthMotion *motion = &actor->stealth;
    Actor *victim;
    (void)motion;
    switch (actor->phase) {
    case 0:
#ifdef FROM_LEFT
        actor->stealth.animation = 89;
        actor->stealth.restoreHeading = 1;
        actor->shotId = 3;
        actor->landingBlend = 14;
#else
        actor->stealth.animation = 91;
        actor->stealth.restoreHeading = 1;
        actor->shotId = 2;
        actor->landingBlend = 15;
#endif
        actor->phaseFrame = 0;
        switch (actor->type->character) {
#ifdef FROM_LEFT
        default: KILL_TIMING(rikimaruLeftKill, 0);
        case Ayame: KILL_TIMING(ayameLeftKill, -1.0471976f);
        case Tesshu: KILL_TIMING(tesshuLeftKill, 0);
#else
        default: KILL_TIMING(rikimaruRightKill, 0);
        case Ayame: KILL_TIMING(ayameRightKill, 0.9948377f);
        case Tesshu: KILL_TIMING(tesshuRightKill, 0);
#endif
        }
        victim = actor->stealth.other;
        victim->lighting.rotation.y = headingXZ(actor->stagePosition.x - victim->stagePosition.x,
                                                actor->stagePosition.z - victim->stagePosition.z);
#ifdef FROM_LEFT
        victim->lighting.rotation.y = wrapAngle(victim->lighting.rotation.y - 1.5707964f);
#else
        victim->lighting.rotation.y = wrapAngle(victim->lighting.rotation.y + 1.5707964f);
#endif
        actor->lighting.rotation.y = victim->lighting.rotation.y;
        actor->flags |= 0x100;
#ifdef FROM_LEFT
        actor->viewHeading = wrapAngle(actor->lighting.rotation.y + 1.5707964f);
#else
        actor->viewHeading = wrapAngle(actor->lighting.rotation.y - 1.5707964f);
#endif
        break;
    case 1: case 2:
        if (actor->events)
            playFrameEvents(actor, actor->events);
    }
    stepGroundStealth(actor);
}
