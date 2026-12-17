#include "effect_render.h"
#include "block_pool.h"
#include "waterfall.h"
#include "mission_event.h"
#include "screen.h"
#include "stage.h"
#include "view.h"
#include <cassert>

extern int effectRoll;
extern float roll;

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
}

static void stop()
{
    stageSignals = EndStage;
    tick();
    tick();
    stageSignals = 0;
    assert(taskCount == 2);
}

static const EffectWord *packet(unsigned i)
{
    assert(i < effectCount[0]);
    return EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[i];
}

static int allocations()
{
    int count = 0;
    for (auto &entry : resourceEntries)
        count += entry.handle != nullptr;
    return count;
}

template <> void drawTextureMesh<TriangleFan, InverseSourceAlpha>(int, unsigned) { assert(false); }

static void checkPoolLayers()
{
    Vec4 center = {6000, 0, 500, 1};
    currentStage = 4;
    primaryCamera->eye = center;
    activeAreaMask = 0;
    auto *ripple = createPoolRipples(&center);
    auto *mist = createPoolMist(&center);
    auto *spray = createPoolSpray(&center);
    assert(ripple->areaMask == 2 && mist->areaMask == 2 && spray->areaMask == 2);
    tick();
    assert(!effectCount[0] && !ripple->phase[0] && !mist->phase[0] && !spray->phase[0]);
    activeAreaMask = 2;
    tick();
    assert(ripple->size[2] == 300 && ripple->corners[2][0].x == 5700);
    assert(mist->size[9] == 250 && mist->life[9] == 300 && mist->alpha[9] == 15);
    assert(spray->size[14] == 135 && spray->life[14] == 20 && spray->alpha[14] == 40);
    assert(effectCount[0] == 3 + 5 + 7);
    tick();
    assert(ripple->frame == 3 && mist->life[9] == 299 && mist->position[9].y == -1);
    assert(spray->life[14] == 19 && spray->size[14] == 139 && spray->alpha[14] == 38);
    assert(effectCount[0] == 3 + 5 + 8);
    tick(1);
    assert(mist->life[9] == 299 && effectCount[0] == 16);
    resetEffectQueue();
    renderPoolMist(mist);
    assert(effectCount[0] == 5 && packet(0)[25].bits == 0x03666678);
    renderPoolSpray(spray);
    assert(effectCount[0] == 13 && packet(5)[25].bits == 0x09666678);
    assert(packet(5)[22].scalar == 139 && packet(5)[26].scalar == 64.5f / 256);
    mist->size[0] = 513;
    spray->size[1] = 513;
    tick(1);
    assert(effectCount[0] == 15);
    primaryCamera->eye.x += 2500;
    tick();
    assert(effectCount[0] == 3 && mist->life[9] == 299 && ripple->frame == 6);
    primaryCamera->eye = center;
    mist->life[2] = 21;
    spray->life[2] = 1;
    tick();
    assert(mist->tile[2] == 3 && mist->alpha[2] == 14 && !spray->phase[2]);
    stop();
}

static void checkPool()
{
    currentStage = 4;
    Vec4 center = {6000, 0, 500, 1};
    auto *near = createPoolRings(&center);
    center.x += 1;
    auto *far = createPoolRings(&center);
    assert(near->areaMask == 2 && far->areaMask == 0x1000);
    primaryCamera->eye = center;
    activeAreaMask = 2;
    tick();
    assert(near->size[0] == 140 && !far->phase[0] && effectCount[0] == 12);
    assert(packet(0)[25].bits == 0x3c666678 && packet(0)[23].scalar == 5);
    activeAreaMask |= 0x1000;
    tick();
    assert(effectCount[0] == 24 && near->size[0] == 152 && near->alpha[0] == 58);
    primaryCamera->eye.x += 3000;
    tick();
    assert(!effectCount[0] && near->timer[0] == 29);
    stop();
}

