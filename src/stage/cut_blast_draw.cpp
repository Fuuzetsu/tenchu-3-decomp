#include "cut_explosion.h"
#include "cut_quad.h"

void drawBlastFire(CutExplosion *effect, BlastSprites<20> *layer)
{
    renderBlastFire(effect, layer);
}

void drawBlastHaze(CutExplosion *effect, BlastSprites<12> *layer)
{
    renderBlastHaze(effect, layer);
}

void drawBlastSmoke(CutExplosion *effect, CutSprites<20> *layer)
{
    renderBlastSmoke(effect, layer);
}

void drawBlastShadows(CutExplosion *effect, CutSprites<12> *layer)
{
    renderBlastShadows(effect, layer);
}

#define BLAST_FIRE
#define BLAST_TINT 0x103070
#define ATLAS_TOP 160.5f
void renderBlastFire(CutExplosion *effect, BlastSprites<20> *layer)
#include "cut_blast_draw.inl"
#undef BLAST_FIRE

#define BLAST_HAZE
#define BLAST_TINT 0x707070
#define ATLAS_TOP 64.5f
void renderBlastHaze(CutExplosion *effect, BlastSprites<12> *layer)
#include "cut_blast_draw.inl"
#undef BLAST_HAZE

#define BLAST_SMOKE
#define BLAST_TINT 0x0a0a0a
#define ATLAS_TOP 0.5f
void renderBlastSmoke(CutExplosion *effect, CutSprites<20> *layer)
#include "cut_blast_draw.inl"
#undef BLAST_SMOKE

#define BLAST_SHADOWS
#define BLAST_TINT 0x707070
void renderBlastShadows(CutExplosion *effect, CutSprites<12> *layer)
#include "cut_blast_draw.inl"
#undef BLAST_SHADOWS
