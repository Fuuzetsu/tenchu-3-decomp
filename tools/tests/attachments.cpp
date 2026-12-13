#include <initializer_list>
#include "attachment.h"
#include "block_pool.h"
#include "blood_effects.h"
#include "controller.h"
#include "enemy.h"
#include "model.h"
#include "model_draw.h"
#include "model_motion.h"
#include "replay_effects.h"
#include "settings.h"
#include "skill_demo.h"
#include "weapon_effects.h"
#include "test_view.h"

WeaponPreset weaponPresets[36];
LegacyModel::LegacyModel() {}
LegacyModel::~LegacyModel() {}
LegacyModel legacyEquipment[36];
unsigned repeatButtons[2], demoFlags, renderFrame;
unsigned short regionalEffectMode;
int enemyShutdown;

static Actor actor;
static CollisionBody hit;
static bool online, host, inArea;
static int drawResult, blood;
static struct {
    int opened, bindings, advanced, draws, releases;
    int captureSteps, solidSteps, captureDraws, solidDraws;
    int bloodSteps, bloodDraws, normal, twin, tuba, effects;
    Vec4 point;
    Vec4 *color;
} calls;

int onlineSessionActive() { return online; }
int isSessionHost() { return host; }
int bloodEffectMode() { return blood; }
signed char areaIsActive(const Vec4 *point, int *area)
{
    assert(point == &actor.position);
    *area = 7;
    return inArea;
}

void initSharedModel(ModelLighting *model, const int *offset, unsigned variant, LegacyModel *mesh, int mode)
{
    assert(offset == &weaponPresets[mesh - legacyEquipment].offset && !variant && !mode);
    ++calls.opened;
    model->rotation = {};
    model->transform = identity;
    model->transform.rows[3].y = 20;
}

void releaseLegacyModel(ModelLighting *) { ++calls.releases; }
void initBaseMotion(ModelLighting *, unsigned offset) { assert(!offset); }
int advanceModelAnimation(ModelLighting *) { return ++calls.advanced; }

void attachModel(ModelLighting *, ModelLighting *parent, int joint, int mode)
{
    assert(parent == &actor.lighting);
    assert(joint == 4 || joint == 5 || joint == 7 || joint == 9);
    assert(mode == 0 || mode == 1);
    ++calls.bindings;
}

int drawModel(ModelLighting *, int mode)
{
    assert(mode == 0x1002);
    ++calls.draws;
    return drawResult;
}

void updateAttackSegment(ActorAttachment *) { ++calls.normal; }
void updateTwinSegment(EquipmentAttachment *) { ++calls.twin; }
void createTuba(EquipmentAttachment *) { ++calls.tuba; }
void updateAttachmentBlood(EquipmentAttachment *) { ++calls.bloodSteps; }
void drawAttachmentBlood(EquipmentAttachment *) { ++calls.bloodDraws; }
void updateCaptureTrail(EquipmentAttachment *) { ++calls.captureSteps; }
void drawCaptureTrail(EquipmentAttachment *) { ++calls.captureDraws; }
void updateSolidTrail(EquipmentAttachment *) { ++calls.solidSteps; }
void drawSolidTrail(EquipmentAttachment *) { ++calls.solidDraws; }

Task *createGEffect(int count, Vec4 *point, Vec4 *light, Vec4 *color)
{
    assert(count == 12 && light == &contactLight);
    ++calls.effects;
    calls.point = *point;
    calls.color = color;
    return 0;
}

static ActorAttachment *start(int id, int mode = 5)
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    calls = {};
    actor = {};
    actor.source = &hit;
    hit.damage = 3.75f;
    hit.segmentStart = {12, 5, 9, 1};
    hit.segmentEnd = {4, 1, 3, 1};
    actor.shape = 9;
    renderFrame = 15;
    actor.lighting.requestedFrame = actor.lighting.submittedFrame = renderFrame;
    actor.lighting.flags = 0x300;
    actor.lighting.ambientIndex = 55;
    actor.lighting.nearest[0] = 12;
    actor.lighting.nearest[1] = 4;
    weaponPresets[id].start = {6, 10, 4, 1};
    weaponPresets[id].end = {0, 4, 0, 1};
    inArea = true;
    drawResult = 0;
    demoFlags = regionalEffectMode = 0;
    enemyShutdown = 1;
    ActorAttachment *item = createAttachment(id, mode, &actor.lighting, &actor);
    assert(!enemyShutdown && item->owner == &actor && item->id == id);
    assert(!item->phase && item->priority == 0x2454 && item->parentModel == &actor.lighting);
    return item;
}

