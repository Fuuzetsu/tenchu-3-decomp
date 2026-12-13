// Observe the packets submitted by the two HUD tasks. Keep the real
// request queue, screen sharing, bar animation and glyph placement.
#include "stage_hud.h"
#include "controller.h"
#include "screen.h"
#include "stealth_gauge.h"
#include <cassert>

static Actor player;
Actor *playerActors[2] = {&player};
int recordingFrame;
unsigned gameFlags;
PacketCursor *packetCursor;
static int visible = 1, connected, destroyed;
static int count, slot, slots[64];
static SpritePacket sprites[64];

int onlineSessionActive() { return 0; }
int isSessionHost() { return 0; }
int isSessionConnected() { return connected; }
int showStageOverlay() { return visible; }
void destroyTask(Task *) { ++destroyed; }
void prepareSprite(SpritePacket *, int n) { assert(n == 2); }
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *clearPacketTexture(PacketCursor *p) { slot = 0; return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int id) { slot = id; return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned mode) { assert(mode == 68); return p; }
PacketCursor *packetStatePair(PacketCursor *p, unsigned a, unsigned b)
{
    assert(a <= 1 && b == 1);
    return p;
}
PacketCursor *packetState(PacketCursor *p, unsigned mode) { assert(mode == 1); return p; }
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *sprite)
{
    assert(count < 64);
    slots[count] = slot;
    sprites[count++] = *sprite;
    return p;
}

static void box(int index, int x, int y, int w, int h)
{
    assert(index < count);
    const SpritePacket &sprite = sprites[index];
    assert(sprite.corners[0].x == 16 * x && sprite.corners[1].x == 16 * (x + w));
    assert(sprite.corners[0].y == 16 * y && sprite.corners[1].y == 16 * (y + h));
}

static void numbers()
{
    SpritePacket sprite = {};
    drawHealthNumber(&sprite, 0, 1, 7, 0);
    assert(count == 1 && sprites[0].uv[0].u == 7 * 0x130);
    box(0, 0x6c0 + 22, 0x791, 11, 6);
    drawHealthNumber(&sprite, 4, 0, 101, 1);
    assert(count == 4 && sprites[1].uv[0].u == 0xe0 && !sprites[2].uv[0].u);
    box(3, 0x6c4 + 22, 0x790, 11, 10);
    drawHealthNumber(&sprite, 0, 0, 23, 2);
    assert(count == 6 && sprites[5].uv[0].u == 3 * 0xe0);
    box(4, 0x6c0 + 14, 0x790, 14, 10);
    drawFundsNumber(&sprite, 0, 0, 0);
    assert(count == 7 && !sprites[6].uv[0].u);
    box(6, 0x6c0 + 42, 0x790, 14, 10);
    drawFundsNumber(&sprite, 0, 0, 1000);
    assert(count == 11 && sprites[7].uv[0].u == 0xe0 && !sprites[8].uv[0].u);
}

static void queueBar(int id, int screen = 0, float health = 50, float previous = 50, unsigned flags = 0)
{
    player.actorIndex = id;
    player.maxHealth = 100;
    player.health = health;
    player.previousHealth = previous;
    queueHealthDisplay(screen, &player, 1, flags);
}

