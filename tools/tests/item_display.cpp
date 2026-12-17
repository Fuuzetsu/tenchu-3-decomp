// Drive both ends of the item HUD from a single frame history. Only
// task scheduling, controller state, audio and graphics output are mocked.
#include "hud_frames.h"
#include "body_list.h"
#include "controller.h"
#include "draw_queue.h"
#include "screen.h"
#include "settings.h"
#include "test_view.h"
#include <cassert>
#include <cstring>

static Actor players[2];
static ActorType types[2];
CollisionBody *playerBodies[2] = {&players[0], &players[1]};
Actor *playerActors[2] = {&players[0], &players[1]};
unsigned repeatButtons[2], controlLocks, gameFlags, missionFlags, displayFlags;
unsigned short repeatInterval[2], releaseLanguage;
int viewPlaybackFrame, recordingFrame;
unsigned char hideOverlay;
short screenFadeAlpha;
DrawQueue::DrawQueue() {}
DrawQueue drawQueue;
PacketCursor *packetCursor;
static int online, host, visible = 1, suspended, destroyed, clicks;
static StageHud hud;
static ItemDisplay icons;
static ItemCursor cursor;
static TaskCallback stepIcons, stepCursor;

Task *createTask(TaskCallback step, short priority, unsigned bytes, const char *name)
{
    if (priority == 33) {
        assert(!std::strcmp(name, "SEL") && bytes == sizeof(icons));
        icons = {};
        stepIcons = step;
        return &icons;
    }
    assert(priority == 32 && !std::strcmp(name, "ITEM_CUR") && bytes == sizeof(cursor));
    cursor = {};
    stepCursor = step;
    return &cursor;
}
void destroyTask(Task *) { ++destroyed; }
int onlineSessionActive() { return online; }
int isSessionConnected() { return online; }
int isSessionHost() { return host; }
short gameplaySuspended() { return suspended; }
int showStageOverlay() { return visible; }
int playChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right)
{
    assert(id == 22 && channel == 1 && left == 0x3fff && right == 0x3fff);
    return ++clicks;
}

static int spriteCount, quadCount, banners, messages;
static TexturedPoint banner[4];
static SpritePacket sprites[32];
static TexturedPacket quad;
static int textX, textY;
static const char *text;
int drawColoredText(int x, int y, const char *s, int size, unsigned color)
{
    assert(size == 4 && color == 0x80808080);
    textX = x;
    textY = y;
    text = s;
    return ++messages;
}
void DrawQueue::screenSprite(const TexturedPoint *points)
{
    std::memcpy(banner, points, sizeof(banner));
    ++banners;
}
void prepareSprite(SpritePacket *, int n) { assert(n == 2); }
void prepareResultQuad(TexturedPacket *, int n) { assert(n == 4); }
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *clearPacketTexture(PacketCursor *p) { return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int id) { assert(id == 1 || id == 3); return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned mode) { assert(mode == 68); return p; }
PacketCursor *packetStatePair(PacketCursor *p, unsigned a, unsigned b) { assert(a <= 1 && b == 1); return p; }
PacketCursor *packetState(PacketCursor *p, unsigned mode) { assert(mode == 1); return p; }
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *sprite)
{
    assert(spriteCount < 32);
    sprites[spriteCount++] = *sprite;
    return p;
}
PacketCursor *submitTexturedQuad(PacketCursor *p, const TexturedPacket *packet)
{
    assert(packet->flags == 0x158);
    ++quadCount;
    quad = *packet;
    return p;
}

static Loadout &start(int player)
{
    hud = {};
    hud.player = player;
    players[player] = {};
    players[player].type = &types[player];
    repeatButtons[player] = repeatInterval[player] = clicks = 0;
    extraItems[player] = {};
    startItemDisplay(player, &hud);
    assert(hud.bag == &players[player].bag && icons.owner == &hud && cursor.owner == &hud);
    Loadout &bag = *hud.bag;
    bag.size = 3;
    bag.slots[0] = {0, 1, {16}};
    bag.slots[1] = {3, 2, {16}};
    bag.slots[2] = {4, 1, {16}};
    bag.previous = -1;
    loadouts[player].quickItem = 3;
    return bag;
}

