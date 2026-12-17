#include "audio.h"
#include "continue.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "screen.h"
#include "stage.h"
#include "stage_callbacks.h"
#include "stage_scenery.h"

struct TrapdoorPlacement {
    int offset;
    float x, y, z, heading;
    unsigned short delay, side;
};

struct TrapZone {
    int index;
    StageBox box;
};

DATA_SECTION int trapdoorFiles[] = {396, 397, 394, 395, 392, 393, 398, 399, 400, 401, 412, 413, 414, 415, 417, 416};
DATA_SECTION TrapdoorPlacement trapdoors[] = {
    {161568, 3150, -637.5f, -1000, 0, 30, 0},
    {160480, 3350, -637.5f, -1000, 0, 30, 1},
    {163872, 3150, -637.5f, -1300, 0, 30, 0},
    {162400, 3350, -637.5f, -1300, 0, 30, 1},
    {165728, 3050, -637.5f, -1600, 0, 30, 0},
    {164800, 3250, -637.5f, -1600, 0, 30, 1},
    {30000, 350, -1737.5f, -3000, 0, 30, 0},
    {30688, 550, -1737.5f, -3000, 0, 30, 1},
    {31200, 2500, -1590, -5950, 0, 30, 0},
    {31712, 2500, -1590, -5750, 0, 30, 1},
    {50672, 1950, -4330, -4100, 0, 30, 0},
    {52624, 1950, -4330, -4400, 0, 30, 1},
    {54576, 1950, -4330, -3900, 0, 30, 0},
    {56528, 1950, -4330, -3610, 0, 30, 1},
    {166240, 3200, -4590, -1900, 0, 30, 0},
    {159248, 3200, -4590, -2100, 0, 30, 1}
};
DATA_SECTION TrapZone trapdoorZones[][2] = {
    {{0, {3150, 3250, -627.5f, -647.5f, -900, -1100}}, {1, {3250, 3350, -627.5f, -647.5f, -900, -1100}}},
    {{2, {3150, 3250, -627.5f, -647.5f, -1200, -1400}}, {3, {3250, 3350, -627.5f, -647.5f, -1200, -1400}}},
    {{4, {3050, 3150, -627.5f, -647.5f, -1500, -1700}}, {5, {3150, 3250, -627.5f, -647.5f, -1500, -1700}}},
    {{6, {350, 450, -1500, -1748, -2900, -3100}}, {7, {450, 550, -1500, -1748, -2900, -3100}}},
    {{8, {2400, 2500, -1590, -1600, -5750, -5950}}, {9, {2500, 2600, -1590, -1600, -5750, -5950}}},
    {{10, {1800, 2100, -4300, -4350, -4100, -4250}}, {11, {1800, 2100, -4300, -4350, -4250, -4400}}},
    {{12, {1800, 2100, -4300, -4350, -3900, -4050}}, {13, {1800, 2100, -4300, -4350, -3610, -3760}}},
    {{14, {3100, 3300, -4500, -4600, -1900, -2000}}, {15, {3100, 3300, -4500, -4600, -2000, -2100}}}
};
DATA_SECTION TrapZone gearZones[] = {
    {13, {1600, 2110, -3175, -3280, 0, -555}},
    {14, {2370, 2975, -3575, -3600, -50, -680}}
};

