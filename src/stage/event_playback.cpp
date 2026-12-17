#include "audio.h"
#include "debug_text.h"
#include "fade.h"
#include "linkage.h"
#include "mission_event.h"
#include "screen.h"
#include "settings.h"
#include "stage.h"

DATA_SECTION unsigned *captionGroup = 0;
DATA_SECTION unsigned captionLines = 0;
DATA_SECTION float eventOrigin[3] = {};
DATA_SECTION unsigned char sceneOptions[3] = {};
DATA_SECTION short eventCutCount = 0;
DATA_SECTION int previousEventFrame = 0;

enum PlaybackFlag { ShowCaptions = 2, StartHeld = 8 };

#define HEADER ((SceneHeader *)eventScene)
#define START_CUT(index) \
    manager->duration = (short)eventCutTrack(&manager->commands, index, 0); \
    manager->elapsed = 0; \
    manager->rateStep = 0; \
    manager->frame = 0; \
    manager->relativeDelay = 0; \
    manager->nextCommand = 0

#define DRAW_CAPTIONS(dx, dy, size) \
    if ((manager->flags & ShowCaptions) && captionsEnabled) { \
        if (releaseLanguage != Japanese) { \
            setTextMode(0); \
            if (manager->top.text) \
                drawColoredText(manager->top.x + dx, manager->top.y, manager->top.text, size, 0x80808080); \
            if (manager->bottom.text) \
                drawColoredText(manager->bottom.x + dx, manager->bottom.y - dy, manager->bottom.text, size, 0x80808080); \
        } else { \
            if (manager->top.text) \
                drawWideText(manager->top.x + dx, manager->top.y, (const unsigned short *)manager->top.text, 3); \
            if (manager->bottom.text) \
                drawWideText(manager->bottom.x + dx, manager->bottom.y - dy, (const unsigned short *)manager->bottom.text, 3); \
        } \
    }

