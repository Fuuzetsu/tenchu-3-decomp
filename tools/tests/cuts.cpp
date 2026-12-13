// Exercise the saved-frame callbacks with the task scheduler. Record
// requests at the boundary between the cutscene and each visual effect.
#include "block_pool.h"
#include "blood_effects.h"
#include "cut_actions.h"
#include "enemy.h"
#include "ground_effects.h"
#include "mission_event.h"
#include "save.h"
#include "settings.h"
#include "stage_props.h"
#include "stage_ripple.h"
#include <cassert>
#include <initializer_list>

signed char stageEventIndex;
short eventCut, eventFrame;
unsigned short stageLayout, gameLanguage;
unsigned stageSignals, repeatButtons[2], missionFlags;
GameProgress progress;
StageActors stageActors;
static Actor player;
Actor *playerActors[2] = {&player};
Portal *stagePortal;
Task *stage26Waterfall;

enum Action {
    Change, Death, Explosion, Shimmer, Life, Mystic, Blood, Drops, Mark,
    Trail, PortalColor, PortalEnd, Spray, Thunder, Wind, Ring, Appear, Flash,
    Dust, Sphere, Pulse, Fire, Energy, Enchant, Shot, Wave, Eye, CutDust,
    Flare00a, Flare00b, Flare01a, Flare01b, Spark, Cocoon, Discharge, Rubble,
    Waterfall, WaterSpray, Attached, River, FallSpray, Fall, FallWater, Pillar, Gate
};

struct Request {
    Action action;
    Vec4 position;
    int value, mode;
    CutExplosion task;
};

static Request requests[64];
static int count;
static Portal portal;

static CutExplosion *record(Action action, const Vec4 *position = nullptr, int value = 0, int mode = 0)
{
    assert(count < 64);
    Request &request = requests[count++];
    request = {action, position ? *position : Vec4{}, value, mode, {}};
    return &request.task;
}

Task *spawnChangeEffect(const Vec4 *p, int frames) { record(Change, p, frames); return nullptr; }
Task *createDeathEffect(Vec4 *p) { return record(Death, p); }
CutExplosion *createCutExplosion(const Vec4 *p, short delay) { return record(Explosion, p, delay); }
Task *createShimmer(const Vec4 *p) { return record(Shimmer, p); }
Task *createLifeEffect(const Vec4 *p) { return record(Life, p); }
void setLifeMode(Task *task, short mode)
{
    for (int i = 0; i < count; ++i) {
        if (&requests[i].task == task) {
            assert(requests[i].action == Life && requests[i].mode + 1 == mode);
            requests[i].mode = mode;
            return;
        }
    }
    assert(false);
}
Task *createMysticEffect(const Vec4 *p, int mode) { return record(Mystic, p, mode); }
Task *createHyaBlood(const Vec4 *p) { return record(Blood, p); }
Task *createHyaDrops(const Vec4 *p) { return record(Drops, p); }
void addBloodMark(const Vec4 *point, const Vec4 *normal, float ground, short surface)
{
    assert(!ground && normal->y == -1 && surface == 3);
    record(Mark, point);
}
Task *createPortalTrail(const Vec4 *from, const Vec4 *to, short cut)
{
    assert(to->x == 11880 && to->w == 1);
    return record(Trail, from, cut);
}
Task *changePortalColor(int mode) { return record(PortalColor, nullptr, mode); }
Task *releasePortalEffect() { return record(PortalEnd); }
void createFineSpray(const Vec4 *p) { record(Spray, p); }
Task *createIzuThunder(const Vec4 *p) { return record(Thunder, p); }
Task *createCutWind(const Vec4 *p, short cut) { return record(Wind, p, cut); }
Task *createRingDust(const Vec4 *p, float radius, int mode) { return record(Ring, p, int(radius), mode); }
void createAppearGroup(short cut) { record(Appear, nullptr, cut); }
Task *createCutFlash(const Vec4 *p, int duration) { return record(Flash, p, duration); }
Task *createColoredDust(Vec4 *p, unsigned color) { return record(Dust, p, color); }
void startCutSphere() { record(Sphere); }
Task *createPulse() { return record(Pulse); }
void scatterFireBursts(const Vec4 *p) { record(Fire, p); }
Task *createCutEnergy(short cut) { return record(Energy, nullptr, cut); }
Task *endEnchant(Vec4 *p) { return record(Enchant, p); }
Task *createCutShot() { return record(Shot); }
Task *createCutWave(const Vec4 *p) { return record(Wave, p); }
Task *createEyeFlare(const Vec4 *p) { return record(Eye, p); }
Task *createCutDust() { return record(CutDust); }
Task *createEnding00aLensFlare() { return record(Flare00a); }
Task *createEnding00bLensFlare() { return record(Flare00b); }
Task *createEnding01aLensFlare() { return record(Flare01a); }
Task *createEnding01bLensFlare() { return record(Flare01b); }
Task *createCutSpark(const Vec4 *p) { return record(Spark, p); }
Task *createWindCocoon() { return record(Cocoon); }
Task *createDischarge() { return record(Discharge); }
void createRubbleGroup() { record(Rubble); }
Task *createStage26Waterfall() { return stage26Waterfall = record(Waterfall); }
Task *createWaterfallSpray() { return record(WaterSpray); }
Task *attachWaterfallSpray(ModelLighting *model)
{
    assert(model == &player.lighting);
    return record(Attached);
}
Task *createStage26RiverFlash() { return record(River); }
Task *startStage26Spray(ModelLighting *model, int cut)
{
    assert(model == &player.lighting);
    return record(FallSpray, nullptr, cut);
}
Task *startStage26Fall(ModelLighting *model, int cut)
{
    assert(model == &player.lighting);
    return record(Fall, nullptr, cut);
}
Task *createStage26FallWater() { return record(FallWater); }
Task *createWaterPillar(const Vec4 *p) { return record(Pillar, p); }
Portal *createPortal(const Vec4 *p, float heading)
{
    assert(!heading);
    record(Gate, p);
    return stagePortal = &portal;
}

