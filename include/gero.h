#pragma once

#include "stage.h"

// GeroA emits twenty drops. Gero2 tracks a short history of five
// larger drops for the ribbons between their current and past positions.
struct GeroSpray : Task {
    ModelLighting *model;
    Vec4 direction, position[20], velocity[20];
    float size[20];
    unsigned char alpha[20];
    short tile[20], timer[20], life, phase[20], landed;
};

struct GeroTrails : Task {
    ModelLighting *model;
    Vec4 direction, position[5][20];
    short length[5];
    Vec4 velocity[5];
    float size[5];
    unsigned char alpha[5];
    short tile[5], timer[5], life, phase[5];
};

struct GeroMarks : Task {
    Vec4 corners[6][4], normal;
    float height;
    unsigned char alpha;
    short tile[6], delay[6], life, phase;
};

struct OniMist : Task {
    Vec4 center, position[10], velocity[10];
    float size[10];
    unsigned char alpha[10];
    short tile[10], delay[10], life, phase[10];
};

struct GeroContact : CollisionBody {
    Actor *owner;
    GeroSpray *spray;
    unsigned char stop, registered;
    short phase;
    unsigned unknownAc;
};

void geroAction(Actor *actor);
GeroContact *createGeroContact(Actor *actor, float damage, unsigned flags);
void updateGeroContact(void *data);
void retireGeroContact(void *data);

GeroSpray *createGeroSpray(ModelLighting *model);
void updateGeroSpray(void *data);
void checkGeroGround(GeroSpray *spray, int drop);
void drawGeroSpray(void *data);
void renderGeroDrop(GeroSpray *spray, int i);
GeroTrails *createGeroTrails(ModelLighting *model);
void updateGeroTrails(void *data);
void drawGeroTrails(void *data);
void renderGeroTrail(GeroTrails *trails, int i);
GeroMarks *createGeroMarks(const Vec4 *position, const Vec4 *normal, float height);
void updateGeroMarks(void *data);
void drawGeroMarks(void *data);
void renderGeroMark(GeroMarks *marks, int i);
void createOniMist(const Vec4 *position);
void updateOniMist(void *data);
void drawOniMist(void *data);
void renderOniMist(OniMist *mist, int screen);
