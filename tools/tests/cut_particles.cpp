#include "cut_circle.h"
#include "cut_commands.h"
#include "explosion.h"
#include "enemy_aura.h"
#include "model_draw.h"
#include "model_motion.h"
#include "replay_effects.h"
#include "stage_props.h"
#include "appear.h"
#include "effect_render.h"
#include "life_effects.h"
#include "hya_effects.h"
#include "mission_event.h"
#include "settings.h"
#include "screen.h"
#include "wind.h"
#include <cassert>

// LifeC reads three components through the vector conversion.
ApiVector4::operator float *()
{
    static float values[4];
    values[0] = x;
    values[1] = y;
    values[2] = z;
    return values;
}

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(!effectCount[1]);
}

static EffectWord *packet(int i, EffectCallback draw)
{
    assert(unsigned(i) < effectCount[0]);
    auto *p = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[i];
    assert(p[0].bits == 46 && p[1].bits == EFFECT_ADDRESS(draw));
    assert(p[5].bits == 24);
    return p;
}

extern int effectRoll;

static void checkLifeEffects()
{
    assert(taskCount == 2);
    effectRoll = -1;
    stageSignals = 0;
    missionFlags = 1;
    stageWind = nullptr;
    firstViewMatrix = firstProjection = ApiMatrix{};
    firstViewMatrix.rows[3].w = firstProjection.rows[3].w = 1;
    firstViewMatrix.rows[0].x = firstViewMatrix.rows[1].y = firstViewMatrix.rows[2].z = 1;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    Vec4 origin = {0, 0, 200, 1};
    for (int variant = 0; variant < 3; ++variant) {
        bool mystic = variant == 2;
        currentStage = variant == 1 ? 6 : 9;
        auto *effect = static_cast<LifeEffect *>(mystic ? createMysticEffect(&origin, 3) : createLifeEffect(&origin));
        assert(effect && effect->life == 60 && effect->group == 17);
        assert(!mystic || effect->variant == 3);
        for (int frame = 1; frame < 30; ++frame) {
            tick();
            assert(!effect->sparks.phase[0] && effect->life == 60 - frame);
            if (mystic || frame == 1)
                assert(!effectCount[0]);
            else if (frame == 2) {
                assert(effectCount[0] == 20);
                auto *smoke = packet(0, drawTextureQuad<InverseSourceAlpha>);
                assert(smoke[25].bits == 0x1e606060 && smoke[27].scalar == 32.5f / 256);
            }
        }
        tick();
        assert(effectCount[0] == (mystic ? 40u : 60u));
        assert(effect->sparks.timer[0] == 10 && !effect->sparks.alpha[0]);
        assert(effect->sparks.size[0] == (mystic ? 30 : currentStage == 6 ? 3 : 6));
        float speed = mystic ? -3.6f : currentStage == 6 ? -0.8f : -1.6f;
        assert(absoluteValue(effect->sparks.velocity[0].y - speed) < 0.0001f);
        Wind wind = {};
        wind.velocity.x = 10;
        stageWind = &wind;
        tick();
        assert(effect->sparks.position[0].x == (mystic ? 5 : 1));
        auto *a = packet(0, drawTextureQuad<BlendOne>);
        auto *b = packet(1, drawTextureQuad<BlendOne>);
        assert(a[3].bits == 6 && a[25].bits == (mystic ? 0x50305030u : 0x503040b0u));
        assert(b[25].bits == (mystic ? 0x50306040u : 0x502020a0u));
        assert(a[26].scalar == 64.5f / 256 && a[27].scalar == 160.5f / 256);
        tick(1);
        assert(effect->life == 29 && effect->sparks.timer[0] == 9);
        stageWind = nullptr;
        for (int frame = 32; frame <= 60; ++frame)
            tick();
        assert(effect->mode == LifeStarting && !effect->life);
        tick();
        assert(effect->mode == LifeSteady && effect->life == 20);
        for (int frame = 0; frame < 50; ++frame) {
            tick();
            assert(effectCount[0] <= 40 && !effect->smoke.alpha[0] && effect->life == 20);
        }
        setLifeMode(effect, LifeStopping);
        for (int life = 19; life >= 0; --life) {
            tick();
            assert(effect->life == life && effect->mode == LifeStopping);
        }
        tick();
        assert(!effectCount[0]);
        tick();
        assert(taskCount == 2);
    }
    createLifeEffect(&origin);
    createMysticEffect(&origin, 0);
    missionFlags = 0;
    tick();
    tick();
    assert(taskCount == 2);
}

