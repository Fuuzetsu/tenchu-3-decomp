#include "controller.h"
#include "cut_quad.h"
#include "muramasa.h"
#include "screen.h"
#include "screen_capture.h"

void drawMuramasaFire(Muramasa *blade, MuramasaFire *fire)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderMuramasaFire(blade, fire, i);
}

void drawMuramasaHaze(Muramasa *blade, MuramasaHaze *mist)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderMuramasaHaze(blade, mist, i);
}

void renderMuramasaFire(Muramasa *blade, MuramasaFire *fire, int view)
{
#define FIRE_COUNT 32
#define MURAMASA
#include "spinning_fire.inl"
}

void renderMuramasaHaze(Muramasa *blade, MuramasaHaze *mist, int viewIndex)
{
#define HAZE_COUNT 16
#include "mirror_haze.inl"
}