static void start(void (*create)(), int layout)
{
    count = 0;
    stageEventIndex = -1;
    stageLayout = layout;
    eventCut = eventFrame = 0;
    lastLifeEffect = stage26Waterfall = nullptr;
    stagePortal = nullptr;
    create();
    assert(taskCount == 3);
    missionFlags = 1;
}

static void stop()
{
    stageSignals = EndStage;
    runTasks(0);
    runTasks(0);
    stageSignals = missionFlags = 0;
    assert(taskCount == 2);
}

static void fire(int event, int cut, int frame, std::initializer_list<Action> expected)
{
    stageEventIndex = event;
    eventCut = cut;
    eventFrame = frame;
    runTasks(0);
    auto *cue = static_cast<CutEffects *>(taskHead->next);
    assert(cue->event == event && cue->cut == cut && cue->frame == frame);
    stageEventIndex = -1;
    int first = count;
    runTasks(0);
    assert(cue->event == -1 && count - first == int(expected.size()));
    for (Action action : expected)
        assert(requests[first++].action == action);
}

static void opening()
{
    for (gameLanguage = Japanese; gameLanguage <= Italian; ++gameLanguage) {
        start(startStage0Cuts, 2);
        stageEventIndex = 0;
        eventCut = 11;
        for (eventFrame = 1; eventFrame <= 532; ++eventFrame) {
            runTasks(0);
            int elapsed = eventFrame - (gameLanguage == Japanese ? 333 : 491);
            assert(count == (elapsed < 0 ? 0 : elapsed < 20 ? 1 : elapsed < 40 ? 3 : 5));
        }
        assert(requests[0].action == Death && requests[4].position.z == -6974);
        fire(3, 12, 95, {Explosion});
        assert(requests[5].task.extent.x == 60 && requests[5].value == 50);
        fire(3, 13, 2, {Shimmer});
        fire(3, 14, 100, {Explosion});
        assert(requests[7].task.extent.y == 2.5f && requests[7].value == 130);
        for (int frame : {210, 255, 320})
            fire(3, 15, frame, {Explosion});
        stop();
    }
    start(startStage0Cuts, 1);
    missionFlags = 0;
    fire(3, 0, 175, {});
    missionFlags = 1;
    fire(3, 0, 175, {Change});
    assert(count == 1 && requests[0].value == 120);
    stop();
}

