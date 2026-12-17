#include "player_frame.h"
#include "player_load.h"
#include "enemy.h"
#include "model_frame.h"
#include "revival.h"
#include "scene_actor.h"
#include "session_packet.h"
#include "stage_control.h"

#define FRAME_ATTACHMENT playerFrames[actor->playerIndex][viewPlaybackFrame].attachment

void updateClientPlayer(void *data)
{
    Actor *actor = (Actor *)data;
    int pad = 0;
    requestMode12Action(actor);
    if (controlLocks & (1 << pad)) {
        actor->pressedButtons = 0;
        actor->recentButtons = 0;
        actor->buttons = 0;
        actor->stickSpeed = 0;
        actor->stickAxes.all = 0x04040404;
        recordPlayerInput();
        if (playerFramesReady)
            ++playersPlayed;
    } else {
        actor->buttons = remapButtons(stickButtons[pad], pad);
        actor->recentButtons = remapButtons(recentStickButtons[pad], pad);
        actor->pressedButtons = remapButtons(stickPressed[pad], pad);
        actor->stickSpeed = stickSpeed[pad];
        actor->stickAxes.all = sticks[pad].all;
        if (suppressMenuRepeat() && actor->playerIndex == 1) {
            actor->pressedButtons = 0;
            actor->recentButtons = 0;
            actor->buttons = 0;
            actor->stickSpeed = 0;
            actor->stickAxes.all = 0x04040404;
            pressedButtons[pad] = 0;
            menuButtons[pad] = 0;
        }
    }
    if (sessionSignals() & (64 << actor->playerIndex)) {
        requestActorAction(actor, 4);
        clearSessionSignal(64 << actor->playerIndex);
    }
    if (remotePlayback || jointPlayback)
        playPlayerFrame(actor->playerIndex);
    updateActorAnimation(actor);
    updateActorPosition(actor);
    if (!(actor->flags & ActorRemoved)) {
        actor->lighting.position.w = 1;
        updateActorLights(actor);
        if (actor->lighting.flags & 0x20000)
            drawActorModel(&actor->lighting, 0x3002);
        else
            drawActorModel(&actor->lighting, 2);
        if (FRAME_ATTACHMENT & 0x8000)
            queueRemoteEffect(&actor->lighting, FRAME_ATTACHMENT & 0x7fff);
    }
    if (!actor->playerIndex)
        updateStage(actor);
    updateActorTimers(actor);
}

void redrawClientPlayer(void *data)
{
    Actor *actor = (Actor *)data;
    updateActorLights(actor);
    if (actor->lighting.flags & 0x20000)
        drawActorModel(&actor->lighting, 0x3002);
    else
        drawActorModel(&actor->lighting, 2);
    if (FRAME_ATTACHMENT & 0x8000)
        queueRemoteEffect(&actor->lighting, FRAME_ATTACHMENT & 0x7fff);
    if (!actor->playerIndex)
        updateStage(actor);
}
