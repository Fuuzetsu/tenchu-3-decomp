#pragma once

#include "cut_commands.h"
#include "sphere_glow.h"

struct OrbTrails {
    Vec4 point[4][18], velocity[4];
    float width[4][18];
    short life[4], phase[4];
};

struct CutOrb : Task {
    ModelLighting *model;
    short joint;
    Vec4 center;
    short cut;
    unsigned char alpha;
    short time, mode;
    OrbTrails trails;
    SphereGlow *glow;
};

void updateRBall(void *data);
void drawRBall(void *data);
void stepOrbTrails(CutOrb *effect, OrbTrails *bolt);
void drawOrbTrails(CutOrb *effect, OrbTrails *bolt);
void drawOrbLines(CutOrb *effect, OrbTrails *bolt);
void drawOrbPoints(CutOrb *effect, OrbTrails *bolt);
