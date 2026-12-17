#include "civilian.h"

// The script input is a bit mask. Resolve only the first gesture requested.
#define GESTURE(clip, blend, lock)             \
    setActorAction(actor, 3);                  \
    playActorAnimation(actor, clip, blend);    \
    actor->combatFlags |= lock;               \
    actor->phase = 4;                         \
    changed = 1

int tryCivilianGesture(Actor *actor)
{
    int changed = 0;
    if (actor->buttons & Back) {
        int bit = randomBelow(13) + 19;
        actor->buttons |= 1u << bit;
    }
    if (actor->buttons & LeftThumb) {
        setActorAnchors(actor, 0);
        setActorAction(actor, 0);
        actor->combatFlags |= CivilianTransition;
        changed = 1;
    } else if (actor->buttons & 0x8000000) {
        GESTURE(1, 8, InhibitPatrolAction);
    } else if (actor->buttons & 0x80000000) {
        GESTURE(164, 10, CivilianTransition);
    } else if (actor->buttons & 0x10000000) {
        setActorAction(actor, 3);
        playActorAnimation(actor, 165, 12);
        playModelChannel(&actor->lighting, 0, 7, 0);
        playModelChannel(&actor->lighting, 1, 6, 0);
        actor->combatFlags |= InhibitPatrolAction;
        actor->phase = 4;
        changed = 1;
    } else if (actor->buttons & 0x20000000) {
        setActorAction(actor, 3);
        playActorAnimation(actor, 166, 12);
        playModelChannel(&actor->lighting, 0, 7, 0);
        playModelChannel(&actor->lighting, 1, 2, 0);
        actor->combatFlags |= CivilianTransition;
        actor->phase = 4;
        changed = 1;
    } else if (actor->buttons & 0x80000000) {
        // The original tests this bit twice. The first branch wins.
        GESTURE(164, 10, CivilianTransition);
    } else if (actor->buttons & 0x80000) {
        GESTURE(167, 12, InhibitPatrolAction);
    } else if (actor->buttons & 0x100000) {
        GESTURE(168, 12, InhibitPatrolAction);
    } else if (actor->buttons & 0x200000) {
        GESTURE(169, 12, InhibitPatrolAction);
    } else if (actor->buttons & 0x400000) {
        GESTURE(170, 12, InhibitPatrolAction);
    } else if (actor->buttons & 0x800000) {
        GESTURE(171, 12, InhibitPatrolAction);
    } else if (actor->buttons & 0x1000000) {
        GESTURE(172, 10, CivilianTransition);
    }
    return changed;
}

#undef GESTURE
