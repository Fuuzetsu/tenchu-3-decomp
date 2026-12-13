#pragma once

#include "stage.h"

struct BoSpray {
    Vec4 position[30], velocity[30];
    short tile[30];
    float size[30];
    unsigned char alpha[30];
    short timer[30], phase[30], landed;
};

struct BoStreams {
    unsigned char unknown00[0x34];
    Vec4 position[5][20];
    short length[5];
    Vec4 velocity[5];
    float size[5];
    unsigned char alpha[5];
    short tile[5], timer[5], phase[5];
};

struct BoBlood : Task {
    ModelLighting *model;
    Vec4 origin, direction;
    short life;
    BoSpray spray;
    BoStreams streams;
    unsigned char unknownC5C[4];
};

struct BoMarks : Task {
    Vec4 center, normal;
    float ground;
    Vec4 corners[6][4], drift[6];
    short tile[6];
    unsigned char alpha[6];
    short timer[6], phase[6], life;
};

struct BoSteam : Task {
    Vec4 center, position[10], velocity[10];
    short tile[10];
    float size[10];
    unsigned char alpha[10];
    short timer[10], phase[10], life;
};

BoBlood *createBoBlood(ModelLighting *model);
void updateBoBlood(void *data);
void drawBoBlood(void *data);
void updateBoSpray(BoBlood *effect, BoSpray *spray);
void checkBoContact(BoSpray *spray, int drop);
void drawBoSpray(BoBlood *effect, BoSpray *spray);
void renderBoSpray(BoBlood *effect, BoSpray *spray);
void updateBoStreams(BoBlood *effect, BoStreams *spray);
void drawBoStreams(BoBlood *effect, BoStreams *spray);
void renderBoStreams(BoBlood *effect, BoStreams *spray);
BoMarks *createBoMarks(const Vec4 *position, const Vec4 *normal, float ground);
void updateBoMarks(void *data);
void drawBoMarks(void *data);
void renderBoMarks(BoMarks *marks);
BoSteam *createBoSteam(const Vec4 *position);
void updateBoSteam(void *data);
void drawBoSteam(void *data);
void renderBoSteam(BoSteam *steam);
