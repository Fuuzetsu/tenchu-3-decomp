#pragma once

#include "cut_sprites.h"

template <int Count>
struct BlastSprites {
    Vec4 position[Count], velocity[Count];
    float angle[Count], spin[Count];
    short tile[Count];
    float radius[Count];
    unsigned char alpha[Count];
    short life[Count], phase[Count];
};

struct CutExplosion : Task {
    Vec4 position, extent;
    short unknown40, time, stop;
    BlastSprites<20> fire;
    BlastSprites<12> haze;
    CutSprites<20> smoke;
    CutSprites<12> shadows;
};

CutExplosion *createCutExplosion(const Vec4 *position, short delay);
void updateCutExplosion(void *data);
void drawCutExplosion(void *data);
void stepBlastFire(CutExplosion *effect, BlastSprites<20> *layer);
void stepBlastHaze(CutExplosion *effect, BlastSprites<12> *layer);
void stepBlastSmoke(CutExplosion *effect, CutSprites<20> *layer);
void stepBlastShadows(CutExplosion *effect, CutSprites<12> *layer);
void drawBlastFire(CutExplosion *effect, BlastSprites<20> *layer);
void drawBlastHaze(CutExplosion *effect, BlastSprites<12> *layer);
void drawBlastSmoke(CutExplosion *effect, CutSprites<20> *layer);
void drawBlastShadows(CutExplosion *effect, CutSprites<12> *layer);
void renderBlastFire(CutExplosion *effect, BlastSprites<20> *layer);
void renderBlastHaze(CutExplosion *effect, BlastSprites<12> *layer);
void renderBlastSmoke(CutExplosion *effect, CutSprites<20> *layer);
void renderBlastShadows(CutExplosion *effect, CutSprites<12> *layer);
