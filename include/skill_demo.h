#pragma once

#include "stealth_gauge.h"
#include "screen.h"

#define DEMO_RATE (!!(gameFlags & Timing50Hz))

struct SkillDisplay : Task {
    Vec4 position;
    short player, reveal;
    short *remaining;
    short frame, unknown3a;
    Task *disc, *ring, *symbols, *particles, *light, *sparks, *flash, *backdrop;
    Task *unknown5c[3];
    Task *fragments, *unknown6c;
};

extern unsigned demoFlags;
extern SkillDisplay *skillDisplay;
extern short demoFade[2], demoHold[2], demoDuration[2], demoVoiceDelay[2];

void createSkillDisplay(const Vec4 *position, short *remaining);
void updateSkillDisplay(void *task);
Task *createSkillBackdrop(SkillDisplay *display);
Task *createSkillFragments(SkillDisplay *display);
Task *createSkillFlash(SkillDisplay *display);
Task *createSkillLight(SkillDisplay *display);
Task *createSkillDisc(SkillDisplay *display);
Task *createSkillRing(SkillDisplay *display, float spin);
Task *createSkillSymbols(SkillDisplay *display);
Task *createSkillSparks(SkillDisplay *display);
Task *createSkillParticles(SkillDisplay *display);

struct DemoOverlay : Task {
    SkillDisplay *display;
    unsigned char alpha, unknown25;
    short frames, phase;
};

extern short demoFlashPeriod[2], demoFlashTime[2];
void updateSkillFlash(void *task);
void drawSkillFlash(void *task);
void updateSkillBackdrop(void *task);
void drawSkillBackdrop(void *task);
void submitSkillBackdrop(DemoOverlay *overlay);
