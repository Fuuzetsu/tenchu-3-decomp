// Firework tasks with fixed random draws and a translation-only camera.
#include "audio.h"
#include "effect_render.h"
#include "explosion.h"
#include "fireworks.h"
#include "screen.h"
#include "stage.h"
#include "test_vectors.h"
#include "test_view.h"

unsigned gameFlags, stageSignals, repeatButtons[2];
unsigned char effectTileData[128];
int effectViewIndex;
static int sound, lightsAdded;
static Vec4 lightColor;
static float lightRadius;

int randomBelow(int limit) { assert(limit == 360); return 0; }
float randomUnit() { return 0.0f; }
void playPositionSound(unsigned short id, const Vec4 *) { sound = id; }
int addDynamicLight(const Vec4 *, const Vec4 *color, float radius, int enabled, unsigned flags)
{
    assert(enabled && !flags && color->w == 1);
    lightRadius = radius;
    lightColor = *color;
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
template <> void drawTextureQuad<BlendOne>(int, unsigned) { assert(false); }
template <> void drawTextureQuad<InverseSourceAlpha>(int, unsigned) { assert(false); }

static void tick(int redraw = 0)
{
    lightsAdded = 0;
    resetEffectQueue();
    runTasks(redraw);
    for (int screen = 0; screen < 2; ++screen) {
        assert(effectWordCount[screen] == effectCount[screen] * 46);
        for (unsigned i = 0; i < effectCount[screen]; ++i) {
            auto *p = EFFECT_WORDS(screen) + EFFECT_OFFSETS(screen)[i];
            assert(p[0].bits == 46 && (p[3].bits == 6 || p[3].bits == 2) && p[5].bits == 24);
            assert(p[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>) ||
                   p[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        }
    }
}

static void checkStreak()
{
    Vec4 ends[] = {{10, 20, 500, 10}, {70, 40, 600, 4}};
    Vec4 colors[] = {{64, 32, 255, 140}, {16, 8, 4, 20}};
    resetEffectQueue();
    effectViewIndex = 1;
    assert(drawSparkStreak(7, ends, colors, 0) == 7);
    assert(!effectCount[0] && effectCount[1] == 3);
    auto *x = EFFECT_WORDS(1);
    auto *y = x + 46;
    assert(x[2].scalar == 550 && x[3].bits == 6 && x[22].scalar == 5 && x[23].scalar == -20);
    assert(x[25].bits == 0xff4020ff && x[37].bits == 0x28100804);
    assert(y[22].scalar == 10 && y[23].scalar == -25 && y[41].scalar == -38);
    assert(y[26].scalar == 0.5f / 256 && y[27].scalar == 144.5f / 256);
    for (int i = 0; i < 46; ++i)
        assert(y[i].bits == y[i+46].bits);
    effectViewIndex = 0;
}

static const Vec4 position = {10, -50, 500, 1};
static void checkBurst()
{
    Vec4 start = {128, 0, 0, 255}, mid = {0, 128, 0, 255}, end = {16, 32, 64, 0};
    Vec4 v = {4, 2, 0, 0}, point;
    sparkPosition(&point, &position, &v, 0.5f, 0.5f, 2);
    assert(point.x == 17 && point.y == -45.5f && point.z == 500);
    auto *fire = createFirework(300, &position, &start, &mid, &end, 20, 40, 800);
    assert(taskCount == 3 && sound == 77 && fire->count == 100 && fire->highlight.x == 192);
    auto *sparks = static_cast<FireworkSpark *>(fire->particles);
    fire->angle = 3.14f;
    tick();
    assert(effectCount[0] == 301 && lightsAdded == 1 && lightColor.x == 63.75f && lightRadius == 2500);
    assert(fire->angle < -3 && sparks[99].age == 1 && sparks[99].progress == 0.05f);
    assert(sparks[0].position.z == 900 && sparks[0].velocity.z == 40);
    gameFlags = SplitScreen;
    tick(1);
    assert(effectCount[0] == 601 && effectCount[1] == 1 && sparks[0].age == 1 && lightsAdded == 2);
    tick();
    assert(sparks[0].age == 2 && sparks[0].progress == 0.1f);
    gameFlags = 0;
    for (int i = 2; i < 20; ++i)
        tick();
    assert(!fire->particles && !(fire->taskFlags & TaskActive));
    tick();
    assert(taskCount == 2);
}

static void checkTrail()
{
    auto *trail = createFireworkTrail(&position, 20);
    assert(sound == 76 && trail->count == 6 && taskCount == 3);
    auto *smoke = static_cast<FireworkPuff *>(trail->particles);
    tick();
    assert(effectCount[0] == 5 && lightRadius == 1000 && trail->age == 1 && trail->position.y == -100);
    assert(smoke[0].phase == 1 && smoke[0].life == 89 && !smoke[1].phase && smoke[1].delay == 3);
    auto *p = EFFECT_WORDS(0) + 4 * 46;
    assert(p[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
    assert(p[25].bits == 0x17707070);
    tick(1);
    assert(smoke[0].life == 89 && trail->age == 1);
    for (int i = 1; i < 16; ++i)
        tick();
    assert(trail->trailEnd.y == -50 && smoke[3].phase == 1);
    tick();
    assert(trail->trailEnd.y < -90 && smoke[4].phase == 1);
    stageSignals = EndStage;
    tick();
    assert(!trail->particles && !lightsAdded && !effectCount[0]);
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
}

// Provide spare storage for the second view. The original task allocates
// only count puffs but keeps advancing the same pointer on the next view.
static void checkTrailViews()
{
    Firework trail = {};
    FireworkPuff puffs[2] = {};
    trail.count = 1;
    trail.particles = puffs;
    trail.position = trail.trailEnd = position;
    trail.duration = 1;
    trail.startColor = {32, 64, 128, 90};
    puffs[0].position = puffs[1].position = position;
    puffs[0].phase = puffs[1].phase = 1;
    puffs[0].life = puffs[1].life = 3;
    puffs[1].position.z = 600;
    gameFlags = SplitScreen;
    resetEffectQueue();
    assert(renderFireworkTrail(&trail, 3, effectTileData) == 2);
    assert(effectCount[0] == 8 && effectCount[1] == 2);
    assert(EFFECT_WORDS(1)[46+2].scalar == 600);
    assert(puffs[0].life == 2 && puffs[1].life == 3);
    gameFlags = 0;

    // A culled puff skips the pointer increment too.
    resetEffectQueue();
    trail.count = 2;
    puffs[0].position.z = -10;
    assert(!renderFireworkTrail(&trail, 3, effectTileData));
    assert(!puffs[0].life && puffs[1].life == 3 && effectCount[0] == 4);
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
    checkStreak();
    checkBurst();
    checkTrail();
    checkTrailViews();
}
