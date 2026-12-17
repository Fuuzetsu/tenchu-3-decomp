#include "skill_actions.h"
#include "item_manager.h"
#include "linkage.h"
#include "screen.h"
#include "send_effect.h"

DATA_SECTION ActorFrameEvent enrageEvents[] = {
    {117, FrameSound, 58, 0}, {117, FrameVoice, 16, 0}, {-1, FrameEnd, ~0u, ~0u}
};

void tesshuAnimalCall(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        playActorAnimation(actor, 128, 4);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame > 32) {
            playItemAlert(actor, actor->playerIndex);
            ++actor->phase;
            break;
        }
        if (!(actor->buttons & LeftTrigger)) {
            resetActorAction(actor, 4, 4);
            break;
        }
    case 2:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 135, 0);
            setActorAction(actor, 16);
        }
    }
}

void enrageAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0;
        actor->flags |= 32;
        actor->cameraMode = 0;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 172, 4);
        startActorDrop(actor);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= 119) {
            actor->enrageTime = (gameFlags & Timing50Hz ? 50 : 60) * 10;
            ++actor->phase;
            if (onlineSessionActive() && isSessionHost()) {
                LongEffect event;
                memset(&event, 0, sizeof(event));
                event.type = 7;
                event.option = actor->playerIndex;
                event.value[3] = actor->enrageTime;
                recordEffect(&event, 1);
            }
        }
    case 2:
        playFrameEvents(actor, enrageEvents);
        switch (stepJumpDrop(actor, 10, 0.2f)) {
        case 1:
            finishActorDrop(actor);
            releaseHorizontalAnchors(actor);
            resetActorAction(actor, 0, 0);
            break;
        case 2:
            setActorAction(actor, 28);
        }
    }
}