static void checkHyaEffects()
{
    Vec4 position = {0, 0, 200, 1};
    regionalEffectMode = 4;
    assert(!createHyaBlood(&position) && !createHyaDrops(&position));
    regionalEffectMode = 3;
    missionFlags = 1;
    effectRoll = 1;
    auto *burst = static_cast<HyaBlood *>(createHyaBlood(&position));
    assert(burst && burst->life == 90);
    tick();
    assert(!effectCount[0] && burst->phase[0] == 1 && burst->size[0] == 3);
    tick();
    assert(!effectCount[0] && burst->phase[0] == 1);
    effectRoll = 0;
    tick();
    assert(effectCount[0] == 30 && burst->phase[0] == 2 && burst->tile[0] == 1);
    auto *p = packet(0, drawTextureQuad<InverseSourceAlpha>);
    assert(p[3].bits == 2 && p[25].bits == 0x80800000 && p[26].scalar == 32.5f / 256);
    float speed = burst->velocity[0].y;
    tick();
    assert(burst->velocity[0].y == speed + 0.1f && burst->tile[0] == 1);
    assert(burst->position[0].z < 200 && burst->size[0] == 4);
    tick();
    assert(burst->tile[0] == 2 && burst->life == 85);
    tick(1);
    assert(effectCount[0] == 30 && burst->life == 85);
    for (int i = 0; i < 85; ++i)
        tick();
    assert(!burst->life && burst->tile[0] == 3);
    tick();
    tick();
    assert(!effectCount[0] && taskCount == 2);

    missionFlags = 0;
    eventCut = 3;
    auto *drops = static_cast<HyaDrops *>(createHyaDrops(&position));
    tick();
    assert(effectCount[0] == 10 && drops->phase == 1 && drops->size[0] == 5);
    p = packet(0, drawTextureQuad<InverseSourceAlpha>);
    assert(p[22].scalar == -5 && !p[23].scalar && !p[24].scalar);
    assert(p[26].scalar == 128.5f / 256 && p[27].scalar == 48.5f / 256);
    assert(p[30].scalar == -5 && p[36].scalar == 5 && p[40].scalar == 5);
    effectRoll = 1;
    tick();
    assert(!drops->tile[0] && effectCount[0] == 10);
    ++eventCut;
    tick();
    tick();
    assert(!effectCount[0] && taskCount == 2);
    regionalEffectMode = eventCut = 0;
    effectRoll = -1;
}

template <> void drawTextureMesh<TriangleStrip, InverseSourceAlpha>(int, unsigned) { assert(false); }

static void checkAppearances()
{
    firstProjection.rows[0].x = firstProjection.rows[1].y = 0.0001f;
    firstProjection.rows[2].z = -0.0001f;
    eventCut = 4;
    createAppearGroup(eventCut);
    assert(taskCount == 8);
    auto *effect = static_cast<Appearance *>(taskHead->next);
    tick();
    assert(effectCount[0] == 12 && effect->life == 399);
    assert(effect->cloud.radius[0] == 170 && effect->cloud.speed[0] == -7.5f);
    unsigned mask = 0;
    for (int i = 0; i < 6; ++i) {
        auto *spot = packet(i * 2, drawTextureQuad<InverseSourceAlpha>);
        assert(spot[23].scalar == -1201 && !spot[25].bits && spot[26].scalar == 0.25f);
        int site = 0;
        while (site < 6 && appearPositions[site].x != spot[18].scalar)
            ++site;
        assert(site < 6 && appearPositions[site].z == spot[20].scalar);
        mask |= 1u << site;
        auto *mesh = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[i * 2 + 1];
        assert(mesh[0].bits == 419 && mesh[418].bits == 66);
        assert(mesh[1].bits == EFFECT_ADDRESS((drawTextureMesh<TriangleStrip, InverseSourceAlpha>)));
        for (int j = 0; j < 66; ++j) {
            auto *v = mesh + 22 + j * 6;
            assert(absoluteValue(v[0].scalar * v[0].scalar + v[2].scalar * v[2].scalar - 6400) < 0.01f);
            assert(v[3].bits == (j % 2 ? 0u : 0xa0000000u));
            if (j >= 32) {
                auto *first = mesh + 22 + (j % 32) * 6;
                for (int c = 0; c < 3; ++c)
                    assert(absoluteValue(v[c].scalar - first[c].scalar) < 0.001f);
            }
        }
    }
    assert(mask == 63);
    tick();
    assert(effectCount[0] == 132 && effect->spot.alpha == 120 && effect->cloud.alpha[0] == 4);
    assert(packet(2, drawTextureQuad<BlendOne>)[25].bits == 0x02000000);
    tick(1);
    assert(effect->life == 398 && effectCount[0] == 132);
    for (int i = 3; i <= 400; ++i) {
        tick();
        assert(effect->life == 400 - i);
        assert(effect->spot.alpha == 120 + 2 * ((i - 2) % 30));
        if (i == 23)
            assert(!effect->cloud.phase[0] && effectCount[0] == 12);
        if (i == 24)
            assert(effect->cloud.phase[0] == 1 && effect->cloud.radius[0] == 170);
    }
    tick();
    tick();
    assert(!effectCount[0] && taskCount == 2);
    createAppearGroup(eventCut);
    ++eventCut;
    tick();
    tick();
    assert(!effectCount[0] && taskCount == 2);
}

