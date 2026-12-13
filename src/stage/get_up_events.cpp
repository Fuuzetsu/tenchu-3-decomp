#include "actor_events.h"
#include "enemy.h"
#include "knockdown.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent getUpDefault[] = {{-1, FrameEnd, ~0u, ~0u}};
DATA_SECTION ActorFrameEvent getUpClip54[] = {{-1, FrameEnd, ~0u, ~0u}};
DATA_SECTION ActorFrameEvent getUpClip37[] = {{37, FrameSound, 24}, {-1, FrameEnd, ~0u, ~0u}};
DATA_SECTION ActorFrameEvent getUpClip38[] = {{16, FrameSound, 24}, {-1, FrameEnd, ~0u, ~0u}};

void selectGetUpEvents(Actor *actor)
{
    ActorAnimation *motion = &actor->animations[actor->animation];
    switch (motion->offset) {
    default:
        actor->events = getUpDefault;
        break;
    case 54:
        actor->events = getUpClip54;
        break;
    case 37:
        actor->events = getUpClip37;
        break;
    case 38:
        actor->events = getUpClip38;
        break;
    }
}

void recoverEnemyAlert(Actor *actor)
{
    if (!isPlayerActor(actor) && actor->health >= 1 && (actor->alertState & 4) &&
        (!enemyMode || enemyMode == 3)) {
        actor->alertState = 2;
        actor->behaviorTimer = 0;
    }
}
