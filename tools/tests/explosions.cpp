// Exercise the two creation paths and the full task lifetime with a
// fixed random stream and controlled floor, lights and platform calls.
#include "block_pool.h"
#include "effect_playback.h"
#include "effect_render.h"
#include "effect_surface.h"
#include "explosion.h"
#include "screen.h"
#include "tracked_effects.h"
#include "recorded_frame.h"
#include "test_view.h"
#include <initializer_list>

unsigned stageSignals, gameFlags, repeatButtons[2];
int effectViewIndex;
static int lightsAdded, floorQueries, online, host;
static float floorLevel;
static Vec4 lightPosition;
int onlineSessionActive() { return online; }
int isSessionHost() { return host; }
int randomBelow(int n) { return n / 2; }
float randomUnit() { return 0.5f; }

float effectClearance(const Vec4 *, float radius)
{
    assert(radius == 1);
    ++floorQueries;
    return floorLevel;
}

int addDynamicLight(const Vec4 *position, const Vec4 *color, float radius, int enabled, unsigned flags)
{
    if (radius == 100) {
        assert(enabled && !flags && color->x == 4 && color->y == 2.4f && color->z == 1.5f && color->w == 3);
        lightPosition = *position;
        return ++lightsAdded;
    }
    assert(radius == 500 && enabled && !flags);
    assert(color->x == 2 && color->y == 1.8f && color->z == 1.16f && color->w == 4);
    lightPosition = *position;
    return ++lightsAdded;
}

ApiVector4::ApiVector4(float a, float b, float c, float d)
{
    x = a; y = b; z = c; w = d;
}

ApiMatrix *apiIdentity(ApiMatrix *out)
{
    static_cast<Matrix4 &>(*out) = identity;
    return out;
}

ApiMatrix *apiTranslation(ApiMatrix *out, float x, float y, float z)
{
    apiIdentity(out);
    out->rows[3] = {x, y, z, 1};
    return out;
}


template <> void drawSolidList<LineList, BlendOne>(int, unsigned) { assert(false); }
template <> void drawTextureQuad<BlendOne>(int, unsigned) { assert(false); }
template <> void drawTextureQuad<InverseSourceAlpha>(int, unsigned) { assert(false); }
void subtractTextureQuad(int, unsigned) { assert(false); }

static Task *find(TaskCallback update)
{
    for (Task *p = taskHead; p; p = p->next)
        if (p->update == update)
            return p;
    return nullptr;
}

static void tick(int redraw = 0)
{
    resetEffectQueue();
    runTasks(redraw);
    for (int screen = 0; screen < 2; ++screen) {
        assert(effectWordCount[screen] == effectCount[screen] * 46);
        for (unsigned i = 0; i < effectCount[screen]; ++i) {
            auto *p = EFFECT_WORDS(screen) + EFFECT_OFFSETS(screen)[i];
            assert(p[0].bits == 46 && p[3].bits == 6 && p[5].bits == 24);
            assert(p[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>) ||
                   p[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>) ||
                   p[1].bits == EFFECT_ADDRESS(subtractTextureQuad));
            assert(p[2].scalar >= 500 && p[2].scalar <= 500.25f);
        }
    }
}

static ExplosionParticle *layer(TaskCallback update)
{
    auto *p = static_cast<ExplosionParticle *>(find(update));
    assert(p && p->group == 17 && p->alternate);
    return p;
}

static void checkLive()
{
    clearRecordedEffects();
    host = online = 1;
    floorLevel = 5;
    Vec4 center = {10.9f, -100.5f, 500.25f, 1};
    startExplosion(&center);
    assert(taskCount == 3 && find(updateExplosion));
    assert(shortEffectCount == 1 && !longEffectCount && shortEffects[0].type == 20);
    auto *point = shortEffects[0].value;
    assert(!shortEffects[0].option && point[0] == 10 && point[1] == -100 && point[2] == 500);
    tick();
    auto *wave = layer(updateExplosionWave);
    assert(taskCount == 6 && wave->position.y == 0 && wave->size == 32);
    assert(wave->position.x == center.x && !find(updateExplosionSparks));
    center.x = 12;
    tick();
    assert(taskCount == 7 && layer(updateExplosionSparks)->origin.x == 12);
    center.x = 13;
    tick();
    assert(taskCount == 10 && layer(updateExplosionEmbers)->origin.x == 13);
    assert(find(updateExplosionLines) && find(updateExplosionLateLines));
    center.x = 14;
    tick();
    assert(taskCount == 12 && layer(updateExplosionSmoke)->origin.x == 14);
    assert(!(find(updateExplosion)->taskFlags & TaskActive));
    tick();
    assert(taskCount == 11 && !find(updateExplosion) && wave->origin.x == 10.9f);
    host = 0;
    startExplosion(&center);
    stageSignals = EndStage;
    tick();
    assert(!effectCount[0] && shortEffectCount == 1);
    tick();
    assert(taskCount == 2);
    stageSignals = online = 0;
}

