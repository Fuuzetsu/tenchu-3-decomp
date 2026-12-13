#pragma once

#include "ofuda.h"
#include "replay_effects.h"

struct OfudaArcs {
    Vec4 point[4][10], rotation[4];
    float angle[4], width[4][10];
    short life[4], delay[4], phase[4];
};

struct OfudaSphere : Task {
    Vec4 center;
    float radius, glowRadius;
    Vec4 slices[3];
    float sliceRadius[3];
    short phase, age, closing;
    OfudaArcs arcs;
};

struct OfudaRing {
    Vec4 corners[5][4];
    float angle[5], radius;
    unsigned char alpha;
    short phase;
    OfudaSmoke smoke[5];
};

struct FlyingOfuda : Task {
    Vec4 *source;
    short mode;
    Vec4 position, corners[4], previous, direction;
    short visible, delay, life, phase;
    OfudaSphere *sphere;
    OfudaSmoke smoke;
    OfudaRing ring;
    unsigned char id;
};

void advanceOfuda(FlyingOfuda **effect);
void updateFlyingOfuda(void *data);
void drawFlyingOfuda(void *data);
void renderFlyingOfuda(FlyingOfuda *effect);
void renderOfudaGlow(FlyingOfuda *effect, int view);
void updateFlightSmoke(FlyingOfuda *effect, OfudaSmoke *smoke);
void drawFlightSmoke(FlyingOfuda *effect, OfudaSmoke *smoke, int view);
void renderFlightSmoke(FlyingOfuda *effect, OfudaSmoke *smoke, int view);
void updateOfudaRing(FlyingOfuda *effect, OfudaRing *ring);
void drawOfudaRing(FlyingOfuda *effect, OfudaRing *ring, int view);
void renderOfudaRing(FlyingOfuda *effect, OfudaRing *ring);
void updateRingSmoke(OfudaRing *ring, OfudaSmoke *smoke, int index);
void drawRingSmoke(OfudaRing *ring, OfudaSmoke *smoke, int view);
void renderRingSmoke(OfudaRing *ring, OfudaSmoke *smoke, int view);
OfudaSphere *createOfudaSphere(Vec4 *position);
void updateOfudaSphere(void *data);
void drawOfudaSphere(void *data);
void renderOfudaSphere(OfudaSphere *effect, int view);
void updateOfudaArcs(OfudaSphere *effect, OfudaArcs *arcs);
void renderOfudaArcs(OfudaSphere *effect, OfudaArcs *arcs, int view);
