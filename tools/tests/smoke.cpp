#include "effect_render.h"
#include "smoke.h"
#include "stage0_regions.h"
#include "stage_control.h"
#include "view.h"
#include <cassert>

extern float roll;
extern int effectRoll;
void ignoreWindRegion(SmokeWind *) {}
int showAllSmoke(SmokeParticle *) { return 0; }

static void checkWind()
{
    SmokeWind wind = {};
    Actor player = {};
    Actor *old = playerActors[0];
    playerActors[0] = &player;
    wind.selectRegion = selectWindRegion;
    const Vec4 tests[7] = {
        {600, 0, -11000}, {3700, 0, -10000}, {3600, 0, -800}, {4499, 0, -5000},
        {4501, 0, -5000}, {2400, 0, -5200}, {2000, 0, -9700}
    };
    for (int i = 0; i < 7; ++i) {
        player.stagePosition = tests[i];
        selectWindRegion(&wind);
        assert(wind.region == &stage0Regions.wind[i] && wind.top == -200 && wind.bottom == -650);
    }
    assert(wind.region->minX == -6870 && wind.region->maxZ == 2635);
    player.stagePosition = {4500, 0, -5000};
    wind.frames = 301;
    roll = 0.75f;
    effectRoll = 18;
    advanceSmokeWind(&wind);
    assert(!wind.region && wind.frames == 118 && wind.target.x == 10);
    assert(wind.velocity.x == 0.2f && wind.velocity.y == 0.2f);
    advanceSmokeWind(&wind);
    assert(wind.velocity.x == 0.4f && wind.velocity.y == 0.2f);
    playerActors[0] = old;
}

static void checkCorners()
{
    firstViewMatrix = firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = 1.0f / 32;
    SmokeParticle particle = {};
    particle.position = {64, 64, 0.5f, 1};
    particle.size = 1;
    resetEffectQueue();
    drawSmoke(&particle);
    assert(effectCount[0] == 1);
    auto *packet = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[0];
    assert(packet[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>) && packet[3].bits == 44);
    assert(packet[25].bits == 0x18606060);
    particle.position.x += 10;
    drawSmoke(&particle);
    assert(effectCount[0] == 1);
}

static void checkEmitter()
{
    int before = taskCount;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = 0.001f;
    firstProjection.rows[2].z = 0;
    firstProjection.rows[3].z = 0.5f;
    Vec4 anchor = {0, 0, 0, 1}, offset = {};
    primaryCamera->eye = anchor;
    primaryCamera->angles.y = 0;
    stageViewMode = 0;
    roll = 0.5f;
    SceneSmoke scene;
    assert(startSceneSmoke(&anchor, &offset, &scene, 0));
    auto *smoke = scene.emitter;
    assert(taskCount == before + 2 && smoke->wind == scene.wind && smoke->offset == &offset);
    auto &particle = smoke->particles[0];
    assert(particle.owner == smoke && particle.size == 4.5f && particle.life == 255);
    resetEffectQueue();
    smoke->update(smoke);
    assert(smoke->center.z == 100 && particle.delay == -1 && !effectCount[0]);
    primaryCamera->eye.x = 300;
    smoke->update(smoke);
    assert(smoke->center.z == -100 && effectCount[0] == 32 && particle.life == 253);
    resetEffectQueue();
    smoke->alternate(smoke);
    assert(effectCount[0] == 24 && particle.life == 253);
    particle.position = {301, -501, -301, 1};
    moveSmoke(&particle);
    assert(particle.position.x == -300 && particle.position.y == 10 && particle.position.z == 300);
    particle.life = 1;
    moveSmoke(&particle);
    assert(particle.delay == 18 && particle.life == 255 && particle.size == 3);
    smoke->bounds = {-10, 10, -10, 10, -200, -650};
    particle.position = {0, -675, 0, 1};
    assert(smokeInsideRegion(&particle));
    particle.position.y = -700;
    assert(!smokeInsideRegion(&particle));
    stageSignals = EndStage;
    runTasks(0);
    runTasks(0);
    stageSignals = 0;
    assert(taskCount == before);
}

void checkSmoke()
{
    auto savedCamera = *primaryCamera;
    auto savedView = firstViewMatrix, savedProjection = firstProjection;
    auto savedMode = stageViewMode;
    float savedRoll = roll;
    int savedEffectRoll = effectRoll;
    checkWind();
    checkCorners();
    checkEmitter();
    resetEffectQueue();
    *primaryCamera = savedCamera;
    firstViewMatrix = savedView;
    firstProjection = savedProjection;
    stageViewMode = savedMode;
    roll = savedRoll;
    effectRoll = savedEffectRoll;
}
