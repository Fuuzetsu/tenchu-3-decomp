#include "stage30.h"
#include "stage.h"
#include "draw_packets.h"
#include "effect_render.h"

int moonActive;

void updateStage30Moon(void *task)
{
    TexturedPoint quad[4];
    Moon *moon = (Moon *)task;
    if (stageSignals & 1) {
        destroyTask(moon);
        moonActive = 0;
        return;
    }
    switch (moon->phase) {
    case 0:
        moon->position.x = -1693.0f;
        moon->position.y = -6112.0f;
        moon->position.z = 1243.0f;
        moon->position.w = 1.0f;
        moon->radius = 1600.0f;
        ++moon->phase;
    default:
        quad[0].x = quad[2].x = -moon->radius;
        quad[1].x = quad[3].x = moon->radius;
        quad[0].y = quad[1].y = -moon->radius;
        quad[2].y = quad[3].y = moon->radius;
        quad[0].z = quad[1].z = quad[2].z = quad[3].z = 0.0f;
        quad[0].u = quad[2].u = 1.0f / 256.0f;
        quad[1].u = quad[3].u = 255.0f / 256.0f;
        quad[0].v = quad[1].v = 1.0f / 256.0f;
        quad[2].v = quad[3].v = 255.0f / 256.0f;
        quad[0].color = quad[1].color = quad[2].color = quad[3].color = 0x40808080;
        setBillboard(&moon->position, quad);
    }
}