static void step(unsigned repeat = 0)
{
    spriteCount = quadCount = banners = messages = 0;
    repeatButtons[hud.player] = repeat;
    stepIcons(&icons);
    stepCursor(&cursor);
}

static void selection()
{
    Loadout &bag = start(0);
    assert(stepIcons == updateItemDisplay && stepCursor == updateItemCursor);
    assert(icons.x == 592 && icons.y == 196 && cursor.origin == 592);
    step();
    assert(icons.bag == &bag && repeatInterval[0] == 15);
    assert(spriteCount == 5 && quadCount == 1 && bag.slots[0].radius == 18);
    assert(sprites[0].corners[0].x == 16 * (0x6c0 + 592 - 18));
    assert(quad.position[0].x == 16 * (0x6c0 + 592 - 28));
    assert(quad.position[0].y == 16 * (0x790 + 196 - 5));
    assert(cursor.angle == 10 && !clicks);
    step(Left);
    assert(bag.selected == 1 && clicks == 1 && cursor.x == 584 && hud.cursorMoving);
    players[0].buttons = BlackButton;
    for (int i = 0; i < 5; ++i)
        step();
    assert(bag.selected == 1 && cursor.x == 552 && !hud.cursorMoving && icons.inputDelay);
    assert(bag.slots[0].radius == 16 && bag.slots[1].radius == 24);
    players[0].pressedButtons = BlackButton;
    step();
    assert(bag.selected == 2 && clicks == 2 && !icons.inputDelay);
    players[0].pressedButtons = players[0].buttons = 0;
    step(Left);
    assert(!bag.selected && cursor.x == 592);
    step(Right);
    assert(bag.selected == 2 && cursor.x == 512);
    step(Down);
    assert(bag.selected == 1 && cursor.x == 552 && bag.previous == -1);
    step(Up);
    assert(!bag.selected && cursor.x == 592);
    controlLocks = 1;
    step(Left);
    assert(!bag.selected && spriteCount == 5);
    controlLocks = 0;
    hideOverlay = 1;
    step(Left);
    assert(!bag.selected && !spriteCount);
    hideOverlay = 0;
    visible = 0;
    step();
    assert(!quadCount);
    visible = 1;
    icons.alternate(&icons);
    cursor.alternate(&cursor);
    assert(spriteCount == 10 && quadCount == 1);
}

static void consume()
{
    Loadout &bag = start(0);
    step(Right);
    assert(bag.selected == 2);
    // Unlocking the door queues the key. A second use must not reach
    // the stage callback while the icon is still shrinking.
    bag.slots[2].item = 49;
    bag.stageAction = [](int id) { assert(id == 49); return 1; };
    assert(useSelectedItem(0, &bag) == -1 && bag.deferredUse == (0x40 | 49));
    bag.stageAction = [](int) { assert(false); return -1; };
    assert(useSelectedItem(0, &bag) == -1);
    for (int i = 0; i < 12; ++i) {
        step();
        assert(bag.size == 3 && (bag.deferredUse & 0x80) && icons.shrinkingItem == 49);
        assert(useSelectedItem(0, &bag) == -1);
        assert(bag.slots[2].radius == 24 - 2 * i && icons.shrink == 22 - 2 * i);
    }
    step();
    assert(bag.size == 2 && bag.previous == 2 && bag.selected == -1 && !quadCount);
    assert(icons.shrinkingItem == -1 && bag.deferredUse == 49);
    step(Left);
    assert(bag.selected == 1 && bag.lastCursor == 1 && bag.previous == -1 && quadCount);
    bag.size = 8;
    for (int i = 0; i < 8; ++i)
        bag.slots[i] = {(short)(i + 1), 1, {16}};
    bag.slots[7].item = 0;  // Spare slot aliases pickupTimer.
    bag.selected = bag.lastCursor = 6;
    step(Left);
    assert(bag.cursor == 1 && bag.lastCursor == 6 && bag.selected == 7 && spriteCount == 13);
    step(Left);
    assert(bag.cursor == 2 && bag.selected == 0 && sprites[0].uv[0].u == itemRegions[3].left);
    step(Right);
    assert(bag.selected == 7 && bag.lastCursor == 5);
}

