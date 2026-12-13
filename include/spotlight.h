#pragma once

#include "stage.h"

struct SpotCone {
    Vec4 nearEdge[6], farEdge[6];
    short phase;
};

struct SpotRings {
    float distance[10], ratio;
    unsigned char alpha;
    short phase;
};

struct SpotSpiral {
    float ratio;
    unsigned char alpha;
    float distance[20], radius[20], angle[20];
    short phase;
};

struct Spotlight : Task {
    Vec4 origin, axis;
    float nearRadius, farRadius;
    unsigned color;
    short stop;
    SpotCone cone;
    SpotRings rings;
    SpotSpiral spiral;
    float drift, spin;
};

Spotlight *createSpotlight(const Vec4 *from, const Vec4 *to, float nearRadius, float farRadius, unsigned color);
void stopSpotlight(Spotlight *light);
void updateSpotlight(void *data);
void drawSpotlight(void *data);
void stepSpotCone(Spotlight *light, SpotCone *cone);
void stepSpotRings(Spotlight *light, SpotRings *rings);
void stepSpotSpiral(Spotlight *light, SpotSpiral *spiral);
void drawSpotCone(Spotlight *light, SpotCone *cone);
void drawSpotRings(Spotlight *light, SpotRings *rings);
void drawSpotSpiral(Spotlight *light, SpotSpiral *spiral);
void renderSpotCone(Spotlight *light, SpotCone *cone);
void renderSpotRings(Spotlight *light, SpotRings *rings);
void renderSpotSpiral(Spotlight *light, SpotSpiral *spiral);
void createStage6Spotlights();