static void lifeGroups()
{
    start(startStage1Cuts, 0);
    for (int frame : {15, 55, 95})
        fire(2, 0, frame, {Change});
    fire(2, 1, 2, {Change});
    fire(2, 1, 25, {Change});
    fire(2, 2, 320, {Blood});
    fire(2, 3, 2, {Drops, Drops});
    fire(2, 4, 2, {Life, Life});
    fire(2, 4, 2, {});
    assert(lastLifeEffect == &requests[9].task);
    fire(2, 4, 300, {});
    assert(!lastLifeEffect && requests[8].mode == 1 && requests[9].mode == 2);
    stop();

    start(startStage3Cuts, 1);
    for (int frame : {150, 155, 160})
        fire(2, 1, frame, {Mark});
    fire(2, 5, 55, {Life});
    assert(!requests[3].position.w);
    for (int frame = 70; frame <= 445; frame += 75)
        fire(2, 6, frame, {Life});
    assert(requests[4].position.z == -115 && requests[9].position.z == 115);
    stageLayout = 0;
    fire(1, 1, 2, {});
    stageLayout = 2;
    fire(1, 1, 2, {Mark, Mark});
    stop();

    start(startStage6Cuts, 0);
    static Actor first, second;
    stageActors.count = 4;
    stageActors.actors[0] = nullptr;
    stageActors.actors[1] = &player;
    stageActors.actors[2] = &first;
    stageActors.actors[3] = &second;
    first.lighting.modelId = second.lighting.modelId = 18;
    fire(0, 2, 68, {Dust});
    fire(2, 0, 2, {});
    assert(first.lighting.renderFlags == 0x400 && !second.lighting.renderFlags);
    fire(2, 4, 2, {Life});
    fire(2, 11, 650, {});
    assert(requests[1].mode == 2 && !lastLifeEffect);
    fire(2, 14, 2, {Sphere});
    fire(2, 14, 3, {Pulse});
    stop();

    start(startStage7Cuts, 0);
    fire(1, 2, 2, {});
    for (int frame : {280, 300, 320})
        fire(1, 2, frame, {Explosion});
    assert(requests[0].value == 240 && requests[2].value == 160);
    assert(requests[1].task.extent.z == 40);
    fire(1, 9, 2, {Life, Life, Life, Life, Life, Life});
    fire(1, 9, 100, {});
    assert(!lastLifeEffect && requests[8].mode == 2 && requests[7].mode == 1);
    fire(1, 9, 2, {Life, Life, Life, Life, Life, Life});
    stop();
    assert(!lastLifeEffect);

    start(startStage30Cuts, 1);
    fire(1, 10, 2, {Life, Life, Life, Life, Life});
    fire(1, 10, 2, {});
    for (int i = 1; i < 5; ++i)
        assert(requests[i].position.z < requests[i - 1].position.z && requests[i].mode == 1);
    stop();
    assert(lastLifeEffect == &requests[4].task);
}