static void pickups()
{
    gameFlags = SplitScreen | Timing50Hz;
    Loadout &bag = start(0);
    assert(icons.x == 288 && icons.y == 26 && cursor.origin == 288);
    bag.pickupTimer = 2;
    step();
    assert(bag.pickupTimer == 1 && banners == 1 && banner[0].x == 34 && banner[0].y == 88);
    assert(banner[3].x == 290 && banner[3].y == 120 && cursor.angle == 12);
    releaseLanguage = German;
    bag.pickupStatus = 1;
    step();
    assert(!bag.pickupTimer && messages == 1 && textX == 19 && textY == 24);
    assert(!std::strcmp(text, "Sprengsatz-Schachtel"));
    Loadout &right = start(1);
    assert(icons.x == 592 && icons.y == 26);
    right.pickupTimer = 2;
    right.pickupStatus = 1;
    step();
    assert(textX == 339 && textY == 24);
    releaseLanguage = Japanese;
    step();
    assert(!messages && !banners && spriteCount == 6 && sprites[0].uv[0].v == 0xa00);
    setExtraItem(1, 5);
    for (int i = 0; i < 33; ++i) {
        step();
        assert(spriteCount == (i / 3 % 2 == 0 ? 6 : 5));
        if (spriteCount == 6) {
            assert(sprites[5].uv[0].u == itemRegions[5].left);
            assert(sprites[5].corners[0].y == (0x790 + 26 + 20 - 8) * 16);
        }
    }
    assert(!extraItems[1].size);
    gameFlags = 0;
}

static void replay()
{
    online = host = 1;
    Loadout &source = start(1);
    recordingFrame = 19;
    source.pickupTimer = 3;
    setExtraItem(1, 8);
    step(Left);
    assert(!clicks && !spriteCount && !quadCount);
    assert(loadoutFrames[19].selected == 1 && loadoutFrames[19].cursor == 0x11);
    assert((unsigned char)loadoutFrames[19].extra == 0x88);
    host = 0;
    Loadout &dest = start(1);
    dest.size = 0;
    assert(stepIcons == replayItemDisplay && stepCursor == replayItemCursor);
    assert(icons.alternate == replayItemDisplay && cursor.alternate == replayItemCursor);
    viewPlaybackFrame = 19;
    for (int i = 1; i <= 5; ++i) {
        step(Right);
        assert(dest.selected == 1 && dest.size == 3 && dest.slots[1].count == 2);
        assert(cursor.x == 592 - 8 * i && clicks == 1 && quadCount == 1);
        assert(banners == 1 && banner[0].x == 359 && banner[0].z == 1);
        assert(spriteCount == 6 && sprites[5].uv[0].u == itemRegions[8].left);
    }
    assert(!hud.cursorMoving);
    hud.closing = 1;
    step();
    assert(destroyed == 2 && !quadCount && !spriteCount);
    start(0);
    step();
    assert(!spriteCount && !quadCount && !banners);
    online = 0;
}

static void characterTiles()
{
    Loadout &bag = start(0);
    bag.slots[0].item = 34;
    step();
    assert(sprites[0].uv[0].v == itemRegions[34].top);
    for (int i = 0; i < 20; ++i) {
        types[0].character = 86 + i;
        step();
        const HudRegion &tile = itemRegions[versusItemTiles[i]];
        assert(sprites[0].uv[0].u == tile.left && sprites[0].uv[1].v == tile.bottom);
    }
}

int main()
{
    initView();
    selection();
    consume();
    pickups();
    replay();
    characterTiles();
}
