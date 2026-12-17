#include "mini_map.h"
#include "controller.h"
#include "item_manager.h"
#include "packet_api.h"
#include "session_frames.h"
#include "view.h"
#include <cassert>
#include <cstring>

static Actor actors[2];
Actor *playerActors[2] = {&actors[0], &actors[1]};
short currentStage;
unsigned short stageLayout;
unsigned missionFlags, stageSignals, pressedButtons[2];
int freezeTasks;
SessionMarkers sessionMarkers;
ProjectionSettings viewports[3];
static ItemManager items;
ItemManager *itemManager = &items;
static MiniMap maps[2];
static int created, destroyed, checkpoints, connected, host;
static int packets, slot, textures[96];
static TexturedPacket quads[96];
PacketCursor *packetCursor;

int isSessionHost() { return host; }
int isSessionConnected() { return connected; }
int onlineSessionActive() { return connected; }
short gameplaySuspended() { return 0; }
unsigned short getGameMode() { return InMission; }
void requestCheckpoint() { ++checkpoints; }
void destroyTask(Task *) { ++destroyed; }
Task *createTask(TaskCallback update, short priority, unsigned size, const char *name)
{
    assert(update == updateMiniMap && priority == 24000 && size == sizeof(MiniMap));
    assert(!std::strcmp(name, "mnMap") && created < 2);
    MiniMap &map = maps[created++];
    map = {};
    return &map;
}

void selectPacketLayer(int layer, int enable) { assert(layer >= 1 && layer <= 5 && enable == (layer == 1)); }
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *clearPacketTexture(PacketCursor *p) { return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int id) { slot = id; return p; }
PacketCursor *passPacket(PacketCursor *p, unsigned view) { assert(view < 3); return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned mode) { assert(mode == 68); return p; }
PacketCursor *packetStatePair(PacketCursor *p, unsigned a, unsigned b) { assert(a && !b); return p; }
PacketCursor *packetState(PacketCursor *p, unsigned mode) { assert(mode < 2); return p; }
PacketCursor *submitTexturedQuad(PacketCursor *p, const TexturedPacket *quad)
{
    assert(quad->flags == 0x140 && packets < 96);
    textures[packets] = slot;
    quads[packets++] = *quad;
    return p;
}

static MiniMap *start(short stage)
{
    currentStage = stage;
    packets = created = destroyed = checkpoints = 0;
    stageSignals = missionFlags = stageLayout = stageEventIndex = 0;
    pressedButtons[0] = pressedButtons[1] = 0;
    return startMiniMaps();
}

static void regions()
{
    Vec4 point = {1000, 0, -8100};
    currentStage = 0;
    assert(mapArea(&point) == 1);
    point.z = -4600;
    assert(mapArea(&point) == 3);
    currentStage = 2;
    point.y = -695;
    assert(mapArea(&point) == 3);
    ++point.y;
    assert(mapArea(&point) == 2);
    actors[0].lighting.renderFlags = 0x80000000;
    point.y = -94;
    assert(mapArea(&point) == 1);
    actors[0].usingCamouflage = 1;
    assert(mapArea(&point) == 2);
    actors[0].usingCamouflage = actors[0].lighting.renderFlags = 0;
    currentStage = 3;
    point = {5310, -1400, -4000};
    assert(mapArea(&point) == 2);
    point.x = 5309;
    assert(mapArea(&point) == 1);
    point = {16000, -1000, -4000};
    assert(mapArea(&point) == 9);
    currentStage = 7;
    point.y = -1240;
    assert(mapArea(&point) == 2);
    point.y = -2940;
    assert(mapArea(&point) == 3);
    point.y = -5490;
    assert(mapArea(&point) == 4);
}

static void coordinates()
{
    int x, y;
    Vec4 corner = {73, 0, -11955};
    currentStage = 0;
    assert(mapCoordinates(&x, &y, 1, &corner, 0) && x == 43 * 20 && y == 199 * 10);
    assert(mapCoordinates(&x, &y, 1, &corner, 1) && x == 43 * 16 && y == 199 * 8);
    connected = 1;
    assert(mapCoordinates(&x, &y, 1, &corner, 1) && x == 43 * 20 && y == 199 * 10);
    connected = 0;
    currentStage = 26;
    assert(!mapCoordinates(&x, &y, 1, &corner, 0));
    currentStage = 3;
    corner = {15063, 0, -5284};
    assert(mapCoordinates(&x, &y, 6, &corner, 0) && x == 71 * 20 && y == 199 * 10);
    assert(mapCoordinates(&x, &y, 13, &corner, 0) && x != 71 * 20);
}

static void step(MiniMap *map, unsigned buttons = 0)
{
    pressedButtons[0] = buttons;
    packets = 0;
    updateMiniMap(map);
}

