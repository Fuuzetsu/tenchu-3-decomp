#pragma once

#include "replay_effects.h"

template <int Count>
struct KaryuParticles {
    Vec4 position[Count], velocity[Count];
    float angle[Count], spin[Count], size[Count];
    unsigned char alpha[Count];
    short tile[Count], phase[Count], remaining[Count];
};

typedef KaryuParticles<24> KaryuFire;
typedef KaryuParticles<16> KaryuSmoke;

struct KaryuRing {
    float angle, spin;
    unsigned char alpha;
    short phase;
};

struct KaryuFlash {
    float size;
    unsigned char alpha;
    short phase;
};

struct Karyu : Task {
    Vec4 center, points[8];
    float radius, speed, angle[8], spin;
    short life, phase;
    KaryuFire fire[8];
    KaryuSmoke smoke[8];
    KaryuRing ring;
    KaryuFlash flash;
};

void updateKaryu(void *task);
void drawKaryu(void *task);
void updateKaryuFire(Karyu *effect, KaryuFire *fire, int arm);
void drawKaryuFire(Karyu *effect, KaryuFire *fire, int arm);
void renderKaryuFire(KaryuFire *fire, int screen);
void updateKaryuSmoke(Karyu *effect, KaryuSmoke *smoke, int arm);
void drawKaryuSmoke(Karyu *effect, KaryuSmoke *smoke, int arm);
void renderKaryuSmoke(KaryuSmoke *smoke, int screen);
void updateKaryuRing(Karyu *effect, KaryuRing *ring);
void drawKaryuRing(Karyu *effect, KaryuRing *ring);
void renderKaryuRing(Karyu *effect, KaryuRing *ring);
void updateKaryuFlash(Karyu *effect, KaryuFlash *flash);
void drawKaryuFlash(Karyu *effect, KaryuFlash *flash);
void renderKaryuFlash(Karyu *effect, KaryuFlash *flash);
extern int effectViewIndex;
