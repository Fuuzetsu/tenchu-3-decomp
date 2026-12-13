#include "grapple.h"

float grapplePulse(int frame)
{
    int phase = frame % 30;
    return cosineDegrees(phase * 12);
}

void rippleGrapplePoint(WorldItem *item, WorldItem *hook, Vec4 *point, int frame)
{
    float delta = itemPulse(frame) * hook->grapple.sideDecay;
    float angle = turnHeading(item->lighting.rotation.y, 1.5707964f);
    point->x -= sine(angle) * delta;
    point->z -= cosine(angle) * delta;
    delta = grapplePulse(frame) * hook->grapple.verticalDecay;
    point->y += delta;
}

void offsetGrapplePoint(WorldItem *item, WorldItem *hook, Vec4 *point, int frame,
                        float *step, float *side, float *fall, float *sag)
{
    float angle;
    *step -= hook->grapple.sideDecay;
    *side -= *step;
    *fall -= hook->grapple.verticalDecay;
    *sag -= *fall;
    if (hook->spawnMode == 1) {
        *side -= itemPulse(frame) * hook->grapple.sideRipple;
        *sag -= grapplePulse(frame + hook->ripplePhase) * hook->grapple.verticalRipple;
    }
    angle = turnHeading(item->lighting.rotation.y, 1.5707964f);
    point->x -= sine(angle) * *side;
    point->z -= cosine(angle) * *side;
    point->y += *sag;
}

void offsetGrappleHead(WorldItem *item, WorldItem *hook)
{
    float angle;
    hook->grapple.sideStep -= hook->grapple.sideDecay;
    hook->grapple.side -= hook->grapple.sideStep;
    angle = turnHeading(item->lighting.rotation.y, 1.5707964f);
    item->lighting.position.x -= sine(angle) * hook->grapple.side;
    item->lighting.position.z -= cosine(angle) * hook->grapple.side;
    hook->grapple.verticalStep -= hook->grapple.verticalDecay;
    hook->grapple.sag -= hook->grapple.verticalStep;
    item->lighting.position.y += hook->grapple.sag;
}

void initGrappleCurve(WorldItem *hook)
{
    hook->grapple.side = 0.0f;
    hook->grapple.sideDecay = 0.05f;
    hook->grapple.sideStep = hook->grapple.duration / 2.0f * hook->grapple.sideDecay;
    hook->grapple.sag = 0.0f;
    hook->grapple.verticalDecay = 0.2f;
    hook->grapple.verticalStep = hook->grapple.duration / 2.0f * hook->grapple.verticalDecay;
    hook->spawnMode = 2;
}
