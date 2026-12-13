#pragma once

#include "cut_actions.h"

struct CircleRim {
    float height[16];
    unsigned char alpha;
    short timer, phase;
};

struct GroundCircle : Task {
    Vec4 position;
    float radius, wallHeight;
    CircleRim rim;
};

Task *createGroundCircle(const Vec4 *position, float radius, float wallHeight);
Task *startGroundCircle();
void updateGroundCircle(void *task);
void drawGroundCircle(void *task);
void stepCircleRim(GroundCircle *circle, CircleRim *rim);
void drawCircleRim(GroundCircle *circle, CircleRim *rim);
void renderCircleRim(GroundCircle *circle, CircleRim *rim);

struct MirrorEffect : Task {
    ModelLighting *model;
    Vec4 position[60];
    float height[60], radius[60], angle[60], spin[60];
};

void createMirrorEffect(ModelLighting *model);
void updateMirrorEffect(void *task);
void drawMirrorEffect(void *task);
void renderMirrorEffect(MirrorEffect *effect);

void triggerCutEffect(Actor *actor, Vec4 *value, unsigned short joint, int type);
extern Vec4 cutExplosionPosition;
void startExplosion(Vec4 *position);
