// Drive the allocator, tasks, collision registry and command queue together.
#include "block_pool.h"
#include "body_list.h"
#include "effect_render.h"
#include "flame_effects.h"
#include "mission_event.h"
#include "screen.h"
#include "stage.h"
#include "wind.h"
#include "test_view.h"

unsigned gameFlags, stageSignals, repeatButtons[2];
float captureWidth = 640, captureHeight = 480;
Wind *stageWind;
static int online;
int onlineSessionActive() { return online; }
void emptyTask(void *) {}
float randomUnit() { return 0.5f; }
int randomBelow(int n) { return n / 2; }
ApiVector4::ApiVector4(float a, float b, float c, float d)
{
    x = a; y = b; z = c; w = d;
}
void drawCaptureQuad(int, unsigned) { assert(false); }
template <> void drawTextureQuad<BlendOne>(int, unsigned) { assert(false); }
template <> void drawTextureQuad<InverseSourceAlpha>(int, unsigned) { assert(false); }

static void commands()
{
    EventManager manager = {};
    unsigned stream[33] = {0xff000004};
    const unsigned types[] = {0x01040001, 0x00050001, 0x02060002, 0x80070000};
    for (int i = 0; i < 4; ++i) {
        stream[1 + 8*i] = types[i];
        float *p = (float *)&stream[2 + 8*i];
        for (int k = 0; k < 7; ++k)
            p[k] = 10*i + k;
    }
    candles.count = 7;
    flames[0].count = 4;
    loadEventLights(&manager);
    assert(candles.count == 7 && flames[0].count == 4);
    manager.flags = 4;
    manager.lights = stream;
    loadEventLights(&manager);
    assert(!flames[0].count && flames[1].count == 2 && candles.count == 1);
    assert(flameLights[1][0] == 4 && flameLights[1][1] == 5);
    assert(flames[1].positions[1].z == 12 && flames[1].positions[1].w == 1);
    assert(candles.positions[0].y == 21 && candles.positions[0].w == 1);
    assert(lights[4].flags == 0x8000 && lights[4].radius == 6 && lights[4].color.z == 5);
    assert(!lights[5].enabled && lights[6].flags == 0x4000 && lights[6].position.x == 20);
    assert(lights[7].enabled && !lights[7].flags && lights[7].radius == 36);
    clearFlameLights();
    assert(!flameLights[1][0] && !flameLights[1][1]);
}

static EffectWord *packet(int view, unsigned i, unsigned size, EffectCallback draw)
{
    assert(i < effectCount[view]);
    EffectWord *p = EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[i];
    assert(p[0].bits == size && p[1].bits == EFFECT_ADDRESS(draw));
    return p;
}

static void heat()
{
    TorchTask task = {};
    TorchCore core = {};
    core.phase[7] = 1;
    core.position[7] = {0, 0, 0.5f, 1};
    core.size[7] = 0.5f;
    core.alpha[7] = 55;
    for (int mode = 0; mode < 3; ++mode) {
        resetEffectQueue();
        gameFlags = mode ? SplitScreen : 0;
        online = mode == 2;
        drawTorchCore(&task, &core, 0);
        assert(effectCount[0] == 1 && effectCount[1] == !!mode);
        for (unsigned v = 0; v <= !!mode; ++v) {
            EffectWord *p = packet(v, 0, 45, drawCaptureQuad);
            assert(p[2].scalar == 0.5f && p[4].bits == 24);
            assert(p[21].scalar == -0.5f && p[24].bits == 0x37ffffff);
            assert(p[25].scalar == (mode == 1 ? 80 + 320*v : 160));
            assert(p[26].scalar == 240 && p[32].scalar == 360 && p[38].scalar == 120);
            assert(p[43].scalar == (mode == 1 ? 240 + 320*v : 480));
        }
    }
    online = gameFlags = 0;
    resetEffectQueue();
    core.size[7] = 3;
    drawTorchCore(&task, &core, 0);
    EffectWord *p = packet(0, 0, 45, drawCaptureQuad);
    assert(p[25].scalar == 0 && p[32].scalar == 480 && p[38].scalar == 0 && p[43].scalar == 640);
}

static void tasks()
{
    initTasks();
    initBodyLists();
    reserveFlameContacts(32);
    startFlameContacts();
    assert(!actorBodyCount);
    reserveFlameContacts(3);
    setupCandles(1, 0x37);
    auto candle = (CandleTask *)taskHead->next;
    setupFlames(0, 1, 0, 1, 0x115);
    auto torch = (TorchTask *)taskHead->next;
    setupFlames(1, 1, 3, 0, 0x74);
    auto lantern = (LanternTask *)taskHead->next;
    assert(!lantern->lightIds && torch->lightIds == flameLights[0] && flameContacts.count == 1);
    startFlameContacts();
    assert(actorBodyCount == 1 && taskCount == 6);
    auto body = (FlameContact *)actorBodies[0];
    assert(body->count == 3 && body->shape == 2 && body->damage == 5 && body->serial == 50000);
    for (int i = 0; i < 3; ++i)
        flameContacts.positions[i].x = 10 + i;
    body->count = -1;
    updateFlameContact(body);
    assert(!body->phase && body->shape == 2);
    body->count = 3;
    candles.positions[0] = flames[0].positions[0] = flames[1].positions[0] = {0, 0, 50, 1};
    torch->lightIds[0] = 4;
    projection.rows[0].x = projection.rows[1].y = projection.rows[2].z = 0.01f;
    firstProjection = secondProjection = projection;
    resetEffectQueue();
    runTasks(0);
    assert(body->position.x == 11 && body->phase && body->index == 1);
    assert(effectCount[0] == 13 && !effectCount[1]);
    assert(candle->glow->alpha == 15 && candle->glow->intensity == 6);
    assert(lantern->particles->position[15].z == 80 && lantern->glow->alpha == 20);
    assert(lights[4].color.x == 3 * 0.64f);
    Wind wind = {};
    wind.velocity.x = 5;
    stageWind = &wind;
    gameFlags = SplitScreen;
    resetEffectQueue();
    runTasks(0);
    assert(body->position.x == 12);
    assert(candle->fire->position[0].x == 1 && torch->fire->position[7].x == 5);
    assert(candle->fire->life[0] == 14 && candle->fire->alpha[0] == 120);
    assert(candle->smoke->alpha[7] == 50 && torch->smoke->alpha[7] == 30);
    for (int view = 0; view < 2; ++view) {
        assert(effectCount[view] == 61);
        EffectWord *glow = packet(view, 0, 46, drawTextureQuad<BlendOne>);
        assert(glow[3].bits == 6 && glow[25].bits == 0x15806c58);
        EffectWord *smoke = packet(view, 60, 46, drawTextureQuad<InverseSourceAlpha>);
        assert(smoke[25].bits == 0x323c4442 && smoke[26].scalar == 64.5f / 256);
    }
    resetEffectQueue();
    runTasks(1);
    assert(body->position.x == 12 && candle->fire->life[0] == 14 && effectCount[1] == 61);
    runTasks(0);
    assert(body->position.x == 10);
    body->count = 0;
    updateFlameContact(body);
    assert(!body->phase && !body->shape);
    stageSignals = EndStage;
    runTasks(0);
    runTasks(0);
    assert(!actorBodyCount && taskCount == 2);
    releaseBodyLists();
    stageWind = nullptr;
}

void checkStageLights();
void checkStageEffects();

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initView();
    firstViewMatrix = secondViewMatrix = firstProjection = secondProjection = identity;
    commands();
    heat();
    tasks();
    checkStageLights();
    checkStageEffects();
}