static void pairs()
{
    const int flipped[] = {6, 7, 19, 20, 28};
    for (int id : flipped) {
        ActorAttachment *item = start(id);
        ActorAttachment *child = item->children[1];
        assert(taskCount == 4 && child->id == id && child->mode == 7);
        assert(child->lighting.rotation.y == 3.1415927f);
        assert(child->lighting.rotation.x == (id == 19 ? 0 : 3.1415927f));
        runTasks(0);
        assert(child->lighting.rotation.y == 3.1415927f);
        assert(item->phase == 1 && child->phase == 1 && calls.opened == 2);
        freeAttachment(item);
        runTasks(0);
        assert(!calls.releases && !child->alternate && item->phase == 1);
        runTasks(0);
        runTasks(0);
        assert(calls.releases == 2 && taskCount == 2);
    }
    for (int id : {14, 24}) {
        ActorAttachment *item = start(id);
        assert(item->size == sizeof(ActorAttachment) && item->update == updatePairedAttachment);
        assert(item->mode == (id == 24 ? 9 : 5));
        ActorAttachment *child = item->children[1];
        assert(child->mode == (id == 24 ? 4 : 7) && child->id == (id == 24 ? 18 : 15));
        runTasks(0);
        assert(item->phase == 1 && item->alternate == redrawPairedAttachment);
        assert(calls.draws == 2 && item->lighting.nearest[1] == 4);
        ++actor.lighting.submittedFrame;
        runTasks(0);
        assert(item->phase == 2 && calls.draws == 3 && calls.bindings == 4);
        runTasks(1);
        assert(calls.draws == 3);
        ActorAttachment *other = replaceAttachment(8, 5, item);
        assert(item != other && child->update == retireAttachment && item->update == retireAttachment);
        runTasks(0);
        runTasks(0);
        runTasks(0);
        assert(taskCount == 3 && calls.releases == 2 && other->phase == 2);
    }
}

static void reuse()
{
    ActorAttachment *item = start(7);
    ActorAttachment *child = item->children[1];
    runTasks(0);
    assert(replaceAttachment(6, 7, item) == item);
    assert(!item->children[1] && child->update == retireAttachment);
    assert(item->phase == 100 && !item->alternate && !item->trailIndex);
    assert(item->lighting.rotation.z == 3.1415927f && !item->lighting.rotation.y);
    runTasks(0);
    assert(item->phase == 101 && !calls.releases);
    runTasks(0);
    assert(!item->phase && calls.releases == 2);
    runTasks(0);
    assert(item->phase == 1 && calls.opened == 3 && taskCount == 3);
    assert(replaceAttachment(18, 5, item) == item && item->mode == 4);
    ActorAttachment *other = replaceAttachment(34, 5, item);
    assert(other != item && other->children[1]->id == 35);
    actor.lighting.renderFlags = 0x600000;
    runTasks(0);
    assert(calls.twin == 2 && !calls.normal && calls.solidSteps == 2);
    other->children[0] = item;
    runTasks(1);
    assert(calls.captureSteps == 1 && calls.solidSteps == 3);
    assert(replaceAttachment(0, 5, other) != other);
    assert(other->children[1]->update == retireAttachment);
}

static void emptyHands()
{
    for (int id : {0, 3}) {
        ActorAttachment *item = start(id);
        assert(item->size == sizeof(ActorAttachment));
        assert(item->update == (online && !host ? updateRemoteEmpty : updateEmptyAttachment));
        actor.lighting.renderFlags = 0xc00000;
        item->lighting.submittedFrame = 7;
        item->lighting.channelParts[2] = 6;
        item->endpoints[1].y = 12;
        runTasks(0);
        assert(!item->lighting.submittedFrame && !item->lighting.channelParts[2]);
        assert(!actor.shape && item->previousEndpoints[1].y == 12);
        assert(!calls.draws && !calls.opened && calls.effects == 1);
        assert(calls.normal == !(online && !host));
        assert(calls.point.x == 8 && calls.point.y == 3 && calls.color == &bodyContactColor);
        assert(actor.lighting.renderFlags == 0x400000 && item->phase == 1);
        runTasks(0);
        assert(item->phase == 2);
        enemyShutdown = 1;
        runTasks(0);
        runTasks(0);
        runTasks(0);
        assert(taskCount == 2 && !calls.releases);
    }
    ActorAttachment *item = start(3);
    assert(replaceAttachment(18, 5, item) != item && item->update == retireAttachment);
}

