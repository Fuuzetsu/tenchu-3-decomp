#include "effect_render.h"
#include "lava.h"
#include "screen.h"
#include "stage.h"
#include "view.h"
#include "wind.h"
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

static void checkVents()
{
    startLavaEffects();
    assert(taskCount == 6);
    stop();
    auto *channel = startChannelSteam();
    assert(channel->delay == 50);
    effectRoll = 0;
    primaryCamera->eye = channelVents[0];
    primaryCamera->eye.x += 2000;
    for (int i = 0; i < 51; ++i)
        updateChannelSteam(channel);
    assert(!channel->delay && taskCount == 3);
    --primaryCamera->eye.x;
    updateChannelSteam(channel);
    assert(taskCount == 4 && channel->next->update == updateWideSteam);
    auto *cloud = static_cast<Steam *>(channel->next);
    assert(cloud->life == 140 && cloud->direction.y == -1.5f);
    auto *pipe = startPipeSteam();
    pipe->delay = 0;
    primaryCamera->eye = pipeVents[0];
    updatePipeSteam(pipe);
    auto *vent = startLavaVents();
    vent->delay = 0;
    primaryCamera->eye = lavaVents[0];
    updateLavaVents(vent);
    assert(taskCount == 8);
    stop();
    effectRoll = -1;
}

static void checkSteam()
{
    Vec4 velocity = {0, -1, 0, 0};
    auto *a = createSteam(pipeVents, &velocity, 64);
    auto *b = createWideSteam(channelVents, &velocity, 64);
    tick();
    assert(a->size[0] == 15 && b->size[0] == 40 && b->timer[0] == 30);
    assert(effectCount[0] == 80 && effectCount[1] == 80);
    tick();
    assert(a->size[0] == 17 && b->size[0] == 41);
    assert(b->position[0].x == channelVents[0].x + 1 && a->velocity[0].y == -0.97f);
    assert(packet(0)[25].bits == 0x1e131515 && packet(79)[3].bits == 6);
    a->timer[0] = b->timer[0] = 0;
    a->life = 60;
    tick();
    assert(a->phase[0] && !b->phase[0]);
    stop();
}

static void checkSpray()
{
    auto *spray = createLavaSpray(lavaVents, 70);
    tick();
    assert(spray->tile[0] == 1 && spray->timer[0] == 30);
    assert(effectCount[0] == 16 && effectCount[1] == 16);
    tick();
    assert(spray->tile[0] == 2 && spray->timer[0] == 29);
    assert(packet(7)[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
    assert(packet(8)[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    assert(packet(0)[25].bits == 0x783c3c3c && packet(0)[26].scalar == 64.5f / 256);
    stop();
}

static void checkSmoke()
{
    auto *smoke = startLavaSmoke();
    primaryCamera->target.y = -1251;
    tick();
    assert(!effectCount[0] && !smoke->phase[0]);
    primaryCamera->target.y = -1250;
    primaryCamera->eye.z = -2700;
    tick();
    assert(smoke->center.z == -2300 && smoke->timer[49] == 196);
    assert(effectCount[0] == 49 && !effectCount[1]);
    primaryCamera->eye.z = -2699;
    tick(1);
    assert(effectCount[0] == 24 && smoke->timer[49] == 196);
    primaryCamera->eye.z = -2701;
    tick();
    assert(smoke->center.z == -4200 && smoke->timer[0] == 200 && !smoke->phase[0]);
    assert(packet(0)[25].bits == 0x017b7869 && packet(1)[25].bits == 0x02943000);
    tick();
    assert(effectCount[0] == 50 && smoke->position[0].z == -4200);
    stop();
}

static void checkDoors()
{
    auto *doors = startLavaDoors();
    setTestPositionActive(false);
    tick();
    assert(!effectCount[0] && doors->corners[9][3].z == -2910);
    setTestPositionActive(true);
    tick(1);
    assert(effectCount[0] == 20 && !effectCount[1]);
    assert(packet(0)[22].scalar == 1260 && packet(0)[23].scalar == 1753);
    assert(packet(0)[25].bits == 0xbc5f554b && packet(0)[2].scalar == 4090);
    assert(packet(10)[1].bits == EFFECT_ADDRESS(subtractTextureQuad));
    assert(packet(10)[22].scalar == 1258 && packet(10)[23].scalar == 1752);
    for (auto &corner : doors->corners[0])
        corner.z = -7000;
    tick();
    assert(effectCount[0] == 18);
    doors->corners[0][0].z = -2000;
    tick();
    assert(effectCount[0] == 20);
    stop();
}

void checkLava()
{
    auto *savedCamera = primaryCamera;
    auto *savedWind = stageWind;
    auto view = firstViewMatrix, view2 = secondViewMatrix;
    auto projection = firstProjection, projection2 = secondProjection;
    auto flags = gameFlags;
    auto unit = roll;
    auto random = effectRoll;
    auto active = positionIsActive(lavaDoorCenters);
    Camera camera = {};
    Wind wind = {};
    primaryCamera = &camera;
    stageWind = &wind;
    wind.velocity.x = 1;
    gameFlags = SplitScreen;
    firstViewMatrix = identity;
    firstViewMatrix.rows[3].z = 6000;
    secondViewMatrix = firstViewMatrix;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.0001f;
    secondProjection = firstProjection;
    effectRoll = -1;
    roll = 0.5f;
    checkVents();
    checkSteam();
    checkSpray();
    checkSmoke();
    checkDoors();
    setTestPositionActive(active);
    gameFlags = flags;
    primaryCamera = savedCamera;
    stageWind = savedWind;
    firstViewMatrix = view;
    secondViewMatrix = view2;
    firstProjection = projection;
    secondProjection = projection2;
    effectRoll = random;
    roll = unit;
}
