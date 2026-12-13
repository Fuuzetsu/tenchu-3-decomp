// Exercise the two creation paths and the full task lifetime with a
// fixed random stream and controlled floor, lights and platform calls.
#include "block_pool.h"
#include "effect_playback.h"
#include "effect_render.h"
#include "effect_surface.h"
#include "explosion.h"
#include "screen.h"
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
    checkViews();
}
