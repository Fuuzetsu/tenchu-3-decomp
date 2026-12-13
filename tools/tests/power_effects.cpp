// Run efSINM, the joint auras and the change cloud with synthetic model
// positions. Keep the scheduler, motion, recording slots and queues live.
#include "block_pool.h"
#include "change_effect.h"
#include "cut_actions.h"
#include "fire_burst.h"
#include "effect_render.h"
#include "recorded_frame.h"
#include "screen.h"
#include "sinm.h"
#include "test_view.h"
#include "view.h"
#include <cmath>
#include <initializer_list>

unsigned stageSignals, gameFlags, missionFlags, repeatButtons[2];
int effectViewIndex;
static Camera eyes[2];
Camera *primaryCamera = &eyes[0], *secondaryCamera = &eyes[1];
static ModelLighting owner;
static int lightCount, soundCount, selected;
static Vec4 origin = {15, -100, 500, 1};

int onlineSessionActive() { return 1; }
int isSessionHost() { return 1; }
int randomBelow(int n) { return n / 2; }
float randomUnit() { return 0.5f; }
unsigned char effectModelId(ModelLighting *model)
{
    assert(model == &owner);
    return 9;
}

void jointPosition(Vec4 *out, ModelLighting *model, int joint)
{
    assert(model == &owner);
    *out = model->position;
    out->x += joint;
}

int addDynamicLight(const Vec4 *p, const Vec4 *color, float radius, int enabled, unsigned flags)
{
    static const Vec4 colors[] = {
        {0.64f, 0.88f, 1.275f, 0.5f}, {1.275f, 0.72f, 1.275f, 0.5f},
        {0.96f, 0.16f, 0.16f, 0.5f}, {1.275f, 1.275f, 0.16f, 0.5f}
    };
    auto &expected = colors[selected];
    assert(radius == 100 && enabled && !flags);
    assert(color->x == expected.x && color->y == expected.y && color->z == expected.z && color->w == 0.5f);
    assert(p->x == origin.x && p->y == origin.y - (lightCount + 1) * 15 && p->z == origin.z);
    return ++lightCount;
}

int playEffect(unsigned short id, unsigned char source)
{
    assert(id == 10 && !source);
    return ++soundCount;
}

ApiVector4::ApiVector4(float a, float b, float c, float d)
{
    x = a; y = b; z = c; w = d;
}

ApiVector4 *apiScale4(ApiVector4 *out, const ApiVector4 *in, float scale)
{
    *static_cast<Vec4 *>(out) = {in->x * scale, in->y * scale, in->z * scale, in->w * scale};
    return out;
}

ApiVector4 *apiNormalize4(ApiVector4 *out, const ApiVector4 *v)
{
    float length = std::sqrt(v->x*v->x + v->y*v->y + v->z*v->z + v->w*v->w);
    assert(length > 0);
    return apiScale4(out, v, 1 / length);
}

template <> void drawTextureQuad<BlendOne>(int, unsigned) { assert(false); }
template <> void drawTextureQuad<InverseSourceAlpha>(int, unsigned) { assert(false); }
template <> void drawTextureQuads<BlendOne>(int, unsigned) { assert(false); }
template <> void drawTextureQuads<InverseSourceAlpha>(int, unsigned) { assert(false); }
template <> void drawSolidFace<TriangleStrip, BlendOne>(int, unsigned) { assert(false); }

static void tick(int redraw = 0)
{
    resetEffectQueue();
    runTasks(redraw);
}

static void stop()
{
    stageSignals = EndStage;
    tick();
    tick();
    assert(taskCount == 2);
    stageSignals = gameFlags = 0;
    owner.renderFlags = 0;
}

static EffectWord *packet(int screen, unsigned i)
{
    assert(i < effectCount[screen]);
    return EFFECT_WORDS(screen) + EFFECT_OFFSETS(screen)[i];
}

static void checkBursts()
{
    unsigned colors[] = {0x80b0ff, 0xff90ff, 0xc02020, 0xffff00};
    for (selected = 0; selected < 4; ++selected) {
        Task *linked = nullptr;
        clearRecordedEffects();
        lightCount = 0;
        gameFlags = SplitScreen;
        auto *burst = static_cast<SinmEffect *>(
            selected == SinmBlue ? createSinm(&origin) :
            selected == SinmViolet ? createVioletSinm(&origin) :
            selected == SinmRed ? attachSinm(&origin, &owner, 40, &linked) :
                                   attachGoldSinm(&origin, &owner, 40, &linked));
        assert(burst && burst->color == selected);
        if (selected < SinmRed) {
            assert(shortEffectCount == 1 && shortEffects[0].type == 27 && !linked);
        } else {
            assert(linked && burst->aura == linked && burst->aura->delay == 70);
            assert(!shortEffectCount && longEffectCount == (selected == SinmRed));
            if (selected == SinmRed)
                assert(longEffects[0].type == 28 && longEffects[0].option == 9 && longEffects[0].value[3] == 40);
        }
        owner.renderFlags = 0x400;
        for (int frame = 1; frame <= 119; ++frame) {
            tick();
            if (frame < 63)
                assert(!effectCount[0] && !effectCount[1] && !lightCount);
            if (frame == 63) {
                assert(lightCount == 1 && taskCount == 7 && burst->remaining[0] == 11);
                for (int view : {0, 1}) {
                    assert(effectCount[view] == 4);
                    auto *p = packet(view, 0);
                    assert(p->bits == 46 && p[3].bits == 2 && p[25].bits == (0x20000000 | colors[selected]));
                }
            }
            if (frame == 65) {
                assert(taskCount == 7 && effectCount[0] == 28 && effectCount[1] == 28);
                auto *p = packet(0, 0);
                assert(p->bits == 37 && p[24].bits == (0x75000000 | colors[selected]));
            }
            if (frame == 75)
                assert(taskCount == 19);
        }
        assert(lightCount == 32 && taskCount == 2);
        stop();
    }
}