static void trails()
{
    EquipmentAttachment *item = (EquipmentAttachment *)start(8);
    assert(item->size == sizeof(EquipmentAttachment) && !item->area);
    actor.lighting.renderFlags = 0x8e00000;
    demoFlags = 1;
    runTasks(0);
    assert(!item->phase && !calls.opened);
    demoFlags = 0;
    runTasks(0);
    assert(item->phase == 1 && calls.opened == 1 && calls.bindings == 1);
    assert(calls.tuba == 1 && calls.normal == 1 && actor.lighting.renderFlags == 0x600000);
    assert(calls.solidSteps == 1 && calls.bloodSteps == 1 && calls.draws == 1);
    assert(item->intensity == 220 && item->trailFrame == 1 && item->trailIndex == 1);
    assert(item->trail[0][0].y == 30 && item->trail[1][0].y == 10);
    assert(calls.point.y == 7 && calls.point.x == 3 && calls.color == &trailContactColor);
    assert(item->lighting.ambientIndex == 55 && item->lighting.nearest[1] == 4);
    inArea = false;
    runTasks(1);
    assert(item->area == 7 && calls.draws == 1 && !calls.solidDraws);
    inArea = true;
    blood = 1;
    runTasks(1);
    assert(calls.draws == 2 && calls.solidDraws == 1 && calls.bloodDraws == 1);
    assert(item->trailIndex == 1 && item->trail[1][0].y == 30);
    drawResult = -1;
    runTasks(1);
    assert(calls.solidDraws == 1 && calls.bloodDraws == 2);
    actor.lighting.renderFlags = 0;
    regionalEffectMode = 3;
    runTasks(0);
    assert(item->phase == 2 && item->intensity == 187 && calls.bloodSteps == 1);
    for (int i = 0; i < 6; ++i)
        runTasks(0);
    assert(!item->trailIndex && calls.bindings == 2);
    actor.lighting.renderFlags = 0x960000;
    actor.shape = 3;
    runTasks(0);
    assert(calls.point.y == 3 && calls.color == &bodyContactColor && actor.shape == 3);
    assert(calls.draws == 10);
    weaponPresets[8].flags = 0x80000000;
    runTasks(0);
    assert(calls.draws == 11);
    enemyShutdown = 1;
    runTasks(0);
    assert(item->phase == 3 && !item->alternate);
    runTasks(0);
    runTasks(0);
    assert(calls.releases == 1 && taskCount == 2);
    item = (EquipmentAttachment *)start(4);
    actor.lighting.renderFlags = 0x200000;
    runTasks(0);
    runTasks(1);
    assert(calls.captureSteps == 1 && calls.captureDraws == 1 && !calls.solidSteps);
}

static void network()
{
    online = true;
    host = true;
    emptyHands();
    assert(start(14)->update == updatePairedAttachment);
    host = false;
    emptyHands();
    ActorAttachment *item = start(24);
    ActorAttachment *child = item->children[1];
    assert(item->update == updateRemotePair && child->update == updateRemoteAttachment);
    actor.lighting.renderFlags = 0x600000;
    runTasks(0);
    runTasks(0);
    runTasks(1);
    assert(item->alternate == emptyTask && child->alternate == emptyTask);
    assert(!calls.draws && !calls.opened && !calls.normal && !calls.advanced);
    assert(calls.bindings == 4 && calls.solidSteps == 2 && calls.bloodSteps == 2);
    enemyShutdown = 1;
    runTasks(0);
    runTasks(0);
    runTasks(0);
    assert(!calls.releases && taskCount == 2);
}

int main()
{
    initView();
    pairs();
    reuse();
    emptyHands();
    trails();
    network();
}