static void animation(HealthDisplay &display)
{
    HealthEntry &entry = healthLists[0].entries[0];
    count = 0;
    queueBar(5, 0, 50, 80, 33);
    updateHealthDisplay(&display);
    assert(display.phase == 1 && !pendingHealth.count && count == 6);
    assert(entry.duration == 359 && entry.delay == 29 && entry.intensity == 255);
    assert(slots[0] == 1 && slots[3] == 1 && slots[4] == 3 && slots[5] == 3);
    assert(sprites[0].corners[0].z == 0xfffffe && sprites[0].flags == 0x158);
    box(0, 0x6dc, 0x7ae, 90, 5);
    box(1, 0x6dc, 0x7ae, 72, 5);
    box(2, 0x6dc, 0x7ae, 45, 5);
    box(3, 0x6ce, 0x7a6, 112, 16);
    assert(sprites[1].rgba == 0x80000000 && sprites[2].rgba == 0x8000f000);
    for (int frame = 2; frame <= 31; ++frame) {
        count = 0;
        updateHealthDisplay(&display);
        if (frame == 5) {
            assert(entry.intensity == 243 && sprites[1].rgba == 0x80f3fff3);
            redrawHealthDisplay(&display);
            assert(count == 12 && sprites[7].rgba == sprites[1].rgba);
            assert(entry.duration == 355 && entry.delay == 25 && entry.intensity == 243);
        }
        assert(entry.previous == (frame <= 30 ? 80 : 79));
    }
    assert(!entry.intensity && sprites[1].rgba == 0x8000ff00);
    entry.current = 90;
    entry.duration = 1;
    count = 0;
    redrawHealthDisplay(&display);
    assert(count == 5 && entry.previous == 90 && entry.duration == 1);
    assert(sprites[0].rgba == 0x10000000 && sprites[1].rgba == 0x1000f000);
    assert(sprites[2].rgba == 0x10808080 && sprites[4].rgba == 0x10808080);
    updateHealthDisplay(&display);
    assert(!entry.duration);
    updateHealthDisplay(&display);
    assert(!healthLists[0].count && count == 10);
}

static void screens(HealthDisplay &first)
{
    gameFlags = SplitScreen;
    HealthDisplay second = {};
    second.owner = first.owner;
    second.player = 1;
    for (int i = 1; i <= 6; ++i)
        queueBar(i);
    queueBar(7, 1, 1, 1);
    count = 0;
    updateHealthDisplay(&first);
    HealthList &left = healthLists[0], &right = healthLists[1];
    assert(pendingHealth.count == 7 && left.count == 5 && count == 25);
    for (int i = 0; i < 5; ++i) {
        assert(left.entries[i].actorIndex == 6 - i);
        box(5 * i, 0x6dc + (i % 2) * 123, 0x7be + 16 * (i / 2), 90, 5);
    }
    count = 0;
    updateHealthDisplay(&second);
    assert(!pendingHealth.count && right.count == 1 && right.entries[0].actorIndex == 7);
    box(1, 0x6dc + 320, 0x7be, 1, 5);
    queueBar(4, 1);
    visible = count = 0;
    updateHealthDisplay(&first);
    assert(pendingHealth.entries[0].player == 2 && left.entries[0].actorIndex == 4);
    assert(left.entries[0].duration == 360 && left.entries[1].duration == 359);
    assert(left.entries[3].actorIndex == 3 && left.entries[4].actorIndex == 2);
    visible = connected = 1;
    assert(!count);
    updateHealthDisplay(&second);
    assert(right.count == 2 && right.entries[0].actorIndex == 4 && !pendingHealth.count);
    box(0, 0x6dc, 0x7ae, 90, 5);
    box(5, 0x6dc + 123, 0x7ae, 90, 5);
    connected = gameFlags = 0;
}

static void funds(StageHud &owner)
{
    FundsDisplay money = {};
    money.owner = &owner;
    count = 0;
    player.collectedFunds = 91;
    updateFundsDisplay(&money);
    assert(money.amount == 91 && count == 3 && slots[0] == 3 && slots[2] == 3);
    assert(sprites[0].uv[0].u == 0xe00 && sprites[0].uv[1].v == 0x600);
    box(0, 0x788, 0x84c, 48, 24);
    player.collectedFunds = 98;
    gameFlags = GamePaused;
    updateFundsDisplay(&money);
    assert(money.amount == 91 && count == 6);
    gameFlags = 0;
    visible = 0;
    updateFundsDisplay(&money);
    assert(money.amount == 96 && count == 6);
    updateFundsDisplay(&money);
    assert(money.amount == 98);
    player.collectedFunds = 42;
    updateFundsDisplay(&money);
    assert(money.amount == 42);
    owner.closing = 1;
    updateFundsDisplay(&money);
    assert(destroyed == 1);
}

int main()
{
    StageHud hud = {};
    HealthDisplay display = {};
    display.owner = &hud;
    numbers();
    animation(display);
    screens(display);
    funds(hud);
    updateHealthDisplay(&display);
    assert(destroyed == 2);
}
