#pragma once

#include "spotlight.h"

struct PortalRings {
    Vec4 vertices[9][6];
    float scale[9];
    unsigned char alpha[9];
};

struct PortalTrails {
    Vec4 point[4][18], velocity[4];
    float width[4][18];
    short timer[4], phase[4];
};

struct Portal : Task {
    Vec4 position;
    float heading, radius, angle[3];
    Vec4 center[3], corners[6];
    unsigned color;
    short visible;
    PortalRings rings[3];
    PortalTrails trails;
    Spotlight *light;
    short cut;
};

extern Portal *stagePortal;
extern short portalSoundDelay;

Portal *createPortal(const Vec4 *position, float heading);
void updatePortal(void *data);
void drawPortal(void *data);
void updatePortalRings(Portal *portal, PortalRings *rings, int set);
void drawPortalRings(Portal *portal, PortalRings *rings, int set);
void renderPortalRings(Portal *portal, PortalRings *rings, int set);
void updatePortalTrails(Portal *portal, PortalTrails *trails);
void drawPortalTrails(Portal *portal, PortalTrails *trails);
void renderPortalLines(Portal *portal, PortalTrails *trails);
void renderPortalGlow(Portal *portal, PortalTrails *trails);

struct PortalBeam : Task {
    Vec4 from, to;
    float ratio;
    unsigned color;
    short cut;
    Spotlight *light;
};

struct PortalColorTask : Task {
    short mode;
    unsigned char blue, green, red, alpha;
    short frame, unused28, phase, cut;
};

struct PortalRelease : Task {
    short cut;
};

Task *createPortalTrail(const Vec4 *from, const Vec4 *to, short cut);
void updatePortalBeam(void *data);
Task *changePortalColor(int mode);
void updatePortalColor(void *data);
Task *releasePortalEffect();
void updatePortalRelease(void *data);
