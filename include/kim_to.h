#pragma once

#include "replay_effects.h"

struct Tornado : Task {
    const Vec4 *source;
    Vec4 rotation;
    Vec4 center[12], outer[12][12], inner[12][12];
    float height[12], radius[12], growth[12], angle[12], spin[12], alpha[12];
    short life[12], halfLife[12], phase[12], timer;
    short *stop;
};

struct KimRibbons {
    Vec4 tip[2][6], inner[2][6];
    short subdivisions, phase;
};

struct KimRing {
    Vec4 center;
    float radius;
    unsigned char alpha;
    short delay, phase;
};

struct KimDust {
    Vec4 position[20], velocity[20];
    short tile[20];
    float radius[20];
    unsigned char alpha[20];
    short phase[20];
};

struct KimTo : Task {
    ModelLighting *model;
    Vec4 center;
    short unknown34, stop;
    KimRibbons ribbons;
    KimRing ring;
    KimDust dust;
    unsigned char id;
};

Tornado *createTornado(const Vec4 *source, const Vec4 *rotation, short *stop);
void updateTornado(void *data);
void drawTornado(void *data);
void renderTornado(Tornado *effect);
void stopKimTo(KimTo *effect);
void updateKimTo(void *data);
void drawKimTo(void *data);
void updateKimRibbons(KimTo *effect, KimRibbons *ribbon);
void drawKimRibbons(KimTo *effect, KimRibbons *ribbon);
void renderKimRibbons(KimTo *effect, KimRibbons *ribbon);
void updateKimRing(KimTo *effect, KimRing *ring);
void drawKimRing(KimTo *effect, KimRing *ring);
void renderKimRing(KimTo *effect, KimRing *ring);
void updateKimDust(KimTo *effect, KimDust *dust);
void drawKimDust(KimTo *effect, KimDust *dust);
void renderKimDust(KimTo *effect, KimDust *dust, int view);
