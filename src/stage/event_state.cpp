#include "block_pool.h"
#include "linkage.h"
#include "mission_event.h"
#include "save.h"
#include "settings.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_transition.h"

DATA_SECTION EventImagePart eventImageParts[24] = {};
DATA_SECTION unsigned short eventState = 0;
DATA_SECTION short eventCut = 0;
DATA_SECTION unsigned short eventRequests = 0;
DATA_SECTION unsigned eventCapacity = 0;
DATA_SECTION unsigned short eventCameraStep = 0;
DATA_SECTION float eventCamera[3] = {};
DATA_SECTION float previousEventCamera[3] = {};
DATA_SECTION unsigned short eventMask = 0;
DATA_SECTION short eventDelay = 0;
DATA_SECTION signed char eventReady = 0;
DATA_SECTION signed char stageSwapCount = 0;
DATA_SECTION unsigned short eventFlags = 0;
DATA_SECTION short eventFrame = 0;
DATA_SECTION unsigned char *eventScene = 0;
DATA_SECTION unsigned char *eventCaptions = 0;
DATA_SECTION unsigned char eventRoute[4] = {};
DATA_SECTION unsigned short captionsEnabled = 0;
DATA_SECTION unsigned short eventVoice = 0;
DATA_SECTION unsigned short eventText = 0;

void clearEventImageParts()
{
    for (int i = 0; i < 24; ++i)
        eventImageParts[i].active = 0;
}

void resetMissionScript()
{
    eventState = 0;
    eventCut = 0;
    missionFlags = 0;
    stageEventFlags = 0;
    eventRequests = 0;
    eventCapacity = 0;
    stageEventIndex = 0;
    eventMusicAction = 0;
    eventOneShot = 0;
    playingOneShot = 0;
    eventCameraStep = 0;
    eventCamera[0] = 0.0f;
    eventCamera[1] = 0.0f;
    eventCamera[2] = 0.0f;
    previousEventCamera[0] = 0.0f;
    previousEventCamera[1] = 0.0f;
    previousEventCamera[2] = 0.0f;
    eventMask = 0;
    eventDelay = -1;
    eventReady = 0;
    stageSwapCount = 0;
    eventFlags = 0;
    eventFrame = 0;
    eventCaptions = 0;
    eventRoute[0] = progress.flags[0];
    eventRoute[1] = progress.flags[2];
    eventRoute[2] = progress.flags[4];
    eventRoute[3] = 0;
    captionsEnabled = 1;
    clearEventImageParts();

    switch (voiceLanguage) {
    case 6:
        eventVoice = English;
        eventText = English;
        break;
    case German:
    case Spanish:
        eventVoice = English;
        eventText = textLanguage;
        break;
    case Japanese:
    case English:
    case French:
    case Italian:
        eventVoice = voiceLanguage;
        eventText = textLanguage;
    }
}

int stageScriptReleased()
{
    if (currentStage < 10 || currentStage == 16 || currentStage == 17 ||
        currentStage == 26 || currentStage >= 29) {
        if (!eventScene && !eventCaptions)
            return 1;
    } else {
        return 1;
    }
    return 0;
}

int releaseEvent(Task *task)
{
    if (stageSignals & EndStage || getGameMode() == 12) {
        if (eventCaptions)
            resourcePool.release((void **)&eventCaptions);
        eventCaptions = 0;
        resourcePool.release((void **)&eventScene);
        eventScene = 0;
        destroyTask(task);
        return 1;
    }
    return 0;
}
