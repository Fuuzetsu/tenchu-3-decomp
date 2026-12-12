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
