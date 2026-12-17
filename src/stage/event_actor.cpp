#include "audio.h"
#include "camera_control.h"
#include "enemy.h"
#include "mission_event.h"
#include "model_channel.h"
#include "model_draw.h"
#include "pause.h"
#include "player_frame.h"
#include "stage_control.h"

void drawEventActor(void *task)
{
    Actor *actor = (Actor *)task;
    if (actor->enemyGroup == 1)
        updateStage(actor);
    if ((actor->eventFlags & EventModelReady) && (actor->eventFlags & ShowEventActor))
        drawActorModel(&actor->lighting, 2);
}

#define LOAD_ACTOR_TRACK() \
    actor->relativeDelay = 0; \
    actor->nextCommand = 0; \
    eventCutTrack(&actor->eventScript, actor->actorCut, actor->enemyGroup)

#define DRAW_ACTOR(mode) \
    if (actor->eventFlags & EventModelReady) { \
        if (!(actor->eventFlags & FreezeEventMotion)) \
            advanceModelAnimation(&actor->lighting); \
        if (actor->eventFlags & ShowEventActor) { \
            if (actor->eventFlags & HideEventShadow) \
                actor->lighting.flags |= 0x80; \
            else \
                actor->lighting.flags &= ~0x80; \
            drawActorModel(&actor->lighting, mode); \
        } \
    }

void updateEventPlayer(void *task)
{
    Actor *actor = (Actor *)task;
    if (actor->enemyGroup == 1) {
        updateStage(actor);
        updateActorTimers(actor);
    }
    if (missionFlags & SceneStarting)
        return;
    if (!(missionFlags & SceneRunning)) {
        actor->update = waitForMission;
        actor->alternate = waitForMission;
        return;
    }
    switch (actor->eventPhase) {
    case 0:
        if (!(missionFlags & SceneRunning))
            return;
        if (actor->statusFlags & StatusDisguised)
            actor->wasDisguised = 1;
        else
            actor->wasDisguised = 0;
        if (actor->enemyGroup == 1)
            actor->eventEquipment = 1;
        else
            actor->eventEquipment = 0;
        actor->eventFlags = 0;
        actor->alternate = drawEventActor;
        actor->lighting.viewDetail[0] = 0x80;
        actor->actorCut = 0;
        actor->relativeDelay = 0;
        actor->nextCommand = 0;
        actor->firstProp = 0;
        actor->secondProp = 0;
        actor->propLight = 0;
        actor->speechFlags = 0;
        actor->mouthKey = 0;
        actor->speechData = 0;
        setModelLights(&actor->lighting, 0, 0, 1, 0, 0);
        eventCutTrack(&actor->eventScript, actor->actorCut, actor->enemyGroup);
        copyVector(&actor->beforeEventPosition, &actor->lighting.position);
        copyVector(&actor->beforeEventRotation, &actor->lighting.rotation);
        ++actor->eventPhase;
    case 1:
        // A disguise can expire while the actor is under script control.
        if (actor->enemyGroup == 1 && actor->wasDisguised == 1 && !(actor->statusFlags & StatusDisguised)) {
            actor->wasDisguised = 0;
            if (actor->eventEquipment & 1) {
                setAttachmentVisibility(&actor->lighting, 1, 0);
                actor->lighting.renderFlags &= ~0x80000000;
            } else {
                actor->lighting.renderFlags |= 0x80000000;
            }
            if (actor->eventEquipment & 2)
                actor->lighting.renderFlags |= 0x1000;
            else
                actor->lighting.renderFlags &= ~0x1000;
        }
        if (missionFlags & WaitForSceneData)
            return;
        if ((missionFlags & SceneChoice) || (missionFlags & HoldScene)) {
            if (actor->actorCut != eventCut) {
                actor->actorCut = eventCut;
                stopChannel((unsigned char)actor->enemyGroup);
                if (actor->speechFlags & SpeechActive)
                    actor->speechFlags = 0;
                playModelChannel(&actor->lighting, Mouth, 2, 0);
                actor->actorCut = eventCut;
                LOAD_ACTOR_TRACK();
                processActorTrack(actor);
            }
            DRAW_ACTOR(2);
            return;
        }
        if (actor->actorCut != eventCut) {
            actor->actorCut = eventCut;
            if (actor->actorCut >= eventCutCount) {
                ++actor->eventPhase;
            } else {
                LOAD_ACTOR_TRACK();
            }
        }
        processActorTrack(actor);
        updateEventMouth(actor);
        DRAW_ACTOR(0x802);
    }
}

void resumeEventActor(void *task)
{
    Actor *actor = (Actor *)task;
    if (!(missionFlags & SceneEnding)) {
        if (actor->eventFlags & ResumeActor) {
            copyVector(&actor->lighting.origin, &actor->lighting.position);
            copyVector(&actor->previousPosition, &actor->lighting.position);
            copyVector(&actor->stagePosition, &actor->lighting.position);
            copyVector(&actor->position, &actor->lighting.position);
            actor->animation = 10000;
            actor->updateAction = (ActorAction)10000;
            if (actor->eventFlags & ResumeStanding) {
                actor->combatFlags &= ~0x8000;
                playActorAnimation(actor, 12, 0);
                setActorAction(actor, 3);
            } else {
                actor->combatFlags |= 0x8000;
                playActorAnimation(actor, 0, 0);
                setActorAction(actor, 0);
            }
            if (actor->enemyGroup == 1) {
                actor->viewHeading = actor->lighting.rotation.y;
                changeCameraMode(actor->playerIndex, actor->cameraMode, 0, &actor->stagePosition,
                                 actor->viewHeading, 0, 1);
                requestCheckpoint();
            }
            actor->update = actor->normalUpdate;
            actor->alternate = actor->normalAlternate;
        } else {
            actor->update = waitForMission;
            actor->alternate = waitForMission;
        }
    }
}

void waitForMission(void *task)
{
    Actor *actor = (Actor *)task;
    if (enemyShutdown) {
        destroyEnemy(actor);
        return;
    }
    if (actor->enemyGroup == 1)
        updateStage(actor);
    if (missionFlags & SceneRunning) {
        actor->update = updateEventPlayer;
        actor->eventPhase = 0;
    }
}