static void portalScenes()
{
    start(startStage4Cuts, 0);
    stagePortal = &portal;
    portal.visible = 1;
    fire(0, 0, 2, {});
    assert(!portal.visible);
    fire(0, 1, 280, {Trail});
    assert(portal.visible && requests[0].value == 1);
    fire(1, 10, 420, {PortalColor});
    fire(1, 12, 260, {PortalColor});
    fire(1, 13, 31, {Spray});
    fire(1, 13, 97, {Spray});
    fire(1, 15, 119, {});
    assert(!portal.visible);
    fire(1, 17, 2, {});
    assert(portal.visible);
    fire(1, 23, 2, {PortalColor});
    assert(!requests[1].value && requests[2].value == 1 && requests[5].value == 2);
    fire(1, 27, 2, {PortalEnd});
    fire(1, 38, 160, {Thunder});
    fire(1, 39, 2, {Thunder});
    fire(1, 41, 70, {Wind});
    fire(1, 42, 2, {Ring, Ring, Ring, Ring, Ring, Ring});
    assert(requests[10].value == 350 && requests[15].value == 50);
    for (int i = 10; i < 16; ++i)
        assert(requests[i].mode == (i >= 14));
    missionFlags = 0;
    fire(0, 1, 280, {});
    assert(!portal.visible);
    fire(1, 10, 420, {});
    assert(portal.visible);
    stop();

    start(startStage26Cuts, 0);
    fire(0, 0, 2, {Gate});
    assert(count == 4 && requests[0].action == Waterfall && requests[1].action == WaterSpray);
    assert(requests[2].action == Attached && stagePortal == &portal);
    fire(1, 0, 2, {River});
    fire(1, 2, 2, {FallSpray});
    fire(1, 4, 2, {Fall});
    fire(1, 9, 2, {FallWater});
    fire(1, 9, 25, {Pillar});
    assert(count == 9 && requests[5].value == 2 && requests[6].value == 4);
    stop();
    start(startStage26Cuts, 1);
    fire(0, 0, 2, {});
    assert(count == 2 && requests[0].action == Waterfall && requests[1].action == Attached);
    stop();
}

static void endings()
{
    for (int variant = 0; variant < 2; ++variant) {
        start(startStage9Cuts, 0);
        progress.flags[0] = variant;
        fire(1, 3, 202, {Energy, Wind});
        for (int cut : {4, 6, 7})
            fire(1, cut, 2, {Energy, Wind});
        for (int cut : {5, 8})
            fire(1, cut, 2, {Wind});
        fire(2, 2, 15, {Enchant});
        fire(2, 9, 5, {Shot});
        for (int frame : {46, 75, 105, 135})
            fire(2, 10, frame, {Wave});
        fire(2, 13, 20, {Eye});
        if (!variant)
            fire(3, 6, 10, {Spark});
        fire(4, 0, 2, {CutDust});
        fire(4, 11 + variant, 2, {variant ? Flare00a : Flare00b});
        fire(4, 13 + variant, 400, {Life});
        for (int frame = 20; frame <= 95; frame += 15) {
            fire(4, 14 + variant, frame, {Life});
            assert(requests[count - 1].position.x < requests[count - 2].position.x);
        }
        fire(4, 17 + variant, 30, {Mystic});
        assert(lastLifeEffect == &requests[count - 1].task);
        assert(requests[count - 1].position.y == (variant ? -3128 : -3139));
        stop();
        start(startStage9Cuts, 1);
        progress.flags[2] = variant;
        fire(1, 5, 330, {Cocoon});
        for (int cut = 6; cut <= 8; ++cut)
            fire(1, cut, 2, {Wind});
        if (variant) {
            fire(2, 1, 600, {Discharge});
            fire(3, 0, 2, {Flare01a});
        } else {
            fire(1, 2, 110, {Flash});
            fire(2, 0, 2, {Flare01b});
            fire(2, 3, 2, {Rubble});
        }
        stop();
    }
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    opening();
    lifeGroups();
    portalScenes();
    endings();

    start(startStage5Cuts, 0);
    fire(0, 4, 2, {Appear});
    fire(1, 1, 2, {Appear});
    fire(2, 7, 67, {Flash});
    assert(requests[0].value == 4 && requests[1].value == 1 && requests[2].value == 220);
    stop();
    start(startStage8Cuts, 0);
    fire(1, 4, 100, {Fire});
    stageLayout = 1;
    fire(1, 15, 10, {Flash});
    fire(1, 15, 100, {Explosion});
    fire(1, 15, 110, {Explosion});
    fire(1, 16, 2, {Explosion});
    stop();
    start(startStage16Cuts, 0);
    fire(0, 0, 10, {});
    fire(0, 0, 30, {});
    stop();
}
