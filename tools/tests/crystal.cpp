#include "effect_render.h"
#include "crystal.h"
#include "stage_drips.h"
#include "stage_ripple.h"
#include "terrain.h"
#include "screen.h"
#include "stage.h"
#include "view.h"
#include <cassert>

void setTestPositionActive(bool value);
extern int effectRoll;
extern float roll;

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
}

static void stop()
{
    stageSignals = EndStage;
    tick();
    tick();
    stageSignals = 0;
    assert(taskCount == 2);
}

static const EffectWord *packet(unsigned i)
{
    assert(i < effectCount[0]);
    return EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[i];
}

float terrainMaterialHeight(const Vec4 *p, unsigned char *surface)
{
    assert(p->x == 0 && p->y == -100 && p->z == 400);
    *surface = 6;
    return 80;
}

static void checkDrips()
{
    DripOrigin origin = {{100, 801, -15999, 1}, {200, 801, 0, 1}};
    auto *drops = startStageDrips(&origin);
    tick();
    assert(drops->ground[0] == 100 && drops->position[0].y == 1);
    assert(drops->delay[0] == 24 && !effectCount[0]);
    drops->delay[0] = drops->delay[1] = drops->delay[2] = 1;
    drops->position[1].z = -16000;
    tick();
    assert(effectCount[0] == 2 && drops->phase[0] == 1);
    assert(packet(0)[25].bits == 0x20606060 && packet(0)[22].scalar == 96);
    tick();
    assert(drops->phase[0] == 2 && !drops->speed[0]);
    tick();
    assert(drops->position[0].y == 1.5f && drops->speed[0] == 0.5f);
    drops->position[0].y = drops->position[1].y = 99.5f;
    origin.previousPosition.x = -198;
    resetEffectQueue();
    updateStageDrips(drops);
    assert(!drops->phase[0] && !drops->phase[1] && drops->position[0].y == 100);
    assert(!drops->phase[2] && drops->position[2].y == 2.5f);
    assert(taskCount == 4 && drops->prev->update == updateWideRipple);
    stop();
}

static void checkGlints()
{
    primaryCamera->eye = {0, 0, 0, 1};
    primaryCamera->target = {0, 0, 1, 1};
    auto *glint = startGlisten();
    assert(taskCount == 4 && glint->prev->update == updateCrystals);
    auto *field = static_cast<Crystals *>(glint->prev);
    setTestPositionActive(false);
    tick();
    assert(effectCount[0] == 2 && glint->position.y == 70 && glint->timer == 51);
    assert(glint->interval == 17 && glint->core == 4.5f && glint->rays == 3);
    assert(packet(0)[25].bits == 0x1a9676bc && packet(1)[26].scalar == 160.5f / 256);
    assert(packet(1)[2].scalar == packet(0)[2].scalar * 2);
    glint->material = 1;
    tick();
    assert(!effectCount[0] && glint->core == 4.75f);
    glint->timer = 34;
    tick();
    assert(glint->phase == 2 && glint->timer == 34);
    glint->timer = 17;
    tick();
    assert(glint->phase == 3 && glint->core == 4.5f);
    glint->timer = 0;
    tick();
    assert(!glint->phase && glint->delay == 30 && !glint->core);
    primaryCamera->eye = crystalSites[0];
    primaryCamera->eye.x += 3001;
    setTestPositionActive(true);
    tick();
    assert(!field->phase[0][0]);
    --primaryCamera->eye.x;
    tick();
    assert(field->phase[0][0] == 1 && field->timer[0][0] == 51);
    assert(packet(0)[25].bits == 0x349676bc);
    assert(packet(0)[18].scalar == crystalSites[0].x);
    setTestPositionActive(false);
    tick();
    assert(!effectCount[0] && field->timer[0][0] == 51);
    stop();
}

static void checkColumns()
{
    auto *drops = startWaterDrops();
    assert(drops->height[0] == 1023 && drops->height[44] == 2349);
    // Isolate the first site and exercise its distance test.
    for (int i = 1; i < 45; ++i)
        drops->base[i].x = 80000;
    primaryCamera->target = drops->base[0];
    primaryCamera->target.x += 3000;
    tick();
    assert(!drops->active[0] && !effectCount[0]);
    --primaryCamera->target.x;
    tick();
    auto &column = drops->columns[0];
    assert(effectCount[0] == 20 && column.timer[0] == 153);
    assert(column.position[13].y == -6084 && column.position[14].y == -5061);
    assert(packet(13)[25].bits == 0x44808080 && packet(14)[25].bits == 0xa0808080);
    column.position[0].y = -5062;
    tick();
    assert(!column.phase[0] && column.tile[14] == 3 && column.timer[14] == 79);
    assert(effectCount[0] == 20 && packet(14)[25].bits == 0x50808080);
    ++primaryCamera->target.x;
    tick(1);
    assert(effectCount[0] == 20);
    tick();
    assert(!effectCount[0] && column.timer[14] == 79);
    stop();
}

static void checkWind()
{
    setTestPositionActive(true);
    auto *wind = startCrystalWind();
    roll = 0.75f;
    tick();
    assert(effectCount[0] == 48 && !effectCount[1]);
    assert(packet(0)[25].bits == 0x20808080 && packet(0)[26].scalar == 0.5f / 256);
    assert(packet(12)[26].scalar == 97.0f / 256);
    assert(wind->position[0][0].x == 5453 && wind->position[0][0].z == -9668.5f);
    assert(wind->position[2][0].x == 6531.5f && wind->position[2][0].z == -10447);
    wind->timer[0][0] = 0;
    tick();
    assert(effectCount[0] == 47 && !wind->phase[0][0]);
    assert(wind->position[1][0].x == 5765 && wind->position[2][0].z == -10439);
    setTestPositionActive(false);
    tick();
    assert(!effectCount[0] && wind->timer[1][0] == 14);
    stop();
}

void checkCrystalEffects()
{
    auto *savedCamera = primaryCamera;
    auto view = firstViewMatrix, projection = firstProjection;
    auto stage = currentStage;
    auto unit = roll;
    auto random = effectRoll;
    auto active = positionIsActive(crystalSites);
    Camera camera = {};
    primaryCamera = &camera;
    currentStage = 4;
    firstViewMatrix = identity;
    firstViewMatrix.rows[3].z = 20000;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00002f;
    effectRoll = -1;
    roll = 0.5f;
    checkDrips();
    checkGlints();
    checkColumns();
    checkWind();
    setTestPositionActive(active);
    currentStage = stage;
    primaryCamera = savedCamera;
    firstViewMatrix = view;
    firstProjection = projection;
    effectRoll = random;
    roll = unit;
}
