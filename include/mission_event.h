#pragma once

#include "draw_packets.h"
#include "task.h"

struct EventImageLine {
    int unknown00, unknown04;
    unsigned active, color;
    float alpha, delay;
};

extern EventImageLine eventImageLines[24];
extern unsigned short eventState, eventRequests, eventFlags;
extern unsigned short eventMask;
extern signed char eventReady, stageSwapCount;
extern unsigned eventCapacity;
extern short eventDelay, eventCut, eventFrame;
extern unsigned char eventRoute[4];
extern unsigned short eventVoice, eventText;
extern unsigned char *eventScene, *eventCaptions;

extern signed char eventMusicAction, eventMusicStep, eventOneShot, playingOneShot;
extern unsigned short eventTrack, defaultStageTrack;
void clearEventImageLines();
void initEventMusic();
void updateEventMusic();
void restoreStageMusic();
int releaseEvent(Task *task);

struct EventFile {
    unsigned flags;
    char name[8];
    unsigned bytes[6];
};

struct StageEvents {
    unsigned short count, directory;
    EventFile **files;
};

struct CaptionBlock {
    int offset, bytes;
};

struct StageCaptions {
    CaptionBlock layout[3];
};

extern StageCaptions *captionTables[7];
extern StageCaptions *eventCaptionBlock;
extern StageEvents rikimaruEvents[31], ayameEvents[31], tesshuEvents[31];
extern StageEvents rikimaruStage8A, rikimaruStage8B, rikimaruStage9A, rikimaruStage9B;
extern StageEvents ayameStage8A, ayameStage8B, ayameStage9A, ayameStage9B;
extern StageEvents *currentEvents;

struct EventCaption {
    short x, y;
    const char *text;
};

struct SceneHeader {
    char magic[4];
    float origin[3];
    int unknown10;
    short cuts, unknown16;
    unsigned char branching, skipCut, endA, endB;
    unsigned char flags, options[3];
};

struct EventManager : Task {
    unsigned short phase, index, cancel, loads;
    short cuts, cut;
    int duration, rateStep, elapsed, frame, nextCommand;
    float *cameraData;
    float cameraDuration, cameraFrame;
    int cameraRateStep, cameraTime, cameraKeys;
    unsigned flags;
    unsigned char *commands;
    short relativeDelay, unknown62;
    union { struct { EventCaption top, bottom; }; EventCaption captions[2]; };
    unsigned *lights;
    signed char (*trigger)();
    signed char propState[4];
    float focalLength;
    SpritePacket cursor;
    SolidPacket blackout;
    unsigned char unknown110[8];
    unsigned char lastCut, branching, skipCut, nextCut, endA, endB;
    unsigned char choiceA, choiceB, unknown120[10];
    short unknown12a;
    int unknown12c;
    unsigned ready;
};

extern unsigned short previousEventMode;
void startEvents();
void loadEvent(void *task);
void checkEvent(void *task);
void waitForEventFade(void *task);
int canStartEvent();
void beginEvent(void *task);

extern signed char stageEventCount;
extern unsigned char sceneFlags;
extern unsigned captionCount;

#define EVENT_TRIGGERS(stage) \
    signed char rikimaruEvent##stage(); \
    signed char ayameEvent##stage(); \
    signed char tesshuEvent##stage()

EVENT_TRIGGERS(0);
signed char rikimaruEvent1();
signed char ayameEvent1();
EVENT_TRIGGERS(2);
EVENT_TRIGGERS(3);
EVENT_TRIGGERS(4);
EVENT_TRIGGERS(5);
EVENT_TRIGGERS(6);
signed char rikimaruEvent7();
signed char ayameEvent7();
signed char stage8Event();
signed char rikimaruEvent9();
signed char ayameEvent9();
signed char rikimaruEvent16();
signed char rikimaruEvent17();
signed char rikimaruEvent26();
signed char ayameEvent26();
EVENT_TRIGGERS(29);
signed char rikimaruEvent30();
signed char alternateEvent30();
#undef EVENT_TRIGGERS

enum SceneFlag {
    SceneRunning = 1, EndMissionAfterScene = 4, SceneStarting = 8,
    SceneEnding = 0x10, SceneChoice = 0x20, ChangeCut = 0x40,
    HoldScene = 0x80, ShowSceneImage = 0x100, WaitForSceneData = 0x800
};

enum EventTrigger { NoEvent = 0, FadeToEvent, ImmediateEvent };
int isSecondStageEvent();
int stage2DefeatPending();
int stage5EventGate(int gate);

extern signed char *branchSceneSounds[4][2];
extern signed char *stageSceneSounds[31][3];
extern signed char *afterEventBanks[15][3];

extern unsigned char eventChannels[24];
extern int ambienceDepth;

void startStageAmbience();
void stopStageAmbience();
void prepareEvent(void *task);
void playEvent(void *task);
void exitEvent(void *task);
void finishEvent(void *task);
void idleEvent(void *task);
void drawEventBlackout(EventManager *manager);
int eventCutTrack(unsigned char **track, int cut, int index);

extern unsigned *captionGroup;
extern unsigned captionLines;
extern unsigned short captionsEnabled, eventCameraStep;
extern float eventCamera[3], previousEventCamera[3], eventOrigin[3];
extern short eventCutCount;
extern unsigned char sceneOptions[3];
extern int previousEventFrame;

void processEventCommands(void *task);
int moveEventCamera(void *task);
void loadEventLights(EventManager *manager);
void updateEventChoice(EventManager *manager);
void drawEventImage();

enum EventActorFlag {
    EventModelReady = 1, FreezeEventMotion = 4, ShowEventActor = 8,
    HideEventShadow = 16, ResumeActor = 0x100, ResumeStanding = 0x800
};
enum SpeechFlag { SpeechActive = 1, SwitchMouthKey = 0x8000 };

struct Actor;
void drawEventActor(void *task);
void resumeEventActor(void *task);
void processActorTrack(Actor *actor);
void updateEventMouth(Actor *actor);
void advanceEventCamera(EventManager *manager);
int eventTicks(int frames);

struct ChoicePosition { int x, y; };
extern int choiceTextLayer, choiceArrowLayer;
extern unsigned short eventChoice, eventImageIndex;
extern ChoicePosition choicePositions[2];
extern unsigned char *eventImages[4];
void drawEventChoices(EventManager *manager);

extern signed char queuedMusicAction, queuedTrack, queuedOneShot;
extern unsigned short imageFrame, imageLineCount, imageTextX, imageTextY;
extern unsigned short imageStagger, imageFadeOut;
extern float imageStep, imageTime, imageDelay, imageFadeRate;
extern unsigned *imageCommand;
