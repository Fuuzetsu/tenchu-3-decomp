#include "attachment_dust.h"
#include "effect_render.h"
#include "model_motion.h"
#include "screen.h"
#include "stage.h"
#include "stage_ripple.h"
#include "view.h"
#include <cassert>
#include <initializer_list>

void subtractTextureQuad(int, unsigned) { assert(false); }

static void tick(unsigned count, int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(effectCount[0] == count && effectCount[1] == count);
}

static void clear()
{
    stageSignals = EndStage;
    tick(0);
    tick(0);
    assert(taskCount == 2);
    stageSignals = 0;
}

static EffectWord *quad(int index, int view = 0)
{
    auto p = EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[index];
    assert(p[0].bits == 46 && p[3].bits == 4);
    return p;
}

static void shortRing()
{
    currentStage = 0;
    Vec4 site = {9000, 0, -7500, 0};
    auto ring = createStageRipple(&site);
    assert(ring->life == 40 && ring->center.y == -20);
    tick(0);
    // Exactly one of the four points is inside the X clip bounds.
    firstViewMatrix.rows[3].x = -7890;
    firstProjection.rows[0].x = 0.001f;
    tick(3, 1);
    assert(ring->life == 40 && quad(0)[22].scalar == 16);
    firstViewMatrix.rows[3].x = -7800;
    resetEffectQueue();
    runTasks(1);
    assert(!effectCount[0] && effectCount[1] == 3);
    firstViewMatrix = secondViewMatrix;
    firstProjection = secondProjection;
    for (int life = 40; life; --life) {
        tick(life > 10 ? 3 : 2);
        assert(ring->life == life - 1);
        for (int view = 0; view < 2; ++view) {
            auto light = quad(0, view);
            auto last = quad(life > 10 ? 2 : 1, view);
            assert(light[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
            assert(light[19].scalar == 23.5f && light[22].scalar == 16 + 4 * (41 - life));
            if (life > 10) {
                assert(last[1].bits == EFFECT_ADDRESS(subtractTextureQuad));
                assert(last[19].scalar == 20.5f && last[25].bits == 0x20808080);
                assert(last[26].scalar == (64 + 48 * ((40 - life) / 10)) / 256.0f);
            } else {
                // During the last ten ticks the additive layer is issued twice.
                assert(last[1].bits == light[1].bits && last[25].bits == light[25].bits);
                assert(last[26].scalar == 208.0f / 256);
            }
        }
    }
    tick(0);
    tick(0);
    assert(taskCount == 2);

    currentStage = 1;
    site = {6600, 0, -15000, 1};
    ring = createStageRipple(&site);
    tick(0);
    tick(3);
    assert(quad(1)[26].scalar == 0.25f && quad(0)[25].bits == 0x90202020);
    clear();
}

static void wideRing()
{
    currentStage = 29;
    Vec4 site = {11800, 0, -3350, 1};
    auto ring = createStageRipple(&site);
    assert(ring->life == 80 && ring->center.y == -1230);
    for (int i = 0; i < 80; ++i) {
        tick(2);
        assert(ring->life == 79 - i && quad(0)[22].scalar == 60 + 5 * i);
        assert(quad(0)[26].scalar == 0.5f && quad(0)[27].scalar == 0);
        assert(quad(1)[1].bits == EFFECT_ADDRESS(subtractTextureQuad));
        int alpha = i < 21 ? 80 - 2 * i : i < 59 ? 59 - i : 0;
        assert(ring->alpha == alpha && quad(1)[25].bits >> 24 == unsigned(2 * alpha));
    }
    clear();

    currentStage = 7;
    ModelLighting model = {};
    JointPose joints[34] = {};
    model.joints = joints;
    joints[10].world.rows[3] = {2165, 0, -6750, 1};
    auto source = createRippleSource(&model);
    for (int i = 0; i < 50; ++i)
        tick(0);
    assert(taskCount == 4 && !source->timer);
    tick(2);
    assert(quad(0)[18].scalar == 2165 && quad(0)[19].scalar == 328.5f);
    assert(quad(0)[26].scalar == 0.25f);
    clear();
}

static void spray()
{
    currentStage = 28;
    Vec4 site = {9000, 0, -7500, 0};
    assert(!createStageRipple(&site));
    auto ring = createWideRipple(&site);
    assert(ring->region == -1 && !ring->life);
    createStandingSpray(&site);
    auto spray = static_cast<WaterSpray *>(taskHead->next);
    assert(spray->region == -1 && spray->life[0] == 25 && spray->life[1] == 30);
    tick(0);
    for (int i = 1; i <= 25; ++i) {
        tick(i < 5 ? 1 : i == 25 ? 3 : 4);
        if (i == 1) {
            assert(quad(0)[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
            assert(quad(0)[22].scalar == 0 && quad(0)[24].scalar == -40);
            assert(quad(0)[25].bits == 0x17505050);
        }
        if (i == 5) {
            assert(quad(1)[22].scalar == -40 && quad(1)[24].scalar == 0);
            assert(spray->tile[1] == 1 && !spray->tile[0]);
        }
    }
    assert(!spray->life[0] && spray->life[1] == 5);
    clear();

    for (int spread = 0; spread < 2; ++spread) {
        site.w = 0;
        createWaterSpray(&site, spread);
        assert(site.w == 1);
        spray = static_cast<WaterSpray *>(taskHead->next);
        tick(0);
        assert(spray->velocity[0].y == (spread ? -4.5f : -5));
        tick(1);
        assert(spray->size[0] == 42 && quad(0)[25].bits == 0x563c3c3c);
        for (int i = 2; i <= 25; ++i)
            tick(i < 5 ? 1 : 4);
        assert(!spray->life[0] && spray->alpha[0] == 1 && quad(0)[25].bits == 0x023c3c3c);
        clear();
    }
    currentStage = 7;
    createFineSpray(&site);
    assert(taskCount == 2);
    currentStage = 5;
    site = {0, -640, -14699, 1};
    createFineSpray(&site);
    spray = static_cast<WaterSpray *>(taskHead->next);
    assert(spray->center.y == -633);
    tick(0);
    tick(1);
    assert(quad(0)[25].bits == 0x56400000 && spray->size[0] == 36.1f);
    clear();
}

static void weaponSpray()
{
    unsigned flags = AttackActive;
    for (int stage : {0, 16}) {
        currentStage = stage;
        EquipmentAttachment weapon = {};
        weapon.trail[0][0] = {9020, 0, -7000, 1};
        weapon.trail[0][1] = {9100, 0, -7000, 1};
        weapon.trail[7][1] = {9120, 0, -7000, 1};
        auto *source = createAttachmentSpray(&weapon, &flags, 1);
        assert(source->tip.x == 9100 && source->reach == 1 && !source->slot);
        tick(0);
        assert(source->tip.x == 9120 && source->previous.x == 9120 && source->slot == 1);
        assert(taskCount == 6 && taskHead->next->update == updateStandingSpray);
        auto *fine = taskHead->next->next;
        assert(fine->update == updateFineSpray);
        auto *ring = static_cast<StageRipple *>(fine->next);
        assert(ring->update == (stage == 16 ? updateStageRipple : updateWideRipple));
        assert(ring->center.x == 9120 && ring->center.y == -20);
        assert(ring->life == (stage == 16 ? 40 : 80));
        clear();
    }
}

static void weaponDust()
{
    currentStage = 3;
    unsigned flags = 0;
    EquipmentAttachment weapon = {};
    weapon.trail[7][0] = {0, 0, 200, 1};
    weapon.trail[7][1] = {80, 0, 200, 1};
    auto *source = createAttachmentDust(&weapon, &flags, 1);
    assert(source->previous.x == 80 && source->reach == 1);
    auto *sample = weapon.trail[7];
    sample[1].x += 20;
    tick(0);
    assert(!source->slot && source->previous.x == 100);
    flags = AttackActive;
    sample[1].x += 10;
    tick(0);
    assert(!source->slot && source->previous.x == 110);
    sample[1].y = -87;
    tick(0);
    assert(!source->slot && source->previous.y == -87);
    weapon.trailIndex = 1;
    sample = weapon.trail[0];
    sample[0] = {0, 0, 200, 1};
    sample[1] = {160, 0, 200, 1};
    tick(0);
    assert(source->slot == 1 && source->active[0] && source->reach == 2);
    auto *cloud = static_cast<WeaponDustCloud *>(taskHead->next);
    assert(cloud->origin.x == 160 && cloud->origin.y == 13 && cloud->drift.x == 8);
    tick(0);
    assert(cloud->timer == 49 && cloud->radius[5] == 70 && cloud->alpha[5] == 40);
    resetEffectQueue();
    runTasks(1);
    assert(effectCount[0] == 6 && !effectCount[1] && cloud->timer == 49);
    auto *face = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[0];
    assert(face[3].bits == 6 && face[25].bits == 0x28101010);
    assert(face[22].scalar == -70 && face[27].scalar == 192.5f / 256);
    resetEffectQueue();
    runTasks(0);
    assert(cloud->position[0].x == 168 && cloud->radius[0] == 73 && cloud->alpha[0] == 39);
    for (int i = 0; i < 15; ++i) {
        sample[0].x += 20;
        sample[1].x += 20;
        resetEffectQueue();
        runTasks(0);
    }
    assert(!source->slot && !source->active[0] && (cloud->taskFlags & TaskActive));
    resetEffectQueue();
    runTasks(0);
    assert(!(cloud->taskFlags & TaskActive) && source->active[1]);
    for (int i = 0; i < 52; ++i) {
        resetEffectQueue();
        runTasks(0);
    }
    assert(taskCount == 3);
    for (auto live : source->active)
        assert(!live);
    clear();
}

void checkStageRipples()
{
    initTasks();
    stageSignals = 0;
    gameFlags = SplitScreen;
    firstViewMatrix = firstProjection = identity;
    firstViewMatrix.rows[3].z = 20000;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 1.0f / 32768;
    secondViewMatrix = firstViewMatrix;
    secondProjection = firstProjection;
    shortRing();
    wideRing();
    spray();
    extern float roll;
    extern int effectRoll;
    float savedRoll = roll;
    int savedEffectRoll = effectRoll;
    roll = 0.5f;
    effectRoll = -1;
    weaponSpray();
    weaponDust();
    roll = savedRoll;
    effectRoll = savedEffectRoll;
}