static int bursts;
static Vec4 *explosion;

void createFireBurst(Vec4 *p)
{
    assert(p->x == 5285 && p->y == -2900 && p->z == -13700);
    ++bursts;
}

void startExplosion(Vec4 *position) { explosion = position; }
static void checkCircle()
{
    stageLayout = 0;
    assert(!startGroundCircle() && taskCount == 2);
    stageLayout = 1;
    currentStage = 7;
    stageEventIndex = 2;
    auto *circle = static_cast<GroundCircle *>(startGroundCircle());
    assert(circle && circle->radius == 250 && circle->wallHeight == 100);
    tick();
    tick(1);
    assert(!effectCount[0] && !circle->rim.phase);
    stageEventIndex = 3;
    tick();
    assert(effectCount[0] == 16 && circle->rim.phase && !circle->rim.timer);
    for (int i = 0; i < 16; ++i) {
        auto *p = packet(i, drawTextureQuad<BlendOne>);
        auto *next = packet((i + 1) % 16, drawTextureQuad<BlendOne>);
        assert(p[3].bits == 2 && p[25].bits == 0x50404060 && p[37].bits == 0x404060);
        assert(p[28].scalar == next[22].scalar && p[30].scalar == next[24].scalar);
        assert(p[41].scalar == next[35].scalar && p[35].scalar == -circle->rim.height[i]);
    }
    tick();
    assert(circle->rim.timer == 120);
    tick(1);
    assert(circle->rim.timer == 120);
    for (int i = 0; i < 120; ++i)
        tick();
    assert(!circle->rim.timer);
    stageSignals = EndStage;
    tick();
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
    Vec4 center = {5285, -2900, -13700, 1};
    scatterFireBursts(&center);
    assert(bursts == 3);
}

static void checkMirror()
{
    static Actor actor;
    Vec4 center = {50, -40, 200, 1};
    stageCutCommands[5](&actor, &center, 0, 0);
    assert(explosion != &center && explosion == &cutExplosionPosition && explosion->x == 50);
    static JointPose poses[34];
    Actor *savedPlayer = playerActors[0];
    playerActors[0] = &actor;
    actor.lighting.joints = poses;
    actor.lighting.viewDetail[0] = 1;
    actor.lighting.position = center;
    actor.lighting.submittedFrame = renderFrame;
    missionFlags = 1;
    firstProjection.rows[2].z = 0.001f;
    stageCutCommands[5](&actor, &center, 0, 1);
    auto *aura = static_cast<SkullAura *>(taskHead->next);
    auto *mirror = static_cast<MirrorEffect *>(aura->next);
    assert(mirror->update == updateMirrorEffect && actor.lighting.lightScale.w == 32);
    assert(aura->update == updateSkullAura && aura->model == &actor.lighting);
    assert(aura->health == &playerActors[0]->health);
    for (int j = 0; j < 60; ++j) {
        assert(mirror->height[j] == (j % 30) * -5);
        assert(mirror->position[j].y == center.y + mirror->height[j]);
        assert(mirror->position[j].z == center.z + 50);
    }
    tick();
    assert(effectCount[0] == 60);
    auto *p = EFFECT_WORDS(0);
    assert(p[0].bits == 45 && p[1].bits == EFFECT_ADDRESS(drawCaptureQuad));
    assert(p[21].scalar == -8 && p[22].scalar == -8 && p[24].bits == 0x80ffffff);
    assert(p[27].scalar == 8 && p[28].scalar == -8 && p[33].scalar == -8 && p[34].scalar == 8);
    assert(p[25].scalar < p[31].scalar && p[26].scalar > p[38].scalar);
    actor.lighting.position.x = 80;
    mirror->spin[0] = 1.5707963f;
    ++renderFrame;
    tick();
    assert(!effectCount[0] && absoluteValue(mirror->position[0].x - 130) < 0.001f);
    actor.lighting.submittedFrame = renderFrame;
    tick(1);
    assert(effectCount[0] == 60 && absoluteValue(mirror->position[0].x - 130) < 0.001f);
    actor.lighting.renderFlags = 0x400;
    tick();
    tick();
    assert(taskCount == 2 && !effectCount[0]);
    playerActors[0] = savedPlayer;
    missionFlags = 0;
}

void checkCutParticles()
{
    checkLifeEffects();
    checkHyaEffects();
    checkAppearances();
    checkCircle();
    checkMirror();
}
