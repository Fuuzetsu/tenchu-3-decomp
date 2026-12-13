#pragma once

#include "replay_effects.h"
#include "actor_events.h"

struct DeathEffect : Task {
    Vec4 position;
    Vec4 center[5], corners[5][4], normal[5];
    float radius[5], growth[5];
    short tile[5];
    unsigned char alpha;
    short expanding, phase, life;
};

int bloodEffectMode();
void startDeathEffect(Vec4 *position);
void updateDeathEffect(void *task);
int showGroundMarks();
void drawDeathEffect(void *task);
void renderDeathEffect(DeathEffect *effect);

struct CutSpray : Task {
    Actor *actor;
    ModelLighting *model;
    short joint, flags;
    Vec4 direction, position[40], velocity[40];
    float size[40];
    unsigned char alpha[40];
    short tile[40], timer[40], life, phase[40], landed;
};

struct CutStreams : Task {
    ModelLighting *model;
    short joint, flags;
    Vec4 direction, position[5], velocity[5];
    float size[5];
    unsigned char alpha[5];
    short tile[5], timer[5], phase[5], life, unknown112;
};

void createForwardCut(Actor *actor, ModelLighting *model, unsigned short joint, short flags);
Task *createCutStreams(ModelLighting *model, unsigned short joint, const Vec4 *direction, short flags);
void updateCutSpray(void *task);
void updateCutStreams(void *task);
void drawCutSpray(void *task);
void drawCutStreams(void *task);
void renderCutSpray(CutSpray *spray, int screen);
void renderCutStreams(CutStreams *spray);
void checkSprayContact(CutSpray *spray, int drop);
void addBloodMark(const Vec4 *point, const Vec4 *normal, float ground, short surface);

enum BloodSurface { BloodWall = 2, BloodGround = 3 };

struct BloodMark {
    Vec4 position, normal;
    float ground;
    short surface;
    Vec4 corners[6][4], drift[6];
    short tile[6], delay[6];
    unsigned char alpha;
    short phase, life;
};

struct BloodMarks : Task {
    BloodMark mark[32];
    short active[32], latest;
};

extern BloodMarks *bloodMarks;
void createBloodMarks();
void updateBloodMarks(void *task);
void drawBloodMarks(void *task);
void stepBloodMark(BloodMarks *marks, BloodMark *mark);
void drawBloodMark(BloodMarks *marks, BloodMark *mark);
void renderBloodMark(BloodMarks *marks, BloodMark *mark);
void bloodWallAxis(Vec4 *out, const float *points);
