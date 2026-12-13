#pragma once

#include "cut_actions.h"

struct AppearSpot {
    float size;
    unsigned char alpha;
    short frame, phase;
};

struct AppearRing {
    float height[16];
    unsigned char alpha;
    short phase;
};

struct AppearCloud {
    float radius[20], speed[20], size[20];
    unsigned char alpha[20];
    float angle[20], spin[20];
    short phase[20];
};

struct Appearance : Task {
    Vec4 origin;
    short life, cut;
    AppearSpot spot;
    AppearRing ring;
    AppearCloud cloud;
};

extern Vec4 appearPositions[6];
Task *createAppearance(const Vec4 *position, short cut);
void updateAppearance(void *task);
void drawAppearance(void *task);
void stepAppearSpot(Appearance *effect);
void stepAppearRing(Appearance *effect);
void stepAppearCloud(Appearance *effect);
void drawAppearSpot(Appearance *effect);
void drawAppearRing(Appearance *effect);
void drawAppearCloud(Appearance *effect);
void renderAppearSpot(Appearance *effect);
void renderAppearRing(Appearance *effect);
void renderAppearCloud(Appearance *effect);