static void checkTimers()
{
    Task *red = nullptr, *gold = nullptr;
    auto *fire = static_cast<SinmEffect *>(attachSinm(&origin, &owner, 11, &red));
    auto *shine = static_cast<SinmEffect *>(attachGoldSinm(&origin, &owner, 12, &gold));
    fire->stop = shine->stop = 1;
    tick();
    assert(fire->aura->life == 80 && shine->aura->life == 82);
    assert(fire->aura->delay == 69 && shine->aura->delay == 69);
    assert(!effectCount[0]);
    auto *again = static_cast<SinmEffect *>(attachSinm(&origin, &owner, 18, &red));
    attachGoldSinm(&origin, &owner, 20, &gold);
    assert(again->aura == red && again->aura->life == 88 && !again->aura->delay);
    assert(shine->aura == gold && shine->aura->life == 82 && shine->aura->delay == 69);
    owner.position.x += 100;
    tick();
    auto *aura = again->aura;
    assert(aura->position[0][0].x == owner.position.x + 14 && aura->tile[0][0] == 3);
    assert(aura->alpha[0][0] == 2 && aura->remaining[0][0] == 9);
    assert(packet(0, 0)[25].bits == 0x04780f00);
    missionFlags = 1;
    tick(1);
    assert(!effectCount[0]);
    missionFlags = 0;
    setGameplaySuspension(1);
    tick();
    assert(!effectCount[0] && aura->life == 87);
    setGameplaySuspension(0);
    stop();

    short timer = 0;
    aura = createTimedAura(&owner, &timer);
    tick();
    assert(!effectCount[0] && !aura->phase[0][0]);
    timer = 25;
    tick();
    assert(aura->intensity == 5 && aura->phase[0][0] && timer == 25);
    timer = 8;
    tick();
    assert(aura->intensity == 2 && timer == 8);
    timer = -1;
    tick();
    assert(!effectCount[0] && taskCount == 3);
    stop();
}

static void checkGlows()
{
    PowerAura aura = {};
    for (int joint = 0; joint < 6; ++joint) {
        for (int p = 0; p < 4; ++p) {
            aura.position[joint][p] = {0, 0, float(500 + joint * 10 + p), 1};
            aura.alpha[joint][p] = 10 + joint;
            aura.phase[joint][p] = 1;
            aura.remaining[joint][p] = 17;
        }
    }
    aura.velocity[0][0].z = 700;
    eyes[1].eye.x = 500;
    gameFlags = SplitScreen;
    for (int gold : {0, 1}) {
        resetEffectQueue();
        (gold ? drawGoldAura : drawRedAura)(&aura);
        unsigned tint = gold ? 0xffff00 : 0x780f00;
        assert(effectCount[0] == 7 && effectCount[1] == 7);
        auto *batch = packet(0, 0);
        assert(batch->bits == 599 && batch[598].bits == 24);
        assert(batch[25].bits == ((gold ? 10u : 20u) << 24 | tint));
        for (int joint = 0; joint < 6; ++joint) {
            auto *p = packet(0, joint + 1);
            // The stale inner index reaches the next joint, then velocity
            // and the low byte of the first remaining counter.
            float expectedZ = joint == 5 ? 700 : 510 + joint * 10;
            unsigned expectedAlpha = joint == 5 ? 17 : 11 + joint;
            assert(std::fabs(p[20].scalar - (expectedZ - 30)) < 0.001f);
            assert(p[25].bits == (expectedAlpha << 24 | tint));
            assert(p[18].scalar == 0 && packet(1, joint + 1)[18].scalar > 0);
        }
    }
    gameFlags = 0;
}