static void animation()
{
    actors[0].stagePosition = {1000, 0, -8100};
    MiniMap *map = start(0);
    assert(map == maps && created == 1 && map->alternate == drawMiniMap);
    step(map, Back);
    assert(map->open && map->phase == 1 && !packets);
    for (int i = 1; i <= 10; ++i) {
        step(map);
        assert(map->slide == i && textures[0] == 25 && textures[1] == 26);
        assert(quads[0].position[0].x == 0x8000 - i * 256);
        assert(quads[0].position[1].x == 0x8000 + i * 256);
        assert(packets == (i == 10 ? 5 : 2));
    }
    assert(map->phase == 2 && map->pulse == 60);
    assert(quads[1].uv[0].u == 8 && quads[1].uv[3].u == 8 + 79 * 16);
    assert(quads[2].color[0].rgba == 0x80000000 && quads[3].color[0].rgba == 0x800000bc);
    assert(quads[3].position[0].x == quads[2].position[0].x - 32 && textures[4] == 2);
    actors[0].stagePosition.z = -4600;
    step(map);
    assert(map->area == 3 && checkpoints == 1 && map->pulse == 59);
    step(map, Back);
    assert(!map->open && map->phase == 3 && checkpoints == 1);
    for (int i = 0; i < 10; ++i)
        step(map);
    assert(!map->slide && !map->phase && !packets);
    stageSignals = EndStage;
    step(map);
    assert(destroyed == 1);
    actors[0].stagePosition = {5309, -1400, -4000};
    map = start(3);
    actors[0].stagePosition.x = 5310;
    map->slide = 10;
    step(map);
    assert(map->area == 2 && !checkpoints && textures[1] == 26);
    assert(quads[1].color[0].rgba == 0x30303030 && quads[3].color[0].rgba == 0x80808080);
    actors[0].stagePosition = {16000, -1000, -4000};
    step(map);
    assert(map->area == 9 && textures[1] == 27);
    missionFlags = 1;
    step(map, Back);
    assert(!map->slide && !map->phase);
}

static void objectives()
{
    MiniMap *map = start(0);
    map->slide = 10;
    stageLayout = 2;
    drawMapObjective(map);
    assert(packets == 1 && quads[0].position[0].x == 0x7600 + 198 * 20 - 192);
    stageEventIndex = 1;
    drawMapObjective(map);
    assert(packets == 2 && quads[1].position[0].x == 0x7600 + 63 * 20 - 192);
    map = start(28);
    drawMapObjective(map);
    assert(!packets);
    for (stageEventIndex = 1; stageEventIndex <= 3; ++stageEventIndex) {
        drawMapObjective(map);
        assert(packets == stageEventIndex);
    }
    drawMapObjective(map);
    assert(packets == 3);
}

static void markers()
{
    actors[0].stagePosition = actors[1].stagePosition = {3000, 0, -2100};
    MiniMap *right = start(20);
    assert(right == &maps[1] && right->layout == 10 && right->viewport == 2);
    right->slide = 10;
    right->phase = 2;
    WorldItem &first = items.slots[0], &second = items.slots[1];
    first.flags = second.flags = ActiveItem;
    first.category = ItemCodeBase + 13;
    first.lighting.lightScale = {50, 40, 30};
    second.category = ItemCodeBase + 49;
    first.lighting.position = {100, 0, -3150};
    second.lighting.position = {5900, 0, -1050};
    items.last = &second;
    second.prev = &first;
    step(right);
    assert(right->markers[0] == &second && right->markers[1] == &first && !right->markers[2]);
    assert(packets == 7 && quads[0].position[0].x == 0x8200);
    assert(quads[2].color[0].rgba == 0x80bb0000);
    assert(quads[5].uv[0].v == 0x408 && quads[6].uv[0].v == 0x608);
    assert(quads[6].color[0].rgba == 0x9e3c5064);
    actors[0].stateFlags = 0x800;
    step(right);
    assert(packets == 5);
    actors[0].stateFlags = 0;

    connected = host = 1;
    step(right);
    assert(!packets && sessionMarkers.count == 2);
    assert(sessionMarkers.points[0].x == 211 * 20 && sessionMarkers.points[0].y == 89 * 10);
    assert(sessionMarkers.points[1].x == 47 * 20 && sessionMarkers.points[1].y == 148 * 10);
    items.last = 0;
    host = 0;
    step(&maps[0]);
    assert(!packets);
    step(right);
    assert(packets == 7 && !right->markers[0]);
    assert(quads[5].position[0].x == 0x7600 + 211 * 20 - 128);
    assert(quads[6].position[0].x == 0x7600 + 47 * 20 - 128 && quads[6].uv[0].v == 0x408);
    step(right, Back);
    assert(right->phase == 3);
}

int main()
{
    for (ProjectionSettings &view : viewports)
        view.scaleY = 0.5f;
    regions();
    coordinates();
    assert(!start(19));
    assert(start(29) == &maps[0] && maps[0].layout == 19);
    assert(start(25) == &maps[1] && maps[1].layout == 15);
    animation();
    objectives();
    markers();
}