static void checkReplay()
{
    clearRecordedEffects();
    floorLevel = -80;
    lightsAdded = floorQueries = 0;
    Vec4 center = {10, -100, 500, 1};
    createExplosion(&center);
    assert(taskCount == 11 && !find(updateExplosion) && !shortEffectCount);
    center.x = 60;
    auto *wave = layer(updateExplosionWave);
    auto *flare = layer(updateExplosionFlare);
    auto *reflection = layer(updateExplosionReflection);
    auto *sparks = layer(updateExplosionSparks);
    auto *smoke = layer(updateExplosionSmoke);
    auto *ground = layer(updateExplosionGroundSmoke);
    auto *embers = layer(updateExplosionEmbers);
    auto *lines = static_cast<ExplosionLine *>(find(updateExplosionLines));
    auto *late = static_cast<ExplosionLine *>(find(updateExplosionLateLines));
    for (int frame = 1; frame <= 225; ++frame) {
        tick();
        assert(!effectCount[1] && floorQueries == 10);
        assert(lightsAdded == (frame >= 11));
        if (frame == 1) {
            assert(!effectCount[0] && wave->origin.x == 10 && wave->position.y == -80);
            assert(wave->size == 6.4f && ground->size == 0.6f && reflection->size == 0.6f);
            assert(sparks[0].life == 69 && sparks[1].life == 84 && sparks[29].life == 89);
            assert(lines[0].life == 44 && late[0].life == 84);
            assert(embers[6].size == 96 && embers[6].life == 114);
            assert(smoke[0].life == 199 && smoke[9].life == 224);
        }
        if (frame == 11) {
            assert(lightPosition.x == 10 && lightPosition.y == -100 && lightPosition.z == 500);
            assert(flare->life == 29 && flare->size == 16 && sparks->position.y == -110);
        }
        if (frame == 12) {
            assert(flare->size == 35 && flare->green == 248 && reflection->size == 24.6f);
            assert(sparks->size == 11 && sparks->alpha == 240 && sparks->position.y < -110);
            tick(1);
            assert(flare->life == 28 && sparks->life == 58 && effectCount[0] > 4);
        }
        if (frame == 22) {
            assert(smoke->size == 13 && smoke->alpha == 232 && ground->size == 3.6f);
            assert(!find(updateExplosionWave));
        }
        if (frame <= 90) {
            for (int i = 0; i < 30; ++i) {
                auto &a = sparks[i];
                auto &b = sparks[i + 30];
                assert(a.life == b.life && a.tile == b.tile && a.alpha == b.alpha);
                if (a.life < 59) {
                    assert(b.velocity.y == a.velocity.y * 0.5f);
                    assert(b.position.y == a.position.y + b.velocity.y);
                } else {
                    assert(a.velocity.y == b.velocity.y && a.position.y == b.position.y);
                }
            }
        }
        if (frame == 91)
            assert(!find(updateExplosionSparks) && !find(updateExplosionLines) && find(updateExplosionLateLines));
        if (frame == 225)
            assert(taskCount == 3 && !(smoke->taskFlags & TaskActive));
    }
    tick();
    assert(taskCount == 2 && !effectCount[0]);
}

static void checkViews()
{
    ExplosionLine lines[20] = {};
    for (auto &line : lines)
        line.life = 40;
    lines->life = 39;
    lines->phase = 1;
    lines->alpha = 88;
    for (auto &corner : lines->corners)
        corner = {0, 0, 500, 1};
    gameFlags = SplitScreen;
    for (int view : {0, 1}) {
        effectViewIndex = view;
        resetEffectQueue();
        drawExplosionLateLines(lines);
        assert(effectCount[view] == 2 && !effectCount[1 - view]);
        auto *p = EFFECT_WORDS(view);
        assert(p[25].bits == 0x58ffffff && p[26].scalar == 0.5f);
    }
    resetEffectQueue();
    drawExplosionLines(lines);
    for (int view : {0, 1})
        assert(effectCount[view] == 1 && EFFECT_WORDS(view)[26].scalar == 0.75f);
}

