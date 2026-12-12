#pragma once

#include "game_math.h"
#include "task.h"

struct FireParticles : Task {
    const Vec4 *position;
    unsigned char unknown24[0xde];
    short phase, stop;
};

struct FireSmoke : Task {
    const Vec4 *position;
    unsigned char unknown24[0xea];
    short phase, stop;
};

struct FireFlash : Task {
    Vec4 position;
    float unknown30;
    unsigned char alpha;
    short phase;
};

struct FireTrail : Task {
    Vec4 points[20];
    unsigned char unknown160[0x1ce];
    short phase;
};

struct FireEffect : Task {
    FireParticles *particles;
    FireSmoke *smoke;
    FireFlash *flash;
    FireTrail *trail;
    const Vec4 *position;
    short phase, stop;
};

FireEffect *createFireEffect(const Vec4 *position);
void updateFireEffect(void *data);
void updateFireParticles(void *data);
void drawFireParticles(void *data);
void updateFireSmoke(void *data);
void drawFireSmoke(void *data);
void updateFireFlash(void *data);
void drawFireFlash(void *data);
void updateFireTrail(void *data);
void drawFireTrail(void *data);