void playEvent(void *task)
{
    EventManager *manager = (EventManager *)task;
    eventState = 8;
    if (releaseEvent(manager))
        return;
    switch (manager->phase) {
    case 0:
        if (eventCaptions) {
            captionGroup = (unsigned *)(eventCaptions + 16);
            if ((unsigned)stageEventIndex < captionCount) {
                captionGroup += stageEventIndex;
                captionGroup = (unsigned *)(eventCaptions + *captionGroup);
                captionLines = *captionGroup;
            } else {
                captionGroup = 0;
            }
        }
        eventOrigin[0] = HEADER->origin[0];
        eventOrigin[1] = HEADER->origin[1];
        eventOrigin[2] = HEADER->origin[2];
        manager->endA = HEADER->endA;
        manager->endB = HEADER->endB;
        manager->branching = HEADER->branching;
        manager->skipCut = HEADER->skipCut;
        if (manager->endA > manager->endB)
            manager->lastCut = manager->endA;
        else
            manager->lastCut = manager->endB;
        sceneOptions[0] = HEADER->options[0];
        sceneOptions[1] = HEADER->options[1];
        sceneOptions[2] = HEADER->options[2];
        manager->unknown12a = 0;
        manager->focalLength = 800.0f;
        manager->cuts = HEADER->cuts;
        manager->cut = 0;
        manager->flags = 0;
        manager->propState[0] = 0;
        manager->propState[1] = 0;
        manager->propState[2] = 0;
        manager->propState[3] = 0;
        eventCutCount = manager->cuts;
        previousEventFrame = -1;
        manager->relativeDelay = 0;
        manager->elapsed = 0;
        manager->rateStep = 0;
        manager->frame = 0;
        manager->nextCommand = 0;
        manager->top.text = 0;
        manager->bottom.text = 0;
        manager->cameraData = 0;
        manager->duration = (short)eventCutTrack(&manager->commands, manager->cut, 0);
        processEventCommands(task);
        eventFrame = (short)manager->frame;
        moveEventCamera(task);
        loadEventLights(manager);
        drawEventImage();
        ++manager->phase;
        break;
    case 1:
        missionFlags &= ~SceneStarting;
        if (manager->cut == manager->lastCut) {
            drawEventBlackout(manager);
            if (!manager->frame)
                startFade(0, ToBlack);
        }
        if (missionFlags & WaitForSceneData) {
            drawEventBlackout(manager);
            if (manager->ready) {
                missionFlags &= ~WaitForSceneData;
                manager->frame = manager->duration;
            } else {
                break;
            }
        }
        eventCut = manager->cut;
        previousEventFrame = manager->frame;
        updateEventChoice(manager);
        if ((missionFlags & SceneChoice) || (missionFlags & HoldScene)) {
            moveEventCamera(task);
            loadEventLights(manager);
            DRAW_CAPTIONS(0, 0, 0)
            break;
        }

        // The clock counts 60 Hz frames. At 50 Hz each fifth tick
        // advances twice.
        if (gameFlags & Timing50Hz) {
            if (manager->rateStep == 4) {
                manager->rateStep = 0;
                manager->elapsed += 2;
            } else {
                ++manager->rateStep;
                ++manager->elapsed;
            }
        } else {
            ++manager->elapsed;
        }
        manager->frame = manager->elapsed;
        if (manager->frame >= manager->duration) {
            if (missionFlags & ChangeCut) {
                missionFlags &= ~ChangeCut;
                manager->cut = manager->nextCut;
            } else {
                ++manager->cut;
            }
            if (manager->cut >= manager->lastCut + 1) {
                missionFlags |= SceneEnding;
                drawEventBlackout(manager);
                ++manager->phase;
                break;
            }
            START_CUT(manager->cut);
        }

        if (releasedButtons[0] & Start)
            manager->flags &= ~StartHeld;
        if ((heldButtons[0] & Start) && !(manager->flags & StartHeld)) {
            manager->flags |= StartHeld;
            drawEventBlackout(manager);
            if (missionFlags & ShowSceneImage) {
                missionFlags &= ~ShowSceneImage;
                stopChannel(17);
                playChannelEffect(39, 1, MaxVolume, MaxVolume);
            }
            manager->flags &= ~ShowCaptions;
            manager->top.text = 0;
            manager->bottom.text = 0;
            // A branch can require a stop at the choice before the
            // player is allowed to skip the rest of the scene.
            if (!manager->branching || eventCut > manager->skipCut) {
                missionFlags |= SceneEnding;
                eventCut = manager->lastCut;
                START_CUT(eventCut);
                previousEventFrame = 0;
                processEventCommands(task);
                startFade(0, ToBlack);
                ++manager->phase;
                break;
            }
            if (eventCut < manager->skipCut)
                manager->cut = manager->skipCut;
            else
                manager->cut = manager->lastCut;
            START_CUT(manager->cut);
            if (manager->cut == manager->lastCut)
                previousEventFrame = 0;
            else
                previousEventFrame = -1;
        }
        processEventCommands(task);
        eventFrame = (short)manager->frame;
        if (!eventCameraStep) {
            previousEventCamera[0] = FLOAT_COMPONENT(eventCamera[0]);
            previousEventCamera[1] = FLOAT_COMPONENT(eventCamera[1]);
            previousEventCamera[2] = FLOAT_COMPONENT(eventCamera[2]);
        } else {
            --eventCameraStep;
        }
        moveEventCamera(task);
        loadEventLights(manager);
        DRAW_CAPTIONS(8, 2, 9)
        drawEventImage();
        break;
    case 2:
        eventCut = manager->cut;
        ++stageEventIndex;
        if (missionFlags & EndMissionAfterScene) {
            drawEventBlackout(manager);
            manager->phase = 0;
            manager->update = exitEvent;
            break;
        }
        manager->phase = 0;
        startFade(0, ToBlack);
        manager->update = finishEvent;
        manager->alternate = 0;
        drawEventBlackout(manager);
        eventCamera[0] = 0.0f;
        eventCamera[1] = 0.0f;
        eventCamera[2] = 0.0f;
        previousEventCamera[0] = 0.0f;
        previousEventCamera[1] = 0.0f;
        previousEventCamera[2] = 0.0f;
    }
    updateEventMusic();
}

#undef DRAW_CAPTIONS
#undef START_CUT
#undef HEADER
