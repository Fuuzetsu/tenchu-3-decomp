// Observe the packets submitted by the HUD tasks. Keep the real
// request queue, screen sharing, bar animation and glyph placement.
#include "stage_hud.h"
#include "controller.h"
#include "screen.h"
#include "stealth_gauge.h"
#include "character.h"
#include "view.h"
#include "settings.h"
#include <cassert>
#include <cstring>

static Actor player;
Actor *playerActors[2] = {&player};
int recordingFrame;
unsigned gameFlags;
PacketCursor *packetCursor;
static int visible = 1, connected, host, destroyed;
static int count, slot, slots[64];
static SpritePacket sprites[64];

int onlineSessionActive() { return 0; }
int isSessionHost() { return host; }
int isSessionConnected() { return connected; }
int showStageOverlay() { return visible; }
void destroyTask(Task *) { ++destroyed; }
void prepareSprite(SpritePacket *, int n) { assert(n == 2); }
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *clearPacketTexture(PacketCursor *p) { slot = 0; return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int id) { slot = id; return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned mode) { assert(mode == 68 || mode == 72); return p; }
PacketCursor *packetStatePair(PacketCursor *p, unsigned a, unsigned b)
{
    assert(a <= 1 && b <= 1);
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

unsigned stageSignals;
unsigned char hideOverlay;
unsigned short playerStatus[2];
MissionStats missionStats[2];
float healthBeforeChange[2], healthAfterChange[2], nearestEnemyDistance[2];
int playerAlert[2];
char debugText[256];

static StageHud info;
static HudFrame frame;
static AlertDisplay alert;
static AlertSparks sparks;
static PlayerGauge gauge, trail;
static HealthDisplay enemies;
static FundsDisplay money;
static int bags, items, allocations;

template<class T>
static Task *allocate(T &task, unsigned bytes)
{
    assert(bytes == sizeof(task));
    task = {};
    ++allocations;
    return &task;
}
ProjectionSettings viewports[3];
unsigned short gameLanguage = English;
static int quads, sounds, vibrations;
static TexturedPacket polygons[64];
float randomUnit() { return 0.75f; }
int randomBelow(int limit) { return limit - 1; }
float wrapAngle(float angle) { return angle; }
void selectPacketLayer(int layer, int enable) { assert(layer == 1 && enable == 1); }
PacketCursor *passPacket(PacketCursor *p, unsigned value) { assert(value <= 2); return p; }
PacketCursor *submitTexturedQuad(PacketCursor *p, const TexturedPacket *packet)
{
    assert(quads < 64 && (slot == 1 || slot == 6) && packet->flags == 0x140);
    polygons[quads++] = *packet;
    return p;
}
int playEffect(unsigned short id, unsigned char source)
{
    assert(id == 13 && !source);
    return ++sounds;
}
void vibrate(int player, short small, short large, int frames)
{
    assert(!player && small == 120 && large == 120 && frames == 5);
    ++vibrations;
}
void setupLoadout(int index, int reset) { assert(index == info.player && !reset); ++bags; }
void startItemDisplay(int index, void *task) { assert(index == info.player && task == &info); ++items; }
Task *createTask(TaskCallback update, short priority, unsigned bytes, const char *name)
{
    if (update == updateStageHud)
        return allocate(info, bytes);
    if (update == drawHudFrame)
        return allocate(frame, bytes);
    if (update == updateAlertSparks) {
        assert(priority == 23000 && !std::strcmp(name, "Gfire"));
        return allocate(sparks, bytes);
    }
    if (update == updateAlertDisplay)
        return allocate(alert, bytes);
    if (update == updatePlayerGauge)
        return allocate(gauge, bytes);
    if (update == updateDamageTrail)
        return allocate(trail, bytes);
    if (update == updateHealthDisplay) {
        assert(priority == 32 + info.player && !std::strcmp(name, info.player ? "E_LF1" : "E_LF0"));
        return allocate(enemies, bytes);
    }
    assert(update == updateFundsDisplay && priority == 16);
    return allocate(money, bytes);
}

static void placement()
{
    visible = 1;
    connected = 0;
    count = gameFlags = 0;
    missionStats[0].character = Tesshu;
    hideOverlay = 1;
    healthAfterChange[0] = 90;
    startPlayerInfo(0);
    updateStageHud(&info);
    assert(!hideOverlay && allocations == 7 && bags == 1 && items == 1);
    assert(money.owner == &info && alert.owner == &info && enemies.owner == &info);
    assert(gauge.x == 92 && gauge.y == 193 && gauge.health == 90 && trail.health == 90);
    assert(frame.alternate == drawHudFrame && trail.alternate == redrawDamageTrail);
    frame.alternate(&frame);
    assert(count == 1 && slots[0] == 1);
    box(0, 0x6d0, 0x845, 174, 32);

    gameFlags = SplitScreen;
    missionStats[1].character = 100;
    startPlayerInfo(1);
    updateStageHud(&info);
    assert(allocations == 13 && bags == 2 && items == 1);
    assert(alert.x == 368 && gauge.x == 412 && trail.x == 2139);
    frame.alternate(&frame);
    box(1, 0x810, 0x845, 174, 32);

    connected = host = 1;
    startPlayerInfo(1);
    updateStageHud(&info);
    assert(alert.x == -2 && alert.y == 147 && gauge.x == 42 && gauge.y == 143);
    frame.alternate(&frame);
    drawPlayerGauge(&gauge);
    assert(count == 2);
    host = 0;
    startPlayerInfo(1);
    updateStageHud(&info);
    frame.alternate(&frame);
    assert(count == 3 && gauge.x == 92);
    connected = gameFlags = 0;
}

static void proximity()
{
    startPlayerInfo(0);
    nearestEnemyDistance[0] = 1000;
    playerAlert[0] = 1;
    updateStageHud(&info);
    assert(info.proximity == 50 && info.alertScale == 0.5f && info.alert == 1);
    assert(nearestEnemyDistance[0] == 100000 && !playerAlert[0]);
    count = 0;
    updatePlayerGauge(&gauge);
    assert(count == 5 && slots[0] == 1 && slots[4] == 3);
    box(0, 1820, 2129, 79, 8);
    nearestEnemyDistance[0] = 2000;
    playerAlert[0] = 1;
    updateStageHud(&info);
    assert(info.proximity == 1 && info.alertScale == 0.2f);
    nearestEnemyDistance[0] = 2001;
    playerAlert[0] = 8;
    updateStageHud(&info);
    assert(!info.alert && info.proximity == 2001);
}

static void alerts()
{
    viewports[0].scaleY = 0.5f;
    info.alertScale = 0.5f;
    info.alert = 1;
    updateAlertDisplay(&alert);
    assert(alert.size == 12 && alert.frames == 50 && quads == 4);
    assert(polygons[0].uv[0].u == 0xd08 && polygons[3].color[0].rgba == 0x32408040);
    assert(polygons[0].position[0].x == 16 * (0x6c0 + 48 - 12));
    int initial = allocations;
    quads = 0;
    info.alert = 2;
    updateAlertDisplay(&alert);
    assert(allocations == initial && alert.frames == 25 && quads == 5);
    assert(polygons[1].uv[0].u == 0xa08 && polygons[4].color[0].rgba == 0x64804080);
    info.alert = 4;
    updateAlertDisplay(&alert);
    assert(sounds == 1 && vibrations == 1);
    quads = 0;
    info.alert = 8;
    updateAlertDisplay(&alert);
    assert(alert.frames == 16 && quads == 2 && polygons[1].color[0].rgba == 0x80000040);
    assert(allocations == initial + 1 && sparks.source == &alert && sparks.owner == &info);
    quads = 0;
    updateAlertSparks(&sparks);
    assert(quads == 40 && sparks.remaining == 30 && sparks.dx[0] == 1.5f);
    assert(sparks.life[39] == 29 && polygons[39].color[0].rgba == 0xe8808080);
    assert(polygons[0].uv[0].v == 0x608 && polygons[0].uv[0].u == 0x608);
    connected = 1;
    quads = host = 0;
    drawAlertDisplay(&alert);
    drawAlertSparks(&sparks);
    assert(!quads);
    connected = 0;
    info.alert = 1;
    destroyed = 0;
    for (int i = 0; i < 30; ++i) {
        quads = 0;
        updateAlertSparks(&sparks);
    }
    assert(!sparks.remaining && !sparks.alpha[39] && !destroyed);
    updateAlertSparks(&sparks);
    assert(destroyed == 1);

    gameLanguage = Japanese;
    quads = 0;
    updateAlertDisplay(&alert);
    info.alert = 2;
    quads = 0;
    updateAlertDisplay(&alert);
    assert(allocations == initial + 2 && quads == 1);
    updateAlertSparks(&sparks);
    assert(sparks.dx[0] < 0.83f && sparks.dx[0] > 0.82f);
    assert(polygons[1].uv[0].v == 0xa08 && polygons[1].color[0].rgba == 0xe8763228);
    info.alert = 8;
    quads = 0;
    updateAlertDisplay(&alert);
    updateAlertSparks(&sparks);
    assert(allocations == initial + 2 && quads == 42 && sparks.life[0] == 28);
    assert(polygons[2].color[0].rgba == 0xe00a58e4);
    stageSignals = EndStage;
    updateAlertSparks(&sparks);
    updateAlertDisplay(&alert);
    assert(destroyed == 3);
    stageSignals = 0;
}

static void damage()
{
    count = 0;
    updateDamageTrail(&trail);
    healthBeforeChange[0] = 90;
    healthAfterChange[0] = 87;
    playerStatus[0] = 33;
    updateDamageTrail(&trail);
    assert(trail.phase == 2 && trail.frames == 30 && trail.sprite.rgba == 0x80000000);
    for (int i = 0; i < 30; ++i)
        updateDamageTrail(&trail);
    assert(!trail.frames && trail.health == 90 && trail.sprite.rgba == 0x8000ff00);
    updateDamageTrail(&trail);
    assert(trail.health == 89 && !trail.hidden);
    updateDamageTrail(&trail);
    updateDamageTrail(&trail);
    assert(trail.hidden && trail.health == 87 && trail.phase == 1 && playerStatus[0] == 1);
    count = 0;
    redrawDamageTrail(&trail);
    updatePlayerGauge(&gauge);
    assert(count == 3 && sprites[0].rgba == 0x8000f000);
    healthBeforeChange[0] = healthAfterChange[0] = 100;
    updatePlayerGauge(&gauge);
    assert(gauge.health == 88);
    healthBeforeChange[0] = 88;
    updatePlayerGauge(&gauge);
    assert(gauge.health == 100);
    healthAfterChange[0] = 0;
    updatePlayerGauge(&gauge);
    assert(gauge.hidden);
    destroyed = 0;
    stageSignals = EndStage;
    updateStageHud(&info);
    assert(info.closing && !destroyed);
    drawHudFrame(&frame);
    updateDamageTrail(&trail);
    updatePlayerGauge(&gauge);
    updateStageHud(&info);
    assert(destroyed == 4);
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
    placement();
    proximity();
    alerts();
    damage();
}
