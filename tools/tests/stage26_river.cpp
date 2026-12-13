#include "effect_render.h"
#include "mission_event.h"
#include "screen.h"
#include "stage.h"
#include "stage26_river.h"
#include "view.h"
#include <cassert>

extern int effectRoll;
void drawTransformedQuads(int, unsigned) { assert(false); }

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
}

static Task *findTask(TaskCallback update, int index = 0)
{
    for (auto *task = taskHead; task; task = task->next)
        if (task->update == update && !index--)
            return task;
    return nullptr;
}

static const EffectWord *packet(unsigned i)
{
    assert(i < effectCount[0]);
    return EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[i];
}

static const EffectWord *layer(unsigned i, unsigned cells, float scroll)
{
    auto *p = packet(i);
    assert(p[1].bits == EFFECT_ADDRESS(drawTransformedQuads) && p[3].bits == 236);
    assert(p[31].scalar == -scroll && p[0].bits == 39 + cells * 24);
    assert(p[p[0].bits - 1].bits == cells);
    return p + 38;
}

static void checkFall()
{
    eventCut = 2;
    missionFlags = SceneRunning;
    createStage26FallWater();
    auto *water = (FallWater *)findTask(updateFallWater);
    assert(water && water->cut == 2 && water->grid.pointCount == 361 && water->grid.cellCount == 324);
    assert(water->grid.points[0].x == 5900 && water->grid.points[19].x == 5870);
    assert(water->grid.cells[10].uv[0].u == 24 * 16 && water->grid.cells[0].texture == 328);
    tick();
    assert(effectCount[0] == 2 && water->scroll == 0.0012f && water->fastScroll == 0.0024f);
    auto *quad = layer(0, 324, water->scroll);
    assert(quad[0].scalar == 5900 && quad[1].scalar == -14080 && quad[2].scalar == -6550);
    assert(quad[3].bits == 0x87b9b99b && quad[10].scalar == 28.0f / 256);
    assert(quad[18].scalar == 5870 && quad[23].scalar == 28.0f / 256);
    layer(1, 324, water->fastScroll);
    tick(1);
    assert(water->delay == 1);
    water->scroll = water->fastScroll = 1;
    tick();
    assert(water->scroll > 0 && water->scroll < 0.002f && water->intensity == 128);
    tick();
    assert(water->intensity == 129 && water->descending);
    eventCut = 3;
    tick();
    tick();
    assert(!effectCount[0] && taskCount == 2);
}

static void checkRiver()
{
    createStage26River();
    auto *river = (Stage26River *)findTask(updateStage26River);
    auto *edge = (RiverEdge *)findTask(updateRiverEdge);
    auto *lip = (RiverLip *)findTask(updateRiverLip);
    auto *mist = (FallSmoke *)findTask(updateFallSmoke);
    auto *first = (RiverSplash *)findTask(updateRiverSplash, 7);
    assert(taskCount == 15 && first && !findTask(updateRiverSplash, 8));
    const int sites[8][2] = {
        {8600, -10050}, {8529, -10140}, {8555, -10452}, {8612, -9810},
        {8672, -8371}, {8495, -7680}, {8421, -7581}, {8532, -7566}
    };
    for (int i = 0; i < 8; ++i) {
        auto *splash = (RiverSplash *)findTask(updateRiverSplash, 7 - i);
        assert(splash->origin.x == sites[i][0] && splash->origin.z == sites[i][1]);
        assert(splash->origin.y == -70 && splash->origin.w == 1);
    }
    assert(river->grid.pointCount == 207 && river->grid.cellCount == 176);
    assert(edge->grid.pointCount == 45 && edge->grid.cellCount == 32);
    assert(lip->grid.pointCount == 14 && lip->grid.cellCount == 6);
    assert(river->grid.points[9].x == 8285 && edge->grid.points[1].z == -7980);
    assert(lip->grid.points[1].z == -7580 && lip->grid.cells[5].uv[1].u == 254 * 16);
    missionFlags = SceneRunning;
    for (int i = 0; i < 5; ++i)
        tick();
    assert(!effectCount[0] && river->intensity == 90 && river->descending);
    assert(mist->foamLife[0] == 25 && !mist->life[0]);
    assert(first->life[0] == 19 && first->ringLife[0] == 19 && first->surface[0].z == -10048.5f);
    assert(first->position[0].y == -70.2f && first->drift[0] == 1.5f);
    tick();
    tick();
    assert(!effectCount[0] && mist->life[0] == 239 && mist->tile[0] == 2);
    assert(mist->position[0].x == 8650 && mist->position[0].z == -7250);

    missionFlags = 0;
    drawStage26River(river);
    drawRiverEdge(edge);
    drawRiverLip(lip);
    assert(effectCount[0] == 5);
    auto *main = layer(0, 176, river->scroll);
    assert(main[3].bits == 0x40808080 && main[24 * 175 + 15].bits == 0x00808080);
    layer(1, 176, river->fastScroll);
    auto *fringe = layer(2, 32, edge->scroll);
    assert(fringe[3].bits == 0xffffa0 && fringe[24 * 31 + 15].bits == 0x7bffffa0);
    layer(3, 32, edge->fastScroll);
    auto *strip = layer(4, 6, lip->scroll);
    assert(strip[3].bits == 0xfff5d2 && strip[15].bits == 0xfffff5d2);
    assert(strip[10].scalar == 85.0f / 256 && strip[17].scalar == 170.0f / 256);
    drawFallSmoke(mist);
    assert(effectCount[0] == 13 && packet(5)[3].bits == 6 && packet(5)[25].bits == 0x2fffc88c);
    assert(packet(5)[26].scalar == 64.5f / 256 && packet(6)[25].bits == 0x15808080);
    drawRiverSplash(first);
    assert(effectCount[0] == 15 && packet(13)[25].bits == 0x4c645a7d);
    assert(packet(14)[25].bits == 0x33645a7d && packet(14)[22].scalar == -53.75f);
    first->life[0] = 0;
    drawRiverSplash(first);
    assert(effectCount[0] == 15);

    resetEffectQueue();
    gameFlags = SplitScreen;
    drawRiverEdge(edge);
    assert(effectCount[0] == 4 && !effectCount[1]);
    firstProjection.rows[0].x = 1;
    drawRiverLip(lip);
    layer(4, 0, lip->scroll);
    stageSignals = EndStage;
    tick();
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
}

void checkStage26River()
{
    auto cut = eventCut;
    auto flags = gameFlags;
    auto mission = missionFlags;
    auto view = firstViewMatrix, projection = firstProjection;
    auto random = effectRoll;
    firstViewMatrix = firstProjection = identity;
    firstViewMatrix.rows[3].z = 12000;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00005f;
    effectRoll = -1;
    gameFlags = 0;
    checkFall();
    checkRiver();
    eventCut = cut;
    gameFlags = flags;
    missionFlags = mission;
    firstViewMatrix = view;
    firstProjection = projection;
    effectRoll = random;
}
