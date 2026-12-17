#include "item_use.h"
#include "item_actions.h"

#define RELEASE_FRAME(standard, model6, model9)                         \
    switch (animation->modelId) {                                      \
    default: actor->itemMotion.releaseFrame = standard; break;          \
    case 6: actor->itemMotion.releaseFrame = model6; break;             \
    case 9: actor->itemMotion.releaseFrame = model9;                    \
    }

void useDogWhistle(Actor *actor)
{
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        animation = &actor->animations[102];
        RELEASE_FRAME(37, 32, 38);
        actor->itemMotion.animation = 102;
        actor->itemMotion.item = 24;
        actor->landingBlend = 42;
    }
    tossHandItem(actor);
}

void useScroll51(Actor *actor)
{
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        animation = &actor->animations[102];
        RELEASE_FRAME(35, 32, 38);
        actor->itemMotion.animation = 102;
        actor->itemMotion.showFrame = 16;
        actor->itemMotion.side = 0;
        actor->itemMotion.item = 51;
        actor->landingBlend = 42;
    }
    tossHandItem(actor);
}

// Keep the animation and side chosen by the wall or ceiling handler.
#define THROW_FROM_COVER()                                                     \
    if (actor->stateFlags & StateOnWall) {                                     \
        actor->itemMotion.showFrame = 12;                                      \
        switch (animation->modelId) {                                          \
        default: actor->itemMotion.releaseFrame = 28; break;                    \
        case 6:                                                                \
            actor->itemMotion.releaseFrame = actor->itemMotion.animation == 151 ? 33 : 31; \
        }                                                                      \
    } else if (actor->stateFlags & StateOnCeiling) {                           \
        actor->itemMotion.showFrame = 20;                                      \
        actor->itemMotion.releaseFrame = 42;                                   \
    }

void useGrenade(Actor *actor)
{
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        animation = &actor->animations[102];
        THROW_FROM_COVER()
        else {
            RELEASE_FRAME(39, 32, 40);
            // This second assignment also overwrites model 9's frame 40.
            actor->itemMotion.releaseFrame = animation->modelId == 6 ? 32 : 39;
            actor->itemMotion.showFrame = 16;
            actor->itemMotion.animation = 102;
            actor->itemMotion.side = 0;
        }
        actor->itemMotion.item = 9;
        actor->landingBlend = 42;
    }
    throwHandItem(actor);
}

void useSmokeBomb(Actor *actor)
{
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        animation = &actor->animations[102];
        THROW_FROM_COVER()
        else {
            RELEASE_FRAME(37, 33, 39);
            actor->itemMotion.animation = 102;
            actor->itemMotion.showFrame = 16;
            actor->itemMotion.side = 0;
        }
        actor->itemMotion.item = 11;
        actor->landingBlend = 42;
    }
    throwHandItem(actor);
}

void useFlashBomb(Actor *actor)
{
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        animation = &actor->animations[102];
        THROW_FROM_COVER()
        else {
            RELEASE_FRAME(37, 33, 39);
            actor->itemMotion.animation = 102;
            actor->itemMotion.showFrame = 16;
            actor->itemMotion.side = 0;
        }
        actor->itemMotion.item = 59;
        actor->landingBlend = 42;
    }
    throwHandItem(actor);
}

void usePoisonedRice(Actor *actor)
{
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        animation = &actor->animations[102];
        THROW_FROM_COVER()
        else {
            RELEASE_FRAME(37, 32, 40);
            actor->itemMotion.animation = 102;
            actor->itemMotion.showFrame = 16;
            actor->itemMotion.side = 0;
        }
        actor->itemMotion.item = 12;
        actor->landingBlend = 42;
    }
    throwHandItem(actor);
}

void useCaltrop(Actor *actor)
{
    ItemMotion *motion = &actor->itemMotion;
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        animation = &actor->animations[156];
        if (actor->stateFlags & StateOnWall) {
            if (animation->modelId == 6)
                motion->releaseFrame = motion->animation == 151 ? 29 : 31;
            else
                motion->releaseFrame = 28;
        } else if (actor->stateFlags & StateOnCeiling) {
            actor->itemMotion.showFrame = 20;
            actor->itemMotion.releaseFrame = 42;
        } else {
            motion->releaseFrame = animation->modelId == 6 ? 26 : 28;
            motion->animation = 156;
            motion->side = 0;
        }
        actor->caltrops = createCaltropGroup(actor, &actor->lighting, motion->side);
        playActorAnimation(actor, motion->animation, actor->itemMotion.blendFrames);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= motion->releaseFrame) {
            playActorSound(40, actor);
            if (actor->caltrops) {
                actor->caltrops->released = 1;
                ++actor->phase;
            }
        }
    case 2:
        if (actor->flags & AnimationEnded) {
            switch (motion->side) {
            case 0:
                finishActorAction(actor, 43);
                break;
            case 1: case 2:
                actor->flags &= ~32;
                playActorAnimation(actor, motion->resumeAnimation, 16);
                setActorAction(actor, motion->resumeAction);
                actor->phase = motion->resumeState;
                break;
            case 8:
                playActorAnimation(actor, motion->resumeAnimation, 0);
                setActorAction(actor, 22);
                actor->phase = motion->resumeState;
            }
        }
    }
}