static void checkChanges()
{
    for (int requested : {30, 75, 90, 120}) {
        gameFlags = SplitScreen;
        soundCount = 0;
        auto *cloud = static_cast<ChangeCloud *>(spawnChangeEffect(&origin, requested));
        assert(cloud->life == 60 && cloud->expansion == 50);
        int cues = 0;
        for (int frame = 1; frame <= 60; ++frame) {
            tick();
            if (frame == 8 || frame == 21 || frame == 34 || frame == 47 || frame == 60)
                ++cues;
            assert(cloud->life == 60 - frame && soundCount == cues);
            for (int view : {0, 1}) {
                auto *p = packet(view, 0);
                assert(effectCount[view] == 1 && p[3].bits == 6);
                unsigned n = frame <= 20 ? 30 : 0;
                assert(p->bits == 23 + n * 24 && p[p->bits - 1].bits == n);
                if (frame == 2) {
                    assert(p[25].bits == 0x28828278 && cloud->position[0].z == 513.5f);
                    assert(cloud->size[0] == 124.5f && cloud->remaining[0] == 19);
                }
            }
        }
        tick();
        tick();
        assert(taskCount == 2 && !effectCount[0]);
    }
}

ApiVector4 &ApiVector4::operator/=(float divisor)
{
    x /= divisor;
    y /= divisor;
    z /= divisor;
    w /= divisor;
    return *this;
}

ApiMatrix *apiIdentity(ApiMatrix *out)
{
    static_cast<Matrix4 &>(*out) = identity;
    return out;
}

static void checkFireBursts()
{
    clearRecordedEffects();
    gameFlags = SplitScreen;
    scatterFireBursts(&origin);
    assert(taskCount == 14 && shortEffectCount == 3 && !longEffectCount);
    for (int i = 0; i < 3; ++i) {
        auto &e = shortEffects[i];
        assert(e.type == 29 && !e.option);
        assert(e.value[0] == 15 && e.value[1] == -100 && e.value[2] == 500);
    }
    auto *sparks = static_cast<BurstSparks *>(taskHead->next);
    auto *plume = static_cast<BurstFire *>(sparks->next);
    auto *fire = static_cast<BurstFire *>(plume->next);
    BurstSmoke *smoke = nullptr;
    for (Task *p = taskHead->next; p; p = p->next) {
        if (p->update == updateBurstSmoke)
            smoke = static_cast<BurstSmoke *>(p);
        if (p->update == updateBurstPlume) {
            // The first empty plume packet precedes particle initialization.
            for (auto &v : static_cast<BurstFire *>(p)->position)
                v = {};
        }
    }
    assert(sparks->update == updateBurstSparks && sparks->life == 240);
    assert(plume->update == updateBurstPlume && plume->life == 80);
    assert(fire->update == updateBurstFire && fire->life == 60);
    assert(smoke && smoke->update == updateBurstSmoke && smoke->life == 160 && smoke->priority == 23001);
    for (int frame = 1; frame <= 240; ++frame) {
        tick();
        unsigned groups = (frame <= 60 ? 2 : 0) + (frame >= 10 && frame <= 80) +
            (frame >= 11 && frame <= 160) + (frame > 1 ? 15 : 0);
        for (int screen : {0, 1}) {
            assert(effectCount[screen] == groups * 3);
            for (unsigned n = 0; n < effectCount[screen]; ++n) {
                auto *p = packet(screen, n);
                assert(p[3].bits == 6 && p[5].bits == 24);
                if (p[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>)) {
                    assert(p->bits == 46);
                    assert(p[25].bits == (unsigned(sparks->alpha[0]) << 24 | 0x807070));
                    assert(p[31].bits == (unsigned(sparks->alpha[0] / 2) << 24 | 0x806060));
                } else {
                    assert(p->bits == 23 + 24 * p[p->bits - 1].bits);
                }
            }
        }
        if (frame == 1) {
            assert(fire->group == 17 && plume->group == 2 && smoke->group == 2);
            assert(fire->alpha[0] == 50 && fire->remaining[19] == 10);
            auto *first = packet(0, 0);
            auto *second = packet(0, 1);
            assert(first[1].bits == EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
            assert(second[1].bits == EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
            assert(first[2].scalar == 0 && second[2].scalar == 500);
            assert(first->bits == 263 && second->bits == 263 && second[25].bits == 0x32605050);
        }
        if (frame == 10)
            assert(packet(0, 15)->bits == 23 && !plume->phase[0] && !smoke->phase[0]);
        if (frame == 11) {
            assert(plume->phase[0] && smoke->phase[0] && !fire->phase[0]);
            assert(plume->size[0] == 92.5f && smoke->size[0] == 42.5f);
            assert(packet(0, 15)->bits == 263 && packet(0, 16)->bits == 23);
            auto *p = packet(0, effectCount[0] - 1);
            assert(p->bits == 383 && p[25].bits == 0x1e0a0a0a);
        }
        if (frame == 240)
            assert(taskCount == 5 && sparks->alpha[29] == 2 && !sparks->life);
    }
    tick();
    tick();
    assert(taskCount == 2 && !effectCount[0]);
    createFireBurst(&origin);
    stop();
}

void checkFireEffects();

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initView();
    initTasks();
    firstViewMatrix = secondViewMatrix = identity;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.0001f;
    secondProjection = firstProjection;
    owner.position = origin;
    checkBursts();
    checkTimers();
    checkGlows();
    checkChanges();
    checkFireBursts();
    checkFireEffects();
}
