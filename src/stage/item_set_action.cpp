#include "item_use.h"
#include "item_actions.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent charmEvents[] = {
    {36, FrameSound, 67, 0}, {102, FrameSound, 47, 0}, {-1, FrameEnd, ~0u, ~0u}
};
// The prayer has no terminator of its own. After frame 20 the
// event reader sees the charm's frame 10, already in the past.
DATA_SECTION ActorFrameEvent ayamePrayerEvents[] = {
    {2, FrameSound, 58, 0}, {20, FrameSound, 0xc65, 0}, {10, FrameSound, 67, 0},
    {110, FrameSound, 47, 0}, {-1, FrameEnd, ~0u, ~0u}
};

// These four callbacks wait one update between spawning and checking
// the motion frame. The rice marker checks on the first update too.
#define SET_ITEM_CALLBACK(name, id)                                         \
    void name(Actor *actor) {                                               \
        switch (actor->phase) {                                             \
        case 0:                                                             \
            actor->flags |= 32;                                             \
            playActorAnimation(actor, 157, actor->itemMotion.blendFrames);    \
            actor->interactionItem = spawnItem(actor, id, 0);               \
            actor->interactionItem->flags |= ItemCulled;                    \
            ++actor->phase;                                                 \
            break;                                                          \
        case 1:                                                             \
            if (actor->lighting.frame >= 32) {                              \
                actor->interactionItem->flags &= ~ItemCulled;               \
                ++actor->phase;                                             \
            }                                                               \
        case 2:                                                             \
            if (actor->flags & AnimationEnded)                              \
                finishActorAction(actor, 44);                               \
        }                                                                   \
    }

SET_ITEM_CALLBACK(useFireworks, 42)
SET_ITEM_CALLBACK(useMine, 10)
SET_ITEM_CALLBACK(useTrap, 41)
SET_ITEM_CALLBACK(usePowderBox, 50)

void useColoredRice(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        playActorAnimation(actor, 157, actor->itemMotion.blendFrames);
        actor->interactionItem = spawnItem(actor, 13, 0);
        actor->interactionItem->flags |= ItemCulled;
        ++actor->phase;
    case 1:
        if (actor->lighting.frame >= 32) {
            actor->interactionItem->flags &= ~ItemCulled;
            ++actor->phase;
        }
    case 2:
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, 44);
    }
}

void useCharm(Actor *actor)
{
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        playActorAnimation(actor, 218, actor->itemMotion.blendFrames);
        actor->interactionItem = spawnItem(actor, 43, 0);
        animation = &actor->animations[actor->animation];
        switch (animation->modelId) {
        default:
            actor->itemMotion.releaseFrame = 102;
            actor->events = charmEvents;
            break;
        case 6:
            actor->itemMotion.releaseFrame = 110;
            actor->events = ayameCharmEvents;
        }
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= actor->itemMotion.releaseFrame) {
            retireHeldItem(actor);
            createKekkaiContact(actor);
            ++actor->phase;
        }
    case 2:
        playFrameEvents(actor, actor->events);
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, 78);
    }
}
