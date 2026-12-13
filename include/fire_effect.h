#pragma once

#include "game_math.h"
#include "task.h"

struct FireSprites : Task {
    const Vec4 *position;
    Vec4 points[6], velocity[6];
    float size[6];
    unsigned char alpha[6];
    short phase, stop;
};

struct FireSmoke : Task {
    const Vec4 *position;
    Vec4 points[6], velocity[6];
    float size[6];
    unsigned char alpha[6];
    short tile[6];
    short phase, stop;
};

struct FireFlash : Task {
    Vec4 position;
    float size;
    unsigned char alpha;
    short phase;
};

struct FireTrail : Task {
    Vec4 points[20];
    Vec4 velocity[20];
    float size[20];
    unsigned char alpha[20];
    short tile[20], life;
    short phase;
};

struct FireEffect : Task {
    FireSprites *particles;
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

void stopFireEffect(FireEffect *effect);
void resetFireSprite(FireSprites *fire, int i);
void resetFireSmoke(FireSmoke *smoke, int i);
void renderFireParticles(FireSprites *fire, int screen);
void renderFireSmoke(FireSmoke *smoke, int screen);
void renderFireFlash(FireFlash *flash, int screen);
void renderFireTrail(FireTrail *trail, int screen);