void updateTrapdoor(void *task)
{
    StageMechanism *lid = (StageMechanism *)task;
    if (stageSignals & EndStage) {
        lid->phase = 0;
        lid->update = releaseStageMechanism;
        lid->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    switch (lid->phase) {
    case 0:
        if (stage7ZoneState[lid->slot]) {
            // Retail tests the timing mode even though both durations are five.
            if (stage7ZoneState[lid->slot] == 2)
                vibrate(0, 1, 60, (gameFlags & Timing50Hz) ? 5 : 5);
            lid->timer = trapdoors[lid->slot].delay;
            lid->brightness = 128;
            ++lid->phase;
        }
        break;
    case 1:
        if (lid->timer) {
            if (stage7ZoneState[lid->slot] == 2) {
                if (!(lid->timer % 2))
                    lid->model.position.y += 3;
                else
                    lid->model.position.y -= 3;
                lid->brightness += 5;
                if (lid->brightness > 255)
                    lid->brightness = 128;
                lid->model.lightScale.x = lid->model.lightScale.y = lid->model.lightScale.z = lid->brightness;
            }
            --lid->timer;
            break;
        }
        lid->model.lightScale.x = lid->model.lightScale.y = lid->model.lightScale.z = 128;
        lid->timer = 30;
        playPositionSound(0xc9d, &lid->model.position);
        ++lid->phase;
    case 2:
        lid->geometry->flags |= GroupDisabled;
        ++lid->phase;
    case 3:
        if (lid->timer) {
            lid->model.position.y += 10;
            lid->model.lightScale.w -= 2;
            if (lid->model.lightScale.w < 0)
                lid->model.lightScale.w = 0;
            --lid->timer;
        } else
            ++lid->phase;
        break;
    case 4:
        stage7ZoneState[lid->slot] = 0;
        return;
    }
    if (!areaIsActive(&lid->model.position, 0))
        return;
    advanceModelAnimation(&lid->model);
    updateModelBounds(&lid->model);
    drawModel(&lid->model, 2);
}

void drawTrapdoor(void *task)
{
    StageMechanism *lid = (StageMechanism *)task;
    if (!stageActive)
        return;
    if (lid->phase == 4)
        return;
    if (!areaIsActive(&lid->model.position, 0))
        return;
    advanceModelAnimation(&lid->model);
    updateModelBounds(&lid->model);
    drawModel(&lid->model, 2);
}

void createTrapdoor(CollisionGroup *geometry)
{
    StageMechanism *lid = (StageMechanism *)createTask(updateTrapdoor, 7000, sizeof(StageMechanism), "FUTA");
    if (lid) {
        lid->phase = 0;
        lid->index = 0;
        lid->timer = 0;
        lid->slot = geometry->index;
        initLegacyItem(&lid->model, (int *)(stageObjectData + trapdoors[lid->slot].offset), 0,
                       trapdoorFiles[lid->slot], 1);
        lid->model.position.x = trapdoors[lid->slot].x;
        lid->model.position.y = trapdoors[lid->slot].y;
        lid->model.position.z = trapdoors[lid->slot].z;
        lid->model.rotation.y = trapdoors[lid->slot].heading;
        lid->geometry = geometry;
        lid->alternate = drawTrapdoor;
        lid->group = 16;
    }
}

#define IN_ZONE() (actor->position.x >= hit->box.minX && actor->position.x <= hit->box.maxX && \
                   actor->position.z <= hit->box.maxZ && actor->position.z >= hit->box.minZ && \
                   actor->position.y <= hit->box.maxY && actor->position.y >= hit->box.minY)

// Response 2 forces action 80. A non-player can also trip a lid,
// but gets no vibration, flashing or forced ceiling response.
unsigned stage7ActorResponse(Actor *actor, Vec4 *, float *)
{
    TrapZone *hit;
    signed char area = stage7AreaAt(&actor->position), side;
    if (area >= 80 && area <= 87) {
        area -= 80;
        for (side = 0; side < 2; ++side) {
            if (!side)
                hit = &trapdoorZones[area][0];
            else
                hit = &trapdoorZones[area][1];
            if (IN_ZONE()) {
                if (actor->playerIndex <= 1)
                    stage7ZoneState[hit->index] = 2;
                else
                    stage7ZoneState[hit->index] = 1;
                return 0;
            }
        }
    }

    if (stageEffectFlags & 0x40000000) {
        if ((stageEffectFlags & 0x80000000) || !inCeilingTrapArea()) {
            stageEffectFlags &= ~0x40000000;
            return 0;
        }
        stageEffectFlags |= 0x20000000;
        if (actor->playerIndex <= 1)
            return 2;
        return 0;
    }
    if (area == 79) {
        hit = &gearZones[0];
        if (IN_ZONE()) {
            stageEffectFlags |= 0x20000;
            if (actor->playerIndex <= 1) {
                stageEffectFlags |= 0x2000000;
                setPlayerControlLock(1);
            }
        }
    } else if (area == 78 || area == 33) {
        hit = &gearZones[1];
        if (IN_ZONE()) {
            stageEffectFlags |= 0x40000;
            if (actor->playerIndex <= 1) {
                stageEffectFlags |= 0x4000000;
                setPlayerControlLock(1);
            }
        }
    }
    if (stageEffectFlags & 0x10000000) {
        hit = &gearZones[0];
        if (IN_ZONE())
            return 2;
    }
    if (stageEffectFlags & 0x8000000) {
        hit = &gearZones[1];
        if (IN_ZONE())
            return 2;
    }
    return 0;
}

#undef IN_ZONE
