#include "bleed.h"
#include "cut_actions.h"
#include "cut_orb.h"
#include "cut_sprites.h"
#include "life_effects.h"
#include "effect_render.h"
#include "enchantment.h"
#include "recorded_frame.h"
#include "settings.h"
#include "mission_event.h"
#include "model_motion.h"
#include "screen.h"
#include "stage_ripple.h"
#include "view.h"
#include "wind.h"
#include <cassert>
#include <initializer_list>

extern float roll;
extern int effectRoll;
static Actor actor;
static EquipmentAttachment item;
static JointPose joints[34];
static Vec4 value;
Portal *stagePortal;

void setTestSessionHost(bool value);
void setTestPositionActive(bool value);
extern int online;

static void command(int stage, int type)
{
    stageCutCommands[stage](&actor, &value, 12, type);
}

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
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

static unsigned color()
{
    assert(effectCount[0]);
    auto p = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[0];
    assert(p[0].bits == 46 && p[3].bits == 6);
    return p[25].bits;
}

static void checkSprites()
{
    command(0, 1);
    auto *moth = static_cast<MothFlash *>(taskHead->next);
    assert(moth->joint == 12 && moth->cut == eventCut);
    tick();
    assert(effectCount[0] == 8 && color() == 0x804010);
    assert(moth->sprites.life[7] == 10 && moth->sprites.position[7].x == 12);
    tick();
    assert(color() == 0x50804010);
    ++eventCut;
    tick();
    assert(!effectCount[0] && !(moth->taskFlags & TaskActive));
    finish();

    command(6, 0);
    auto *head = static_cast<HeadFlame *>(taskHead->next);
    tick();
    assert(head->center.x == 12 && head->time == 59 && effectCount[0] == 30);
    tick(1);
    assert(head->time == 59 && color() == 0x402030);
    head->life[1] = 0;
    tick();
    assert(!head->phase[1] && effectCount[0] == 30 && color() == 0x2d402030);
    for (int i = 2; i < 60; ++i)
        tick();
    assert(!head->time && effectCount[0] == 30);
    tick();
    assert(!effectCount[0]);
    finish();

    value.x = 90.75f;
    command(8, 0);
    auto *aura = static_cast<DarkAura *>(taskHead->next);
    assert(aura->time == 90);
    tick();
    assert(aura->center.x == 9 && aura->sprites.life[31] == 30 && effectCount[0] == 16);
    tick();
    assert(aura->sprites.life[31] == 29 && color() == 0x3c0a0a1e);
    actor.lighting.renderFlags = 0x400;
    tick();
    assert(!effectCount[0]);
    actor.lighting.renderFlags = 0;
    finish();

    item.trailIndex = 1;
    item.trail[0][0] = {2, 10, 200, 1};
    item.trail[0][1] = {22, 10, 200, 1};
    command(8, 1);
    auto *curse = static_cast<Curse *>(taskHead->next);
    tick();
    assert(effectCount[0] == 32 && curse->span.x == 20 && curse->sprites.position[0].x == 12);
    tick();
    assert(color() == 0x03202020 && curse->sprites.tile[0] == 3);
    for (int i = 2; i < 61; ++i)
        tick();
    assert(curse->time == 60);
    missionFlags = 0;
    tick();
    assert(!effectCount[0]);
    finish();
    missionFlags = SceneRunning;
}

static void checkDust()
{
    auto *dust = static_cast<CutDust *>(createCutDust());
    tick();
    assert(dust->center.z == 200 && dust->time == 999);
    assert(dust->sprites.position[59].y == -15 && dust->sprites.life[59] == 450);
    assert(effectCount[0] == 60 && color() == 0x282820);
    value = {5, 2, 20.75f, 1};
    command(3, 1);
    assert(stageWind && stageWind->period == 20 && stageWind->vertical == 2);
    stageWind->velocity.x = 5;
    dust->sprites.position[0].x = 1300;
    dust->sprites.life[1] = 0;
    tick();
    assert(effectCount[0] == 58 && color() == 0x01282820);
    assert(!dust->sprites.phase[0] && !dust->sprites.phase[1]);
    assert(dust->sprites.position[59].x == 1);
    dust->time = 10;
    tick();
    assert(dust->sprites.life[0] == 10);
    tick();
    assert(dust->sprites.alpha[0] == 2);
    finish();
    assert(!stageWind);
}

