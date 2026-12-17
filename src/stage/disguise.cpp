#include "item_use.h"
#include "camera_control.h"
#include "linkage.h"
#include "screen.h"
#include "timed_flash.h"

DATA_SECTION ActorFrameEvent tesshuScrollEvents[] = {
    {24, FrameSound, 67, 0}, {92, FrameSound, 9, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION unsigned short rikimaruDisguises[31][4] = {
    {32, 29, 32, 29},
    {39, 39, 39, 39},
    {35, 35, 36, 36},
    {32, 32, 69, 69},
    {39, 39, 39, 39},
    {40, 40, 42, 42},
    {46, 46, 59, 59},
    {54, 54, 54, 54},
    {45, 39, 39, 45},
    {45, 39, 39, 45},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 29, 69, 70},
    {61, 61, 62, 62},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {104, 104, 104, 104},
    {39, 52, 39, 52},
};

DATA_SECTION unsigned short ayameDisguises[31][4] = {
    {37, 37, 69, 69},
    {32, 32, 32, 32},
    {36, 36, 36, 36},
    {32, 32, 69, 69},
    {52, 52, 39, 39},
    {40, 40, 42, 42},
    {46, 46, 59, 59},
    {54, 54, 54, 54},
    {45, 39, 39, 45},
    {45, 39, 39, 45},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 29, 69, 70},
    {61, 61, 62, 62},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 29, 69, 70},
    {104, 104, 104, 104},
    {32, 105, 32, 105},
};

DATA_SECTION unsigned short tesshuDisguises[31][4] = {
    {32, 29, 32, 29},
    {39, 39, 39, 39},
    {35, 35, 35, 35},
    {32, 32, 32, 32},
    {32, 32, 36, 36},
    {32, 32, 36, 36},
    {46, 46, 59, 59},
    {54, 54, 54, 54},
    {45, 45, 45, 45},
    {45, 45, 45, 45},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 29, 69, 70},
    {61, 61, 62, 62},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 32, 32, 32},
    {32, 29, 69, 70},
    {104, 105, 104, 105},
    {32, 105, 32, 105},
};

int isSecondStageEvent()
{
    if (stageEventIndex == 2)
        return 1;
    return 0;
}

#define SELECT_SCROLL_EVENTS()                                               \
    action = &actor->animations[actor->animation];                            \
    switch (action->modelId) {                                               \
    default: actor->events = charmEvents; break;                             \
    case 9: actor->events = tesshuScrollEvents; break;                        \
    case 6: actor->events = ayameCharmEvents;                                \
    }

void useDisguise(Actor *actor)
{
    unsigned short appearance;
    ActorAnimation *action;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = StateDisguise;
        actor->flags |= 32;
        playActorAnimation(actor, 218, actor->itemMotion.blendFrames);
        actor->interactionItem = spawnItem(actor, actor->actionItemCode - ItemCodeBase, 0);
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        SELECT_SCROLL_EVENTS();
        break;
    case 1:
        playFrameEvents(actor, actor->events);
        if (actor->flags & AnimationEnded) {
            spawnChangeEffect(&actor->lighting.position, gameFlags & Timing50Hz ? 75 : 90);
            actor->lighting.flags |= 0x1000;
            ++actor->phase;
            startTimedFlash(4, 10);
            retireHeldItem(actor);
        }
        break;
    case 2:
        switch (actor->type->appearance) {
        default:
            switch (currentStage) {
            case 2:
                if (isSecondStageEvent())
                    appearance = rikimaruDisguises[currentStage][randomBelow(2) + 2];
                else
                    appearance = rikimaruDisguises[currentStage][randomBelow(2)];
                break;
            default:
                appearance = rikimaruDisguises[currentStage][randomBelow(4)];
            }
            break;
        case 6:
            appearance = ayameDisguises[currentStage][randomBelow(4)];
            break;
        case 9:
            appearance = tesshuDisguises[currentStage][randomBelow(4)];
        }
        setActorAppearance(&actor->lighting, appearance);
        actor->appearanceTimer = gameFlags & Timing50Hz ? 1000 : 1200;
        actor->statusFlags |= StatusDisguised;
        actor->scrollDelay = gameFlags & Timing50Hz ? 25 : 30;
        ++actor->phase;
        break;
    case 3:
        if (--actor->scrollDelay < 0) {
            actor->lighting.motionFlags &= ~1;
            finishActorAction(actor, 78);
        }
    }
}

void useKaryuScroll(Actor *actor)
{
    ActorAnimation *action;
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        playActorAnimation(actor, 218, actor->itemMotion.blendFrames);
        actor->interactionItem = spawnItem(actor, 15, 0);
        action = &actor->animations[actor->animation];
        switch (action->modelId) {
        default: actor->itemMotion.releaseFrame = 102; break;
        case 6: actor->itemMotion.releaseFrame = 110;
        }
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= actor->itemMotion.releaseFrame) {
            retireHeldItem(actor);
            createKaryuContact(actor);
            shakeCamera(-1, 1, 0, &actor->stagePosition);
            ++actor->phase;
        }
    case 2:
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, 78);
    }
}

void useCamouflageScroll(Actor *actor)
{
    ActorAnimation *action;
    TimedFlash *effect;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = StateConcealed;
        actor->flags |= 32;
        playActorAnimation(actor, 218, actor->itemMotion.blendFrames);
        actor->interactionItem = spawnItem(actor, 17, 0);
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        SELECT_SCROLL_EVENTS();
        break;
    case 1:
        playFrameEvents(actor, actor->events);
        if (actor->flags & AnimationEnded) {
            spawnChangeEffect(&actor->lighting.position, gameFlags & Timing50Hz ? 75 : 90);
            actor->lighting.flags |= 0x20000;
            actor->fadeTimer = gameFlags & Timing50Hz ? 750 : 900;
            actor->statusFlags |= StatusCamouflaged;
            actor->scrollDelay = gameFlags & Timing50Hz ? 25 : 30;
            effect = startTimedFlash(4, 10);
            retireHeldItem(actor);
            ++actor->phase;
        }
        break;
    case 2:
        if (--actor->scrollDelay < 0) {
            actor->lighting.motionFlags &= ~1;
            finishActorAction(actor, 78);
        }
    }
}