static void checkStream(FallStream *stream)
{
    assert(stream->rows == 136 && stream->width[0] == 150 && stream->width[135] == 402);
    assert(stream->path[0].z == waterfallSource.z - 500 && stream->path[9].y == -44);
    assert(stream->path[10].y > -43 && stream->path[135].y > 14083);
    assert(stream->period == 17.5f && stream->wave[1] == 8.75f);
    assert(stream->spray.timer[99] == 99 && !stream->spray.timer[100]);
    // Two layers of 135 rows and four strips, followed by the spray.
    assert(packet(0)[22].scalar == 7396 && packet(0)[26].scalar == 0.078125f);
    assert(packet(1)[22].scalar == 7396 && packet(1)[26].scalar == 0.078125f);
    assert(packet(4)[22].scalar == 7321 && packet(4)[26].scalar == 0);
    assert(packet(540)[22].scalar == 7426 && packet(540)[25].bits == 0x40666678);
    assert(packet(1080)[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
}

static void checkFall()
{
    currentStage = 26;
    eventCut = 4;
    auto *fall = static_cast<Waterfall *>(createStage26Waterfall());
    assert(taskCount == 12 && fall == stage26Waterfall && fall->priority == 23010);
    auto *stream = static_cast<FallStream *>(fall->prev);
    assert(stream->update == updateFallStream);
    auto *ripples = static_cast<FallRipples *>(taskHead->next);
    auto *rings = static_cast<FallRings *>(ripples->next);
    primaryCamera->eye = fall->pool;
    tick();
    assert(effectCount[0] == 1080 + 99 + 450);
    assert(!rings->phase[0] && ripples->phase[0] && !ripples->frame);
    assert(fall->mist.timer[199] == 200 && fall->haze.timer[599] == 800 && fall->foam.timer[99] == 40);
    checkStream(stream);
    eventCut = 5;
    tick();
    assert(effectCount[0] == 60 + 1080 + 98 + 450);
    assert(rings->size[0] == 280 && rings->alpha[0] == 90 && ripples->frame == 3);
    assert(packet(0)[26].scalar == 66.5f / 256 && packet(3)[25].bits == 0x5a666678);
    assert(stream->scroll[0] == 248 && stream->scroll[1] == 252);
    assert(!stream->spray.phase[0] && stream->spray.timer[0] == 100);
    assert(stream->spray.alpha[50] == 25);
    assert(fall->mist.alpha[199] == 39 && fall->haze.alpha[599] == 49 && fall->foam.alpha[99] == 9);
    tick();
    assert(ripples->frame == 6 && ripples->tile[1] == 3);
    assert(rings->size[0] == 304 && rings->timer[0] == 29);

    resetEffectQueue();
    drawWaterfall(fall);
    assert(effectCount[0] == 450 && packet(0)[3].bits == 235);
    assert(packet(400)[3].bits == 6 && packet(400)[32].scalar == 223.5f / 256);
    eventCut = 2;
    resetEffectQueue();
    drawWaterfall(fall);
    assert(effectCount[0] == 150 + 50);
    eventCut = 9;
    fall->mist.position[0].z = -6501;
    fall->haze.position[0].z = -4199;
    fall->haze.position[2].y = 13699;
    fall->foam.position[0].y = 15081;
    resetEffectQueue();
    drawWaterfall(fall);
    assert(effectCount[0] == 49 + 148 + 49);
    stageSignals = EndStage;
    tick();
    assert(fall->ending && stage26Waterfall == fall && effectCount[0] < 201);
    tick();
    assert(!stage26Waterfall);
    tick();
    stageSignals = 0;
    assert(taskCount == 2);
}

void checkWaterfall()
{
    auto *savedCamera = primaryCamera;
    auto stage = currentStage;
    auto mask = activeAreaMask;
    auto cut = eventCut;
    auto flags = gameFlags;
    auto view = firstViewMatrix, projection = firstProjection;
    auto unit = roll;
    auto random = effectRoll;
    int allocated = allocations();
    Camera camera = {};
    primaryCamera = &camera;
    firstViewMatrix = firstProjection = identity;
    firstViewMatrix.rows[3].z = 12000;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00005f;
    roll = 0.5f;
    effectRoll = -1;
    gameFlags = 0;
    checkPool();
    checkPoolLayers();
    checkFall();
    assert(allocations() == allocated);
    primaryCamera = savedCamera;
    currentStage = stage;
    eventCut = cut;
    activeAreaMask = mask;
    gameFlags = flags;
    firstViewMatrix = view;
    firstProjection = projection;
    roll = unit;
    effectRoll = random;
}
