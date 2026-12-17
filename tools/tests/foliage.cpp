#include "flame_effects.h"
#include "effect_render.h"
#include "cut_actions.h"
#include "foliage.h"
#include "stage_rain.h"
#include "stage_ripple.h"
#include "stage_resources.h"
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

static void checkStageWind()
{
    const float horizontal[] = {1, 0.5f, 0.5f, 1, 0.5f, 0.3f, 0.4f, 0.3f, 1};
    const float vertical[] = {0.1f, 0, 0.4f, 0.4f, 0.4f, 0, 1, 0, 0};
    const int period[] = {3000, 300, 60, 3000, 60, 300, 300, 300, 60};
    primaryCamera->eye = {0, 0, 0, 1};
    primaryCamera->target = {0, 0, 1, 1};
    for (int layout = 0; layout < 2; ++layout) {
        stageLayout = layout;
        for (int stage = 0; stage <= 18; ++stage) {
            currentStage = stage;
            stagePortal = nullptr;
            auto *wind = startStageWind(stage);
            int i = stage < 9 ? stage : stage == 11 ? 5 : 2;
            assert(wind == stageWind && wind->period == period[i]);
            assert(wind->horizontal == horizontal[i] && wind->vertical == vertical[i]);
            if (!layout && stage == 4)
                assert(stagePortal && stagePortal->position.x == 11363.3f && !stagePortal->heading);
            else if (!layout && stage == 17)
                assert(stagePortal && stagePortal->position.z == -8890 && stagePortal->heading == 1.5707964f);
            else
                assert(!stagePortal);
            assert(taskCount == (stagePortal ? 2 : 0) + (stage == 4 ? 7 : stage == 6 ? 5 : stage == 7 || stage == 3 ? 4 : 3));
            stop();
            assert(!stageWind && !stagePortal);
        }
    }
}

static void checkCherry()
{
    currentStage = 3;
    primaryCamera->eye = {6000, -1100, -2600, 1};
    primaryCamera->target = {6000, -1100, -2599, 1};
    auto *petals = startCherryPetals();
    tick();
    assert(petals->center.z == -2300 && petals->position[0].y == -1349.5f);
    assert(petals->alpha[0] == 119 && packet(0)[25].bits == 0xee744444);
    assert(effectCount[0] == 20 && packet(0)[26].scalar == 520.0f / 4096);
    petals->position[0] = {5541, -1020, -2782, 1};
    petals->position[1] = {6510, -1020, -2300, 1};
    petals->position[2] = {6000, -1020, -1824, 1};
    tick();
    assert(petals->position[0].y == -1020 && petals->alpha[0] == 118);
    assert(petals->position[1].y == -1450 && petals->position[1].x == 6000);
    assert(petals->position[2].y == -1019.5f && petals->alpha[2] == 119);
    assert(taskCount == 4 && petals->prev->update == updateStageRipple);
    tick();
    assert(petals->alpha[0] == 117);
    stop();
}

static void checkMaple()
{
    currentStage = 6;
    for (auto &box : mapleRegions) {
        Vec4 p = {box.minX, box.minY, box.minZ, 1};
        assert(inMapleRegion(&p));
        p = {box.maxX, box.maxY, box.maxZ, 1};
        assert(inMapleRegion(&p));
    }
    primaryCamera->eye = {3000, -2600, -6200, 1};
    primaryCamera->target = {3000, -2600, -6199, 1};
    auto *leaves = startMapleLeaves();
    tick();
    assert(leaves->position[0].y == -2749.5f && leaves->alpha[0] == 20);
    assert(effectCount[0] == 20 && packet(0)[25].bits == 0x14c3945a);
    assert(packet(1)[25].bits == 0x14c37864 && packet(0)[22].scalar == 16);
    leaves->position[0].z = -6700;
    leaves->position[0].y = -2600;
    leaves->position[1].x = 2700;
    tick();
    assert(leaves->alpha[0] == 10 && leaves->alpha[1] == 40 && effectCount[0] == 19);
    tick();
    assert(!leaves->alpha[0] && leaves->phase[0]);
    tick();
    assert(!leaves->phase[0] && effectCount[0] == 18);
    stop();
}

static void checkWindSites()
{
    setTestPositionActive(false);
    auto *wind = startStage6Wind();
    tick();
    tick();
    assert(!effectCount[0] && wind->timer[0][0] == 14);
    assert(wind->position[0][0].z == -3347 && wind->position[3][0].z == -615);
    assert(wind->position[9][0].x == 4516);
    setTestPositionActive(true);
    tick(1);
    assert(effectCount[0] == 160 && packet(15)[25].bits == 0x10808080);
    assert(packet(0)[22].scalar == -120 && packet(0)[23].scalar == 0);
    stop();
}