static void checkSmoke()
{
    Vec4 center = {10, -100, 500, 1};
    ModelLighting model = {};
    for (int rate : {0, 1}) {
        clearRecordedEffects();
        gameFlags = rate ? Timing50Hz : 0;
        host = online = 1;
        floorLevel = 6;
        createSmokeBall(&model, &center);
        auto *ball = static_cast<SmokeBall *>(find(updateSmokeBall));
        auto *shadow = static_cast<SmokeShadow *>(find(updateSmokeShadow));
        int life = rate ? 300 : 360;
        assert(ball->life == life && shadow->life == life && ball->id == 0);
        assert(recordedEffectMask == 1 && shortEffectCount == 1 && shortEffects[0].type == 24);
        center.x = 14;
        tick();
        assert(shortEffectCount == 2 && shortEffects[1].type == 25 && shortEffects[1].value[0] == 14);
        assert(ball->remaining[39] == 78 && ball->center.x == 14 && shadow->position.y == 0);
        assert(effectCount[0] == 21 && !effectCount[1]);
        auto *p = EFFECT_WORDS(0);
        assert(p[1].bits == EFFECT_ADDRESS(subtractTextureQuad) && p[25].bits == 0x20303030);
        for (int i = 1; i <= 20; ++i) {
            auto *q = p + EFFECT_OFFSETS(0)[i];
            assert(q[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
            assert(q[25].bits == 0x585246 && q[26].scalar == 65.0f / 256);
        }
        tick();
        assert(!ball->phase[0] && ball->remaining[0] == 75 && ball->remaining[1] == 1);
        assert(ball->alpha[38] == 77 && ball->alpha[39] == 81);
        assert(effectCount[0] == 20);
        for (int frame = 3; frame <= life; ++frame) {
            clearRecordedEffects();
            tick();
            assert(shortEffectCount == 1 && shortEffects[0].type == 25);
        }
        assert(!ball->life && !shadow->life && shadow->alpha == 1);
        tick();
        assert(!recordedEffectMask && shortEffectCount == 2 && shortEffects[1].type == 26);
        tick();
        assert(taskCount == 2);
    }

    // A replay timeout drops the emitter. Its shadow has its own lifetime.
    clearRecordedEffects();
    gameFlags = 0;
    host = 0;
    recordedEffectId = 17;
    recordedTimers[17] = 1;
    createSmokeBall(nullptr, &center);
    tick();
    auto *ball = static_cast<SmokeBall *>(find(updateSmokeBall));
    assert(ball->id == 17 && ball->life == 359);
    tickRecordedTimers();
    tick();
    assert(!ball->life);
    tick();
    tick();
    assert(!find(updateSmokeBall) && find(updateSmokeShadow) && !shortEffectCount);
    stageSignals = EndStage;
    tick();
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
}

static void checkFuse()
{
    gameFlags = SplitScreen;
    online = host = 1;
    lightsAdded = 0;
    Vec4 center = {15, -100, 500, 1};
    ModelLighting model = {};
    clearRecordedEffects();
    recordedEffectMask = 3;
    auto *fuse = static_cast<Fuse *>(createFuse(&model, &center));
    assert(shortEffectCount == 1 && shortEffects[0].type == 21 && shortEffects[0].option == 2);
    assert(fuse->delay[19] == 57 && recordedEffectMask == 7);
    for (int frame = 1; frame <= 58; ++frame) {
        center.x += 1;
        clearRecordedEffects();
        resetEffectQueue();
        runTasks(0);
        assert(lightsAdded == frame && lightPosition.x == center.x);
        assert(fuse->life == 50 && !fuse->stopped);
        assert(shortEffectCount == 1 && shortEffects[0].type == 22);
        assert(shortEffects[0].option == 2 && shortEffects[0].value[0] == center.x);
        for (int screen : {0, 1}) {
            auto *p = EFFECT_WORDS(screen);
            assert(effectCount[screen] == 1 && p[0].bits == effectWordCount[screen]);
            assert(p[1].bits == EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
            unsigned lines = p[p[0].bits - 1].bits;
            assert(p[0].bits == 22 + 8 * lines && lines == unsigned((frame + 2) / 3));
            if (frame == 1) {
                assert(p[21].scalar == 16 && p[22].scalar == 105 && p[25].scalar == 16);
                assert(p[26].scalar == 106.5f && p[24].bits == 0xf7ff8850);
            }
        }
    }
    model.renderFlags |= 0x400;
    runTasks(0);
    assert(fuse->stopped && fuse->life == 49 && lightsAdded == 58);
    assert(shortEffectCount == 3 && shortEffects[1].type == 22 && shortEffects[2].type == 23);
    assert(recordedEffectMask == 3 && shortEffects[2].option == 2);
    for (int frame = 0; frame < 51; ++frame) {
        resetEffectQueue();
        runTasks(0);
    }
    assert(taskCount == 2 && shortEffectCount == 3 && lightsAdded == 58);

    clearRecordedEffects();
    host = 0;
    recordedEffectId = 7;
    recordedTimers[7] = 0;
    fuse = static_cast<Fuse *>(createFuse(nullptr, &center));
    resetEffectQueue();
    runTasks(0);
    assert(fuse->stopped && fuse->life == 49 && !fuse->phase[0]);
    assert(!shortEffectCount && effectWordCount[0] == 22 && EFFECT_WORDS(0)[21].bits == 0);
    stageSignals = EndStage;
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initView();
    firstViewMatrix = secondViewMatrix = identity;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.0001f;
    secondProjection = firstProjection;
    initTasks();
    checkLive();
    checkReplay();
    checkSmoke();
    checkFuse();
    checkViews();
}
