#include "stage_moon.h"
#include "stage.h"
#include "game_state.h"
#include "mission_event.h"
#include "view.h"
#include "effect_render.h"

int moonActive;

#define MOON_QUAD(extent, tint) \
    quad[0].x = quad[2].x = -extent; \
    quad[1].x = quad[3].x = extent; \
    quad[0].y = quad[1].y = -extent; \
    quad[2].y = quad[3].y = extent; \
    quad[0].z = quad[1].z = quad[2].z = quad[3].z = 0.0f; \
    quad[0].u = quad[2].u = 1.0f / 256.0f; \
    quad[1].u = quad[3].u = 255.0f / 256.0f; \
    quad[0].v = quad[1].v = 1.0f / 256.0f; \
    quad[2].v = quad[3].v = 255.0f / 256.0f; \
    quad[0].color = quad[1].color = quad[2].color = quad[3].color = tint; \
    setBillboard(&moon->position, quad)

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
        MOON_QUAD(moon->radius, 0x40808080);
    }
}

void updateStage13Moon(void *task)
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
        moon->sprite.flags = 0x118;
        moon->sprite.uv[0].u = 0;
        moon->sprite.uv[0].v = 0;
        moon->sprite.uv[1].u = 0x7f0;
        moon->sprite.uv[1].v = 0x7f0;
        moon->sprite.rgba = 0x80808080;
        ++moon->phase;
        moon->position.x = -3600.0f;
        moon->position.y = -4200.0f;
        moon->position.z = 3000.0f;
        moon->position.w = 1.0f;
    default:
        MOON_QUAD(moon->radius / 2.0f, 0xff808080);
    }
}

void updateStage29Moon(void *task)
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
        moon->position.x = -10000.0f;
        moon->position.y = -5600.0f;
        moon->position.z = 2900.0f;
        moon->position.w = 1.0f;
        moon->radius = 1000.0f;
        ++moon->phase;
    default:
        MOON_QUAD(moon->radius, 0x40808080);
    }
}

void updateStage3Moon(void *task)
{
    TexturedPoint quad[4];
    Moon *moon = (Moon *)task;
    if (stageSignals & EndStage) {
        destroyTask(moon);
        moonActive = 0;
        return;
    }
    if (mission->player->position.x >= 10500.0f) {
        moonActive = 0;
        return;
    }
    if (gameplaySuspended()) {
        moonActive = 0;
        return;
    }
    moonActive = 1;
    switch (moon->phase) {
    case 0:
        ++moon->phase;
    default:
        copyVector(&moon->position, &primaryCamera->eye);
        moon->position.x += -4000.0f;
        moon->position.y += -4000.0f;
        moon->position.z += 4000.0f;
        if (getGameMode() == InCutscene && !eventCut && !stageEventIndex) {
            moon->position.x = 7746.7681f;
            moon->position.y = -3405.2195f;
            moon->position.z = -7706.8359f;
            moon->radius = 3200.0f;
        } else {
            moon->radius = 474.0f;
        }
        MOON_QUAD(moon->radius / 2.0f, 0xff808080);
    }
}
#undef MOON_QUAD
