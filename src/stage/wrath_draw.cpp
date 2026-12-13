#include "screen.h"
#include "view.h"
#include "wrath.h"

extern int effectViewIndex;

void drawWrathGlow(Wrath *cast, WrathGlow *glow)
{
    int count = 1, screen;
    Vec4 delta;
    if (!glow->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (screen = 0; screen < count; ++screen) {
        effectViewIndex = screen;
        if (!screen)
            subtractVector(&delta, &primaryCamera->eye, &cast->center);
        else
            subtractVector(&delta, &secondaryCamera->eye, &cast->center);
        normalizedVector(&delta, &delta);
        scaleXYZ(&delta, &delta, cast->radius * 0.25f);
        addVector(&glow->position[0], &cast->center, &delta);
        addVector(&glow->position[1], &glow->position[0], &delta);
        addVector(&glow->position[2], &glow->position[1], &delta);
        renderWrathGlow(cast, glow);
    }
}

void drawWrathArcs(Wrath *cast, WrathArcs *arcs)
{
    int numScreens = 1, screen;
    if (!arcs->ready)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        renderWrathArcs(cast, arcs, screen);
        renderWrathArcsGlow(cast, arcs, screen);
    }
}

void drawWrathBolts(Wrath *cast, WrathBolts *bolts)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        renderWrathBolts(cast, bolts, screen);
        renderWrathBoltsGlow(cast, bolts, screen);
    }
}

void drawWrathSparks(Wrath *cast, WrathSparks *sparks)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderWrathSparks(cast, sparks, screen);
}

void drawWrathRings(Wrath *cast, WrathRings *rings)
{
    int numScreens = 1, screen;
    if (!rings->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderWrathRings(cast, rings);
    }
}

void drawWrathPlanes(Wrath *cast, WrathPlanes *planes)
{
    int numScreens = 1, screen;
    if (!planes->phase)
        return;
    if (!planes->alpha)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderWrathPlanes(cast, planes);
    }
}