static void checkCampfire()
{
    auto *savedOther = secondaryCamera;
    auto flags = gameFlags;
    gameFlags = SplitScreen;
    Camera other = {};
    secondaryCamera = &other;
    currentStage = 6;
    setTestPositionActive(false);
    createStage6Fire();
    auto *fire = static_cast<Campfire *>(taskHead->next);
    assert(fire->center.x == 3418 && fire->center.y == -4893 && fire->center.z == -1963);
    primaryCamera->eye = other.eye = fire->center;
    tick();
    assert(!fire->phase[0] && !effectCount[0]);
    setTestPositionActive(true);
    primaryCamera->eye.x += 3000;
    other.eye.x -= 3000;
    tick();
    assert(!fire->phase[0] && !effectCount[0]);
    other.eye.x += 1;
    tick();
    assert(effectCount[0] == 64 && !effectCount[1] && fire->life[63] == 15);
    assert(packet(0)[25].bits == 0x78803010 && packet(63)[22].scalar == -30);
    assert(packet(0)[26].scalar == 64.5f / 256 && packet(0)[27].scalar == 160.5f / 256);
    other.eye.x -= 1;
    tick();
    assert(!effectCount[0] && fire->life[0] == 15);
    primaryCamera->eye.x -= 1;
    Wind wind = {};
    wind.velocity = {1, 0, 0, 0};
    stageWind = &wind;
    fire->life[1] = 0;
    tick();
    assert(fire->position[0].x == 3419 && fire->life[0] == 14 && fire->alpha[0] == 112);
    assert(!fire->phase[1] && effectCount[0] == 63);
    tick(1);
    assert(fire->position[0].x == 3419 && effectCount[0] == 63);
    tick();
    tick();
    assert(fire->phase[1] && fire->tile[0] == 3 && fire->life[0] == 12);
    stop();
    stageWind = nullptr;
    secondaryCamera = savedOther;
    gameFlags = flags;
}

static void checkStageMist()
{
    currentStage = 5;
    primaryCamera->eye = {5000, -900, -4000, 1};
    primaryCamera->target = {5000, -900, -3980, 1};
    auto *mist = createStageMist();
    tick();
    assert(mist->center.z == -3800 && mist->position[47].y == -15);
    assert(mist->life[47] == 900 && mist->radius[0] == 135 && !effectCount[0]);
    Wind wind = {};
    wind.velocity = {1, 0, 2, 0};
    stageWind = &wind;
    tick();
    tick();
    assert(mist->position[0].x == 5002 && mist->position[0].z == -3796);
    assert(effectCount[0] == 24 && !effectCount[1] && packet(23)[25].bits == 0x0132281e);
    assert(packet(0)[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    mist->center = {6000, -900, -13000, 1};
    tick(1);
    assert(effectCount[0] == 24 && mist->life[0] == 898);
    mist->center = {0, 0, 0, 1};
    tick(1);
    assert(effectCount[0] == 48);
    stageWind = nullptr;
    mist->life[0] = 4;
    mist->position[1].x += 1200;
    tick();
    assert(mist->alpha[0] == 1 && !mist->phase[1]);
    tick();
    assert(!mist->alpha[0] && mist->phase[1] && mist->life[1] == 900);
    stop();

    currentStage = 7;
    primaryCamera->eye = {-500, -1000, -700, 1};
    primaryCamera->target = {-500, -1000, -500, 1};
    roll = 0.25f;
    mist = createStageMist();
    tick();
    assert(mist->position[0].y == 0.5f && mist->velocity[0].x == -0.175f);
    tick();
    tick();
    assert(mist->life[0] == 898 && !effectCount[0]);
    mist->center.x = 500;
    tick(1);
    assert(mist->alpha[0] == 1 && effectCount[0] == 48 && packet(0)[25].bits == 0x005a5046);
    assert(packet(0)[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
    assert(packet(0)[27].scalar == 192.5f / 256 && packet(0)[22].scalar < -112);
    stop();
}

void checkFoliage()
{
    auto *savedCamera = primaryCamera;
    auto *savedWind = stageWind;
    auto *savedPortal = stagePortal;
    auto view = firstViewMatrix, projection = firstProjection;
    auto stage = currentStage;
    auto layout = stageLayout;
    auto unit = roll;
    auto random = effectRoll;
    auto active = positionIsActive(stage6WindSites);
    Camera camera = {};
    primaryCamera = &camera;
    stageWind = nullptr;
    firstViewMatrix = identity;
    firstViewMatrix.rows[3].z = 12000;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00005f;
    effectRoll = -1;
    roll = 0.5f;
    checkStageWind();
    checkCherry();
    checkMaple();
    checkWindSites();
    checkCampfire();
    checkStageMist();
    setTestPositionActive(active);
    currentStage = stage;
    stageLayout = layout;
    primaryCamera = savedCamera;
    stageWind = savedWind;
    stagePortal = savedPortal;
    firstViewMatrix = view;
    firstProjection = projection;
    effectRoll = random;
    roll = unit;
}