static void checkOrbs()
{
    for (int stage : {4, 17}) {
        command(stage, stage == 4 ? 7 : 0);
        auto *orb = static_cast<CutOrb *>(taskHead->next);
        assert(orb->joint == 12 && orb->center.x == 20 && orb->time == 70);
        assert(orb->next == orb->glow && orb->glow->source == &orb->center);
        joints[20].world.rows[3].x = 50;
        tick();
        assert(orb->center.x == 50 && orb->glow->alpha == 9);
        assert(orb->trails.point[3][17].x == 50 && orb->trails.life[3] == 9);
        auto *lines = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[0];
        auto *points = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[4];
        assert(lines[25].bits == 0x686e80b2 && lines[22 + 17 * 24].bits == 17);
        assert(points[25].bits == 0x026e80b2 && points[22 + 18 * 24].bits == 18);
        orb->trails.velocity[0].x = 2;
        tick();
        assert(orb->trails.point[0][0].x == 52 && orb->trails.point[0][1].x == 50);
        for (int i = 2; i < 21; ++i)
            tick();
        assert(orb->glow->alpha == 189);
        tick();
        assert(orb->glow->alpha == 180);
        for (int i = 22; i < 71; ++i)
            tick();
        assert(!orb->time && orb->glow->alpha == 35);
        ++eventCut;
        tick();
        assert(!effectCount[0] && orb->glow->stop);
        finish();
        joints[20].world.rows[3].x = 20;

        command(stage, stage == 4 ? 8 : 1);
        orb = static_cast<CutOrb *>(taskHead->next);
        assert(!orb->mode && !orb->time && taskCount == 3);
        tick();
        assert(effectCount[0] == 8);
        tick(1);
        assert(effectCount[0] == 8 && orb->trails.life[0] == 9);
        finish();
    }
}

static void checkEnchantment()
{
    currentStage = 6;
    setTestPositionActive(false);
    command(6, 1);
    auto *spell = cutEnchantment;
    assert(taskCount == 5 && spell->joint == 12 && spell->time == 60);
    assert(spell->inner->source == &spell->center && spell->outer->source == &spell->center);
    tick();
    assert(!spell->radius && spell->time == 59 && effectCount[0] == 50);
    tick();
    assert(spell->inner->radius == 0.6f && spell->outer->radius == 1.2f);
    assert(spell->sparks.tile[39] == 3 && color() == 0x14504060);

    // The second arc pass also goes to the first view.
    auto savedView = secondViewMatrix, savedProjection = secondProjection;
    secondViewMatrix = firstViewMatrix;
    secondProjection = firstProjection;
    gameFlags = SplitScreen;
    resetEffectQueue();
    runTasks(1);
    assert(effectCount[0] == 60 && effectCount[1] == 40 && spell->time == 58);
    gameFlags = 0;
    secondViewMatrix = savedView;
    secondProjection = savedProjection;

    for (int i = 2; i < 61; ++i)
        tick();
    assert(spell->mode == EnchantSteady && spell->time == 60 && spell->radius == 60);
    command(6, 2);
    assert(spell->mode == EnchantFading && spell->time == 60);
    for (int i = 0; i < 60; ++i)
        tick();
    assert(!spell->time && spell->radius == 1 && effectCount[0] == 10);
    tick();
    assert(spell->inner->stop && spell->outer->stop);
    finish();

    command(6, 1);
    missionFlags = 0;
    tick();
    assert(!(cutEnchantment->taskFlags & TaskActive));
    finish();
    missionFlags = SceneRunning;
    cutEnchantment = nullptr;
    command(6, 3);
    auto *burst = static_cast<EnchantBurst *>(taskHead->next);
    assert(burst->center.x == 12 && burst->time == 60);
    tick();
    assert(effectCount[0] == 30 && !burst->flash.alpha);
    tick();
    assert(effectCount[0] == 31 && burst->flash.radius == 2 && burst->flash.alpha == 80);
    for (int i = 2; i < 60; ++i)
        tick();
    assert(!burst->time && !burst->flash.life && burst->dust.phase[29] == 2);
    assert(effectCount[0] == 30 && color() == 0x804040);
    tick();
    assert(!effectCount[0]);
    finish();
}

