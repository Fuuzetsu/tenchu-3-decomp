#pragma once

#include "stage.h"

struct SphereGlow : Task {
    Vec4 *source, center;
    float radius;
    unsigned color;
    short variant;
    Vec4 slice[3];
    float extent[3];
    unsigned char alpha;
    short unknown7e, stop;
};

SphereGlow *createSphereGlow(Vec4 *source, float radius, int rgba, short variant);
void updateSphereGlow(void *task);
void drawSphereGlow(void *task);
void renderSphereGlow(SphereGlow *effect, int screen);

// Sphere takes a snapshot of its center. Sphe2 follows a source vector.
struct FixedSphere : Task {
    Vec4 center;
    float radius;
    unsigned color;
    short variant;
    Vec4 slice[3];
    float extent[3];
    unsigned char alpha;
    short unknown7a, stop;
};

FixedSphere *createFixedSphere(const Vec4 *position, float radius, int rgba, short variant);
void updateFixedSphere(void *task);
void drawFixedSphere(void *task);
void renderSphereGlow(FixedSphere *effect, int screen);
extern FixedSphere *cutSphere;
