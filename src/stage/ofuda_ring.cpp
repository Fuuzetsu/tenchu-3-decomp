#include "ofuda_flight.h"
#include "packet_api.h"

void updateFlightSmoke(FlyingOfuda *effect, OfudaSmoke *smoke)
#define SHEET effect->corners
#define CENTER_SHEET
#include "ofuda_motes.inl"
#undef CENTER_SHEET

void drawFlightSmoke(FlyingOfuda *effect, OfudaSmoke *smoke, int view)
{
    packetCursor = setPacketTexture(packetCursor, 6);
    renderFlightSmoke(effect, smoke, view);
}

void updateOfudaRing(FlyingOfuda *effect, OfudaRing *ring)
{
    int i, j;
    switch (ring->phase) {
    case 0:
        ring->radius = 0;
        for (i = 0; i < 5; ++i)
            ring->angle[i] = wrapAngle(i / 5.0f * 6.2831855f + 3.1415927f);
        ++ring->phase;
        // Fall through to place all five sheets on the initial tick.
    case 1:
        if (!effect->phase) {
            if (ring->radius < 50)
                ring->radius += 5;
            else
                ring->radius = 50;
        } else {
            if (ring->radius >= 1)
                ring->radius -= 1;
            else
                ring->radius = 0;
        }
        for (i = 0; i < 5; ++i) {
            if (!effect->delay)
                ring->angle[i] = wrapAngle(ring->angle[i] + 0.05f);
        }
        ring->alpha = (unsigned char)truncateFloat(ring->radius * 2);
        for (i = 0; i < 5; ++i) {
            for (j = 0; j < 4; ++j) {
                ring->corners[i][j].x = sine(ring->angle[i]) * ring->radius * effect->direction.z;
                ring->corners[i][j].z = sine(ring->angle[i]) * ring->radius * -effect->direction.x;
                ring->corners[i][j].y = cosine(ring->angle[i]) * ring->radius;
                ring->corners[i][j].w = 0;
                addVector(&ring->corners[i][j], &ring->corners[i][j], &effect->corners[j]);
            }
        }
    }
    for (i = 0; i < 5; ++i)
        updateRingSmoke(ring, &ring->smoke[i], i);
}

void drawOfudaRing(FlyingOfuda *effect, OfudaRing *ring, int view)
{
    int i;
    if (!ring->phase)
        return;
    renderOfudaRing(effect, ring);
    for (i = 0; i < 5; ++i)
        drawRingSmoke(ring, &ring->smoke[i], view);
}

void updateRingSmoke(OfudaRing *ring, OfudaSmoke *smoke, int index)
#define SHEET ring->corners[index]
#include "ofuda_motes.inl"

void drawRingSmoke(OfudaRing *ring, OfudaSmoke *smoke, int view)
{
    packetCursor = setPacketTexture(packetCursor, 6);
    renderRingSmoke(ring, smoke, view);
}