static void checkTrackedEnchant()
{
    Vec4 position = {30, 10, 200, 1};
    online = 1;
    setTestSessionHost(true);
    clearRecordedEffects();
    unsigned savedMask = recordedEffectMask;
    recordedEffectMask = 3;
    auto *spell = static_cast<Enchantment *>(createEnchant(&position));
    assert(spell->id == 2 && recordedEffectMask == 7 && spell->time == 30);
    assert(shortEffectCount == 1 && shortEffects[0].type == 98 && shortEffects[0].option == 2);
    position.x += 5;
    tick();
    assert(spell->center.x == 35 && shortEffects[1].type == 99 && shortEffects[1].value[0] == 35);
    changeEnchant(spell, EnchantFading);
    assert(recordedEffectMask == 3 && shortEffects[2].type == 101 && shortEffects[2].option == 2);
    auto *burst = static_cast<EnchantBurst *>(endEnchant(&position));
    assert(shortEffectCount == 4 && shortEffects[3].type == 100 && burst->center.x == 35);
    tick();
    assert(spell->time == 29 && spell->radius == 30 && shortEffectCount == 4);
    finish();

    recordedEffectMask = ~0u;
    clearRecordedEffects();
    spell = static_cast<Enchantment *>(createEnchant(&position));
    assert(spell->id == 255);
    tick();
    changeEnchant(spell, EnchantFading);
    assert(!shortEffectCount);
    finish();
    recordedEffectMask = savedMask;

    setTestSessionHost(false);
    auto savedId = recordedEffectId;
    int savedTimer = recordedTimers[5];
    recordedEffectId = 5;
    recordedTimers[5] = 1;
    spell = static_cast<Enchantment *>(createEnchant(&position));
    tick();
    assert(spell->id == 5 && spell->mode == EnchantGrowing);
    tickRecordedTimers();
    tick();
    assert(spell->mode == EnchantFading && spell->radius == 30 && spell->time == 29);
    assert(!shortEffectCount);
    finish();
    recordedEffectId = savedId;
    recordedTimers[5] = savedTimer;
    online = 0;
}

static void checkDispatch()
{
    unsigned active = 0;
    for (int i = 0; i < 28; ++i) {
        if (!stageCutCommands[i])
            continue;
        active |= 1u << i;
        command(i, 999);
        assert(taskCount == 2);
    }
    assert(active == 0x203fd && stageCutCommands[2] == stageCutCommands[7]);
    value = {0, 10, 200, 1};
    command(3, 0);
    assert(taskHead->next->update == updateLifeEffect);
    finish();

    value = {4, 0, 0, 0};
    for (int stage : {0, 2, 3, 4, 7}) {
        command(stage, stage == 3 ? 2 : 0);
        assert(taskCount == 4);
        auto *spray = static_cast<CutSpray *>(taskHead->next->next);
        assert(spray->joint == 12 && spray->flags == 1);
        assert((stage == 4 ? spray->direction.z : spray->direction.x) == 1.6f);
        finish();
    }
    currentStage = 0;
    joints[12].world.rows[3] = {9000, 0, -7500, 1};
    for (int type = 1; type <= 3; ++type) {
        command(4, type);
        assert(taskCount == 4 && taskHead->next->update == updateStageRipple);
        auto *spray = static_cast<WaterSpray *>(taskHead->next->next);
        assert(spray->center.x == 9000 && spray->region);
        if (type == 1)
            assert(spray->update == updateFineSpray);
        else
            assert(spray->update == updateWaterSpray && spray->spread == type - 2);
        finish();
    }
    for (int type = 4; type <= 6; ++type) {
        command(4, type);
        auto *bleed = static_cast<Bleed *>(taskHead->next);
        assert(bleed->joint == 11 && bleed->flags == (type == 4 ? 5 : type == 5 ? 7 : 4));
        finish();
    }
    Portal portal = {};
    command(4, 9);
    stagePortal = &portal;
    portal.visible = 1;
    command(4, 9);
    assert(!portal.visible);
    stagePortal = nullptr;
}

void checkCutCommands()
{
    auto *savedCamera = primaryCamera;
    auto savedStage = currentStage;
    auto savedCut = eventCut;
    auto savedRoll = roll;
    auto savedEffectRoll = effectRoll;
    auto savedMode = regionalEffectMode;
    auto savedView = firstViewMatrix, savedProjection = firstProjection;
    Camera camera = {};
    camera.eye = {0, 0, 0, 1};
    camera.target = {0, 0, 200, 1};
    primaryCamera = &camera;
    firstViewMatrix = firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    stageSignals = gameFlags = 0;
    missionFlags = SceneRunning;
    regionalEffectMode = 0;
    roll = 0.5f;
    effectRoll = -1;
    actor.lighting.joints = joints;
    actor.attachment = &item;
    for (int i = 0; i < 34; ++i) {
        joints[i].world = identity;
        joints[i].world.rows[3] = {float(i), 10, 200, 1};
    }
    checkSprites();
    checkDust();
    checkOrbs();
    checkEnchantment();
    checkTrackedEnchant();
    checkDispatch();
    primaryCamera = savedCamera;
    currentStage = savedStage;
    eventCut = savedCut;
    roll = savedRoll;
    effectRoll = savedEffectRoll;
    regionalEffectMode = savedMode;
    firstViewMatrix = savedView;
    firstProjection = savedProjection;
    missionFlags = 0;
}
