#pragma once

#include "task.h"

struct EventLight {
    unsigned active, color;
    float intensity, distance;
    int unknown10, unknown14;
};

extern EventLight eventLights[24];
extern unsigned short eventState, eventRequests, eventFlags;
extern signed char eventReady, stage7EventCount;
extern unsigned eventCapacity;
extern short eventDelay, eventCut;
extern unsigned char eventRoute[4];
extern unsigned short eventVoice, eventText;
extern unsigned char *eventScene, *eventCaptions;

extern signed char eventMusicAction, eventMusicStep, eventOneShot, playingOneShot;
extern unsigned short eventTrack, defaultStageTrack;
void clearEventLights();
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

struct EventManager : Task {
    unsigned short phase, index, cancel, loads;
    unsigned char unknown28[0x50];
    signed char (*trigger)();
    unsigned char unknown7c[0xb8];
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

enum EventTrigger { NoEvent = 0, FadeToEvent, ImmediateEvent };
int stage2DefeatPending();
int stage5EventGate(int gate);
