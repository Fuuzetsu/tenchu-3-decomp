// Drive the allocator, tasks, collision registry and command queue together.
#include "block_pool.h"
#include "body_list.h"
#include "effect_render.h"
#include "flame_effects.h"
#include "mission_event.h"
#include "screen.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_resources.h"
#include "thunder.h"
#include "view.h"
#include "wind.h"
#include "test_view.h"

unsigned gameFlags, stageSignals, repeatButtons[2];
float captureWidth = 640, captureHeight = 480;
Wind *stageWind;
static int online;
int onlineSessionActive() { return online; }
void emptyTask(void *) {}
static float roll = 0.5f;
float randomUnit() { return roll; }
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

static ModelLighting stormSource;
static int sounds, backdrops;
static unsigned leftVolume, rightVolume;

ApiMatrix *apiIdentity(ApiMatrix *out)
{
    static_cast<Matrix4 &>(*out) = identity;
    return out;
}

ApiVector4 &ApiVector4::operator/=(float divisor)
{
    x /= divisor;
    y /= divisor;
    z /= divisor;
    w /= divisor;
    return *this;
}

template <> void drawSolidList<LineList, BlendOne>(int, unsigned) { assert(false); }

float terrainHeight(const Vec4 *position)
{
    assert(position == &stormSource.origin);
    return 100;
}

int playStereoEffect(unsigned short id, unsigned short left, unsigned short right, unsigned char source)
{
    assert(id == 3023 && !source);
    ++sounds;
    leftVolume = left;
    rightVolume = right;
    return 0;
}

void drawThunderBackdrop(Thunder *bolt)
{
    assert(bolt == activeThunder);
    ++backdrops;
}

static void storm()
{
    initTasks();
    resetEffectQueue();
    stageSignals = missionFlags = stageLayout = stageEventIndex = gameFlags = 0;
    currentStage = 2;
    stageViewMode = 1;
    primaryCamera->eye = {0, 0, 0, 1};
    firstViewMatrix = firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = 1.0f / 4096;
    stormSource.origin = {10, 20, 30, 1};
    assert(!thunderFlashActive());
    Thunder *bolt = createThunder(&stormSource);
    assert(bolt == activeThunder && bolt->priority == 55 && bolt->group == 17);
    runTasks(0);
    assert(bolt->parity == 1 && bolt->intensity == 10 && !effectCount[0]);
    bolt->intensity = 0;
    runTasks(0);
    assert(!bolt->parity && bolt->intensity == 1 && thunderFlashActive());
    assert(bolt->ground == 100 && bolt->soundDelay == 300 && sounds == 1);
    assert(leftVolume == 4095 && rightVolume == 2047);
    assert(effectCount[0] == 41 && !effectCount[1]);
    auto flash = packet(0, 0, 50, drawTextureQuad<BlendOne>);
    assert(flash[3].bits == 4 && flash[26].bits == 0x80ffffff);
    assert(flash[43].scalar == 640 && flash[44].scalar == 240 && flash[47].bits == 0xffffff);
    for (int i = 0; i < 40; ++i) {
        const Vec4 &v = bolt->points[i];
        assert(v.x == 2260 && v.z == 30 && v.y == -1450 + 24*i && v.w == 1);
        assert(bolt->alpha[i] == (40 - i) * 5);
        if (i == 39)
            break;
        auto p = packet(0, i + 1, 32, drawSolidList<LineList, BlendOne>);
        assert(p[2].scalar == 0 && p[31].bits == 1);
        assert(p[21].scalar == 320 + 320*v.x/4096 && p[22].scalar == 240 + 240*v.y/4096);
        assert(p[25].bits == (unsigned(bolt->alpha[i]) << 24 | 0xaaaa60));
        assert(p[30].bits == p[25].bits - 0x05000000);
    }
    auto glow = packet(0, 40, 50, drawTextureQuad<BlendOne>);
    assert(glow[2].scalar == 30 && glow[26].bits == 0x40ffffbb);
    assert(glow[27].scalar == 48.5f/256 && glow[28].scalar == 16.5f/256);
    resetEffectQueue();
    bolt->points[3].z = 50;
    stageViewMode = currentStage = 0;
    runTasks(1);
    assert(effectCount[0] == 41 && !bolt->parity && bolt->soundDelay == 300 && sounds == 1);
    assert(glow[2].scalar == 50 && glow[27].scalar == 64.5f/256);
    resetEffectQueue();
    primaryCamera->eye = {9000, 0, -2601, 1};
    bolt->soundDelay = 1;
    runTasks(0);
    assert(!effectCount[0] && sounds == 2 && leftVolume == 16383 && rightVolume == 16383);
    primaryCamera->eye.x = 8400;
    stageLayout = 2;
    stageEventIndex = 4;
    missionFlags = 1;
    runTasks(1);
    assert(!effectCount[0]);
    missionFlags = 0;
    bolt->intensity = 0;
    roll = 0.25f;
    runTasks(0);
    assert(!bolt->intensity && backdrops == 1 && bolt->soundDelay == 299);
    roll = 0.5f;
    bolt->intensity = 29;
    runTasks(0);
    runTasks(0);
    assert(bolt->intensity == 29 && !thunderFlashActive());
    resetEffectQueue();
    bolt->points[1].x = 10000;
    drawThunderSegment(bolt, 0);
    drawThunderSegment(bolt, 1);
    drawThunderGlow(bolt);
    assert(!effectCount[0]);
    stormSource.renderFlags = 0x400;
    runTasks(0);
    runTasks(0);
    assert(!activeThunder && taskCount == 2);
    stormSource.renderFlags = 0;
    createThunder(&stormSource);
    stageSignals = EndStage;
    runTasks(0);
    runTasks(0);
    assert(!activeThunder && taskCount == 2);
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
    storm();
}
