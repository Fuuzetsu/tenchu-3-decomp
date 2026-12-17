#include "attack_body.h"
#include "body_list.h"
#include "effect_render.h"
#include "screen.h"
#include "screen_capture.h"
#include "spout.h"
#include "weapon_wave.h"
#include <cassert>
#include <cmath>

extern int online;
void setTestWall(bool enabled);
static int showWeapon, alternateWeapon;

void setAttachmentVisibility(ModelLighting *, int visible, int alternate)
{
    showWeapon = visible;
    alternateWeapon = alternate;
}

static void tick(int mode = 0)
{
    resetEffectQueue();
    runTasks(mode);
}

static void finish()
{
    stageSignals = EndStage;
    tick();
    tick();
    assert(!actorBodyCount && taskCount == 2);
    gameFlags = stageSignals = 0;
}

static void checkLaunch(Actor *actor, bool pal)
{
    actor->playerIndex = pal ? 2 : 0;
    actor->phase = 0;
    gameFlags = pal ? Timing50Hz : 0;
    weaponWaveAction(actor);
    assert(actor->phase == 1 && actor->animation == 121 && (actor->stateFlags & 0x100));
    actor->lighting.frame = 37;
    actor->flags |= AnimationEnded;
    weaponWaveAction(actor);
    assert(actor->phase == 2 && actor->animation == 122 && showWeapon && alternateWeapon);
    actor->lighting.frame = 7;
    weaponWaveAction(actor);
    assert(actorBodyCount == 1 && taskCount == 4);
    auto *wave = static_cast<AttackPulse *>(actorBodies[0]);
    auto *ribbon = wave->ribbon;
    float speed = pal ? 36 : 30;
    assert(wave->direction.z == -1 && wave->speed == speed && wave->flags9a == pal);
    assert(wave->owner == actor && wave->shape == 2 && wave->height == -200);
    assert(wave->damage == 10 && wave->radius == 30 && wave->damageFlags == 0x800000);
    assert(ribbon->tip[0].x == 12 && ribbon->inner[0].x == 4 && ribbon->tip[7].x == 13);
    tick();
    assert(wave->distance == speed && wave->position.z == 500 - speed);
    assert(ribbon->timer == 59 && ribbon->inner[0].z == 500 - speed);
    auto *packet = EFFECT_WORDS(0);
    assert(packet[1].bits == EFFECT_ADDRESS((drawCaptureMesh<TriangleStrip, BlendOne>)));
    // At t = 0 the clamped B-spline still includes one sixth of the next sample.
    assert(std::fabs(packet[21].scalar - 71.0f / 6) < 0.00001f && packet[24].bits == 0x40c0c0ff);
    assert(std::fabs(packet[27].scalar - 23.0f / 6) < 0.00001f && packet[30].bits == 0xc0c0ff && packet[189].bits == 28);
    gameFlags |= SplitScreen;
    tick(1);
    assert(effectCount[0] == 1 && effectCount[1] == 1 && ribbon->timer == 59);
    assert(std::fabs(EFFECT_WORDS(1)[25].scalar - packet[25].scalar - captureWidth / 2) < 0.001f);
    online = 1;
    tick(1);
    assert(EFFECT_WORDS(1)[25].scalar == packet[25].scalar);
    online = 0;
    gameFlags &= ~SplitScreen;
    tick();
    auto *cloud = static_cast<Spout *>(wave->next);
    assert(cloud->update == updateSpout && cloud->dim && cloud->radius == 30);
    assert(cloud->center.x == 5 && cloud->center.z == 500 - 2 * speed);
    if (pal)
        wave->hit = 1;
    else
        setTestWall(true);
    tick();
    setTestWall(false);
    assert(!actorBodyCount && wave->phase == 3 && wave->distance == 2 * speed);
    assert(ribbon->timer == 57);
    tick();
    assert(wave->phase == 4 && !ribbon->timer);
    actor->lighting.frame = 39;
    actor->flags |= AnimationEnded;
    weaponWaveAction(actor);
    assert(actor->action == 3 && actor->animation == 12 && !(actor->combatFlags & 0x10000));
    assert(!showWeapon && !alternateWeapon);
    finish();
}

void checkWeaponWave()
{
    auto view = secondViewMatrix, projection = secondProjection;
    secondViewMatrix = firstViewMatrix;
    secondProjection = firstProjection;
    Actor actor = {};
    ActorType type = {};
    ActorAnimation motions[123] = {};
    ActorAction actions[4] = {};
    ActionBlend blends[53] = {};
    EquipmentAttachment item = {};
    actor.type = &type;
    type.actions = actions;
    actor.animations = motions;
    actor.actionBlends = blends;
    actor.position = {0, 0, 500, 1};
    actor.attachment = &item;
    item.trailIndex = 3;
    for (int i = 0; i < 8; ++i) {
        item.trail[i][0] = {float(i), -20, 500, 1};
        item.trail[i][1] = {float(i + 10), -20, 500, 1};
    }
    initBodyLists();
    checkLaunch(&actor, false);
    checkLaunch(&actor, true);
    launchWeaponWave(&actor, 4);
    auto *wave = static_cast<AttackPulse *>(actorBodies[0]);
    for (int i = 0; i < 27; ++i)
        updateWeaponWave(wave);
    assert(wave->distance == 810 && actorBodyCount == 1);
    updateWeaponWave(wave);
    assert(!actorBodyCount && wave->phase == 3 && !wave->ribbon->timer);
    finish();
    releaseBodyLists();
    secondViewMatrix = view;
    secondProjection = projection;
}
