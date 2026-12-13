#include "effect_render.h"
#include "ending_effects.h"
#include "mission_event.h"
#include "stage_resources.h"
#include "view.h"
#include <cassert>
#include <cmath>

void setTestPositionActive(bool active);
extern float roll;

static void tick(int mode = 0)
{
    resetEffectQueue();
    runTasks(mode);
    assert(!effectCount[1]);
}

static void finish()
{
    stageSignals = EndStage;
    tick();
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
}

static const EffectWord *packet(unsigned index)
{
    assert(index < effectCount[0]);
    return EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[index];
}

static void checkSpotlight()
{
    Vec4 from = {0, 0, 200, 1}, to = {0, 100, 200, 1};
    currentStage = 0;
    createStage6Spotlights();
    assert(taskCount == 2);
    auto *light = createSpotlight(&from, &to, 10, 20, 0x40102030);
    light->drift = 0.25f;
    tick(1);
    assert(!effectCount[0]);
    setTestPositionActive(true);
    tick(1);
    assert(!effectCount[0]);
    primaryCamera->target.z = 3201;
    tick();
    assert(!light->cone.phase && !effectCount[0]);
    primaryCamera->target.z = 200;
    tick();
    assert(effectCount[0] == 36 && light->cone.phase == 1);
    assert(light->rings.distance[0] == 0.25f && std::abs(light->rings.distance[9] - 0.15f) < 0.001f);
    assert(light->spiral.radius[0] == 20 && light->spiral.angle[0] == 0.01f);
    assert(packet(0)[1].bits == EFFECT_ADDRESS((drawSolidFace<TriangleStrip, BlendOne>)));
    assert(packet(0)[24].bits == 0x20302010 && packet(0)[32].bits == 0x00302010);
    assert(packet(6)[25].bits == 0x30302010 && packet(16)[25].bits == 0x40302010);
    tick(1);
    assert(effectCount[0] == 36 && light->rings.distance[0] == 0.25f);

    // Each of the ten ring centers is visible but all four corners are outside.
    firstProjection.rows[0].x = 1;
    resetEffectQueue();
    drawSpotRings(light, &light->rings);
    assert(effectCount[0] == 10);
    firstViewMatrix.rows[3].x = 100;
    resetEffectQueue();
    drawSpotRings(light, &light->rings);
    assert(!effectCount[0]);
    firstViewMatrix = identity;
    firstProjection.rows[0].x = 0.001f;

    currentStage = 26;
    stageEventIndex = 1;
    eventCut = 1;
    tick();
    assert(!effectCount[0] && light->rings.distance[0] == 0.25f);
    eventCut = 0;
    tick();
    assert(effectCount[0] == 36 && light->rings.distance[0] == 0.5f);
    tick(1);
    assert(!effectCount[0]);
    stopSpotlight(light);
    tick();
    assert(!(light->taskFlags & TaskActive));
    finish();

    currentStage = 6;
    createStage6Spotlights();
    auto *second = static_cast<Spotlight *>(taskHead->next);
    auto *first = static_cast<Spotlight *>(second->next);
    assert(taskCount == 4 && first->origin.z == -1901 && second->origin.z == -2036);
    assert(first->axis.z == 25 && second->axis.z == -16);
    finish();
}

static void checkEnergy()
{
    currentStage = 9;
    eventCut = 4;
    eventFrame = 150;
    auto *energy = static_cast<CutEnergy *>(createCutEnergy(eventCut));
    auto *light = energy->light;
    assert(energy->group == 3 && light->group == 17 && light->nearRadius == 100);
    tick();
    assert(light->spin == 0.01f);
    ++eventFrame;
    tick();
    assert(light->spin == 0.025f);
    ++eventCut;
    tick();
    assert(light->stop && !(energy->taskFlags & TaskActive));
    finish();
    setTestPositionActive(false);

    auto *shot = static_cast<CutShot *>(createCutShot());
    tick();
    assert(shot->glow->source == &shot->position && shot->delay == 80);
    Vec4 start = shot->position;
    for (int i = 0; i < 81; ++i)
        tick();
    assert(shot->phase == 2 && shot->position.x == start.x && shot->time == 18);
    for (int i = 0; i < 18; ++i)
        tick();
    assert(!shot->time && std::abs(distanceXYZ(&start, &shot->position) - 180) < 0.01f);
    tick();
    assert(shot->glow->mode == EnchantFading && shot->glow->time == 30);
    // End the stage while the glow still points into its parent task.
    finish();
}

static void checkWind()
{
    currentStage = 4;
    Vec4 direction = {241, 0, 0, 0};
    auto *wind = static_cast<CutWind *>(createCutWind(&direction, eventCut));
    tick();
    assert(effectCount[0] == 16 && packet(0)[25].bits == 0x40606060);
    assert(packet(0)[27].scalar == 0.5f / 256 && wind->center.z == 200);
    currentStage = 9;
    stageLayout = 1;
    tick();
    assert(wind->position[15].x == 241 && !wind->phase[15]);
    assert(effectCount[0] == 16 && packet(0)[25].bits == 0x20606060);
    assert(packet(0)[27].scalar == 192.5f / 256);
    stageLayout = 0;
    missionFlags = 0;
    tick();
    assert(packet(0)[25].bits == 0x60606060 && wind->position[15].x == 0);
    ++eventCut;
    tick();
    assert(!effectCount[0]);
    finish();
}

void checkEndingEffects()
{
    Camera camera = {};
    camera.eye = {0, 0, 0, 1};
    camera.target = {0, 0, 200, 1};
    auto *savedCamera = primaryCamera;
    auto savedView = firstViewMatrix, savedProjection = firstProjection;
    auto savedStage = currentStage, savedCut = eventCut, savedFrame = eventFrame;
    auto savedLayout = stageLayout;
    auto savedEvent = stageEventIndex;
    float savedRoll = roll;
    primaryCamera = &camera;
    firstViewMatrix = firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    missionFlags = SceneRunning;
    roll = 0.5f;
    checkSpotlight();
    checkEnergy();
    checkWind();
    primaryCamera = savedCamera;
    firstViewMatrix = savedView;
    firstProjection = savedProjection;
    currentStage = savedStage;
    stageLayout = savedLayout;
    stageEventIndex = savedEvent;
    eventCut = savedCut;
    eventFrame = savedFrame;
    roll = savedRoll;
}
