#include "draw_queue.h"
#include "effect_render.h"
#include "results.h"
#include "audio.h"
#include "block_pool.h"
#include "controller.h"
#include "fade.h"
#include "input.h"
#include "multiplayer_menu.h"
#include "packet_api.h"
#include "portrait_flame.h"
#include "save.h"
#include "session_packet.h"
#include "texture_cache.h"
#include "view.h"
#include "wind.h"
#include "test_view.h"
#include <cassert>
#include <cstring>

int sessionClosing, holdFade;
int sessionHost, sessionConnected, onlineEnabled, playerFramesReady, sessionExit;
unsigned hostAddress = 1, guestAddress = 2;
short currentStage;
static Camera camera;
Camera *primaryCamera = &camera;
static SpritePacket output;
SpritePacket *spriteBuffer = &output;
PacketCursor *packetCursor;
DrawQueue drawQueue;
DrawQueue::DrawQueue() {}
unsigned stageSignals;
float captureWidth = 1280, captureHeight = 480;
static int texture, loads, draws, flameDraws, lastPacketBlend, randomCalls;
static bool testParticle;
float randomUnit() { ++randomCalls; return .5f; }
int randomBelow(int n) { return n / 2; }
void effectProjection(int index, Matrix4 *m) { assert(!index); *m = projection; }
void effectView(int index, Matrix4 *m) { assert(!index); *m = identity; }
void setSessionExit(int value) { sessionExit = value; }

void DrawQueue::screenSprite(const TexturedPoint *points)
{
    if (texture == ErrorTexture)
        return;
    assert(texture == 6);
    int index = flameDraws++ % 90;
    assert(lastPacketBlend == (index < 45 ? 68 : 72));
    unsigned tint = index % 3 ? 0x753f19 : 0x7f3f1f;
    for (int i = 0; i < 4; ++i) {
        assert((points[i].color & 0xffffff) == tint);
        assert(points[i].z == 0xffc00 / 150994944.0f);
        assert(points[i].v == (i < 2 ? 160.5f : 191.5f) / 256);
        if (testParticle) {
            assert((points[i].color >> 24) == 120);
            assert(points[i].u == ((i & 1) ? 95.5f : 64.5f) / 256);
            assert(points[i].x == 320 * (1 + (i == 0 ? -8 : i == 3 ? 8 : 0)));
        }
    }
}
static bool musicReady;

TextureCache textureCache;
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
int TextureCache::loadGroup(const char *name, int mode)
{
    static const char *names[] = {"multi_back_E.con", "multi_chara_E.con", "multi_mission_E.con"};
    assert(mode == -1 && loads < 3 && !strcmp(name, names[loads]));
    ++loads;
    return 1;
}
int playMusic(unsigned short track) { assert(track == 10); return musicReady; }
void finishFade(FadeMode mode) { assert(mode == ToBlack || mode == FromBlack); }
void prepareSprite(SpritePacket *, int corners) { assert(corners == 2); }
void uploadResultPage(void *, int mode) { assert(mode == 0); }
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned mode) { assert(mode == 68 || mode == 72); lastPacketBlend = mode; return p; }
PacketCursor *clearPacketTexture(PacketCursor *p) { texture = -1; return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int slot) { texture = slot; return p; }
PacketCursor *packetState(PacketCursor *p, unsigned mode) { assert(mode <= 1); return p; }
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *sprite)
{
    assert(texture == sprite->texture);
    ++draws;
    return p;
}

static int wisps;
static unsigned lastSmoke;
static bool drawingSmoke;
PacketCursor *packetStatePair(PacketCursor *p, unsigned first, unsigned second)
{
    assert(first == 1 && second == drawingSmoke);
    drawingSmoke = !second;
    return p;
}
PacketCursor *submitTexturedQuad(PacketCursor *p, const TexturedPacket *packet)
{
    assert(drawingSmoke && texture == 6 && lastPacketBlend == 72);
    assert(packet->flags == (EnableBlend | FixedUV));
    for (int i = 0; i < 4; ++i) {
        assert(packet->position[i].z == 0xff200);
        assert(packet->uv[i].u == (i & 1 ? 95 : 64) * 16 + 8);
        assert(packet->uv[i].v == (i < 2 ? 32 : 63) * 16 + 8);
    }
    ++wisps;
    lastSmoke = packet->color[0].rgba;
    return p;
}

static void checkSmoke()
{
    MenuSmoke *smoke = startMenuSmoke(0xff200);
    randomCalls = wisps = 0;
    runTasks(0);
    assert(randomCalls == 700 && wisps == 50 && lastSmoke == 0x3e6478 && !drawingSmoke);
    assert(smoke->active[99] && smoke->x[0] == 320 && smoke->y[0] == 274 && smoke->size[0] == 200);
    smoke->dark = 1;
    smoke->x[0] = -50;
    smoke->x[1] = 690;
    smoke->y[2] = 499;
    smoke->y[3] = -50;
    for (int i = 0; i < 3; ++i)
        runTasks(0);
    assert(wisps == 50 + 47 + 50 + 50 && lastSmoke == 0x010c0c0d);
    assert(smoke->alpha[0] == 3 && smoke->alpha[1] == 1 && smoke->alpha[2] == 1 && smoke->alpha[3] == 1);
    runTasks(1);
    assert(!drawingSmoke && smoke->alpha[0] == 3);
    for (int i = 3; i < 60; ++i)
        runTasks(0);
    assert(smoke->active[0] && !smoke->alpha[0]);
    runTasks(0);
    assert(!smoke->active[0]);
    stopMenuSmoke(smoke);
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
}

static int previews, confirmations, releases, effects;
static bool allowFade, fadeDone;
static int fadeFrames;
static FadeMode fade;
static int finalChoices;
static ChoiceMessage lastChoice;
static PreviewMessage lastPreview;
static ConfirmationMessage lastConfirmation;

SessionAddress::SessionAddress(const unsigned &ip, unsigned short number) { address = ip; port = number; }
SessionAddress *SessionAddress::get() { return this; }

int sendSessionPacket(SessionPacket *packet, SessionAddress *to)
{
    switch (packet->kind()) {
    case MenuChoice:
        if (!to) {
            memcpy(&lastChoice, packet->data(), sizeof(lastChoice));
            ++finalChoices;
        }
        break;
    case MenuPreview:
        assert(to && to->address == guestAddress && to->port == 1000);
        memcpy(&lastPreview, packet->data(), sizeof(lastPreview));
        ++previews;
        break;
    case MenuConfirmation:
        assert(!to);
        memcpy(&lastConfirmation, packet->data(), sizeof(lastConfirmation));
        ++confirmations;
        break;
    default:
        assert(false);
    }
    return 1;
}

int sessionExitRequested() { return sessionExit; }
void TextureCache::releaseGroup(const char *name)
{
    const char *names[] = {"multi_back_E.con", "multi_chara_E.con", "multi_mission_E.con"};
    assert(releases < 3 && !strcmp(name, names[releases]));
    ++releases;
}
int musicState() { return MusicPlaying; }
int fadeMusic(unsigned short rate) { assert(rate == 550); return allowFade; }
int playChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right)
{
    assert(id == 20 || id == 38 || id == 39 || id == 52);
    assert(channel == (id == 39 ? 2 : 1) && left == 0x3fff && right == 0x3fff);
    ++effects;
    return 1;
}
void startFade(int frames, FadeMode mode) { fadeFrames = frames; fade = mode; }
int fadeComplete() { return fadeDone; }

static void checkSetup(unsigned mode)
{
    unsigned result = mode;
    loads = draws = checkBothPads = 0;
    gameFlags = 0x5800000;
    musicReady = false;
    padDialogOpen = 1;
    MultiplayerMenu *menu = openMultiplayerMenu(&result);
    assert(result == 0 && menu->result == &result && menu->versus == mode);
    runTasks(0);
    assert(menu->phase == 3 && !padDialogOpen && loads == 3 && checkBothPads);
    assert(gameFlags == 0x1800000 && !draws && camera.focalLength == 800);
    assert(camera.eye.w == 1 && camera.target.w == 1 && camera.eye.z < camera.target.z);
    musicReady = true;
    runTasks(0);
    assert(loads == 3 && draws == 1 && texture == 6 && menu->smoke->depth == 0xff200 && !gameFlags);
    assert(!menu->phase && menu->update == (mode ? selectVersusRoster : selectCoopRoster));

    FallingPanel *panel = (FallingPanel *)createTask(dropRosterPanel, 24000, sizeof(FallingPanel), "Panel");
    panel->menu = menu;
    panel->phase = 0;
    panel->delay = 1;
    panel->speed = 20;
    buildSprite(&panel->sprite, &versusArt[1]);
    int top = panel->sprite.corners[0].y;
    int height = panel->sprite.height;
    dropRosterPanel(panel);
    assert(panel->phase == 0 && !panel->delay);
    dropRosterPanel(panel);
    assert(panel->phase == 1 && panel->sprite.corners[0].y == top);
    dropRosterPanel(panel);
    assert(output.corners[0].y == top + 160 && output.height == height - 24);
    assert(output.corners[1].y == top + 160 + height && texture == 82);
    while (panel->taskFlags & TaskActive) {
        assert(draws < 64);
        dropRosterPanel(panel);
    }
    assert(!output.height && output.corners[0].y > 2192 * 16);
    result = 2;
    destroyTask(stageWind);
    stageWind = 0;
    stopMenuSmoke(menu->smoke);
    destroyTask(menu);
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
}

static unsigned result;
static MultiplayerMenu *openStages(int versus, int online, int host)
{
    sessionConnected = onlineEnabled = online;
    sessionHost = host;
    result = previews = confirmations = releases = effects = 0;
    sessionExit = inputCodes = queuedSignals = 0;
    remoteSignals = online ? 56 : 0;
    sessionFrame = 5;
    musicReady = true;
    allowFade = fadeDone = false;
    currentStage = -1;
    gameFlags = 0;
    menuButtons[0] = menuButtons[1] = pressedButtons[0] = pressedButtons[1] = 0;
    for (int i = 0; i < 6; ++i) {
        progress.extra[i].rank[0] = i == 1 || i == 4 ? -1 : 0;
        sessionStageRanks[i] = i == 2 || i == 4 ? -1 : 0;
    }
    MultiplayerMenu *menu = openMultiplayerMenu(&result);
    menu->smoke = startMenuSmoke(0xff200);
    menu->versus = versus;
    menu->update = selectMultiplayerStage;
    checkBothPads = 1;
    for (int t = 0; t < 10; ++t) {
        draws = 0;
        runTasks(0);
        assert(draws == (versus ? 20 : 16) + (online ? host : 2));
        assert(menu->offset == 320 - 32 * (t + 1) && !remoteSignals);
    }
    assert(gameMode == MissionScreen && menu->phase == 10);
    assert(menu->art.sprites[8].rgba == (online ? 0x80808080 : 0x00808080));
    assert(menu->art.sprites[9].rgba == (online ? 0x00808080 : 0x80808080));
    return menu;
}

static void finishStages(MultiplayerMenu *menu, int stage, int time)
{
    assert(menu->phase == 100 && menu->offset == 120 && fade == FromWhite && fadeFrames == 4);
    menuButtons[0] = menuButtons[1] = pressedButtons[0] = pressedButtons[1] = 0;
    for (int i = 0; i < 10; ++i)
        runTasks(0);
    assert(menu->phase == 101 && !result);
    allowFade = true;
    for (int i = 0; i < 51; ++i)
        runTasks(0);
    assert(menu->phase == 103 && fade == ToBlack && fadeFrames == 20);
    runTasks(0);
    assert(!result && currentStage == -1 && !releases && !menu->smoke->stop);
    fadeDone = true;
    runTasks(0);
    assert(result == 1 && releases == 3 && menu->smoke->stop == 1 && !checkBothPads);
    assert(currentStage == stage && versusTimeChoice == time && (gameFlags & 0x4000000));
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
}

static void checkStages()
{
    for (int versus = 0; versus <= 1; ++versus) {
        for (int row = 0; row < 6; ++row) {
            MultiplayerMenu *menu = openStages(versus, 0, 0);
            setMenuRepeatBlock(1);
            menuButtons[1] = Down;
            runTasks(0);
            assert(!menu->cursor[0]);
            setMenuRepeatBlock(0);
            runTasks(0);
            assert(menu->cursor[0] == 2 && menu->art.sprites[14].texture == 107);
            assert(menu->art.sprites[5].texture == (versus ? 246 : 247));
            menuButtons[1] = Up;
            runTasks(0);
            runTasks(0);
            assert(menu->cursor[0] == 0);
            inputCodes = 0x4000;
            menuButtons[1] = 0;
            menuButtons[0] = LeftTrigger;
            runTasks(0);
            assert(menu->timeChoice == (versus ? 3 : 0));
            assert(!inputCodes && progress.extra[1].rank[0] == 0);
            menuButtons[0] = Down | Right;
            for (int i = 0; i < row; ++i)
                runTasks(0);
            assert(menu->cursor[0] == row);
            menuButtons[0] = 0;
            pressedButtons[1] = confirmButton;
            runTasks(0);
            finishStages(menu, multiplayerStages[versus][row], versus ? (row + 3) % 4 : 0);
        }
        MultiplayerMenu *menu = openStages(versus, 0, 0);
        pressedButtons[1] = cancelButton;
        runTasks(0);
        assert(menu->phase == 200);
        for (int i = 0; i < 8; ++i)
            runTasks(0);
        assert(!result && !menu->phase && menu->update == (versus ? selectVersusRoster : selectCoopRoster));
        stopMenuSmoke(menu->smoke);
        destroyTask(menu);
        runTasks(0);
    }
}

static void checkSessionStages()
{
    MultiplayerMenu *menu = openStages(1, 1, 1);
    inputCodes = 0x4000;
    menuButtons[0] = Down;
    menuButtons[1] = Left;
    runTasks(0);
    runTasks(0);
    assert(menu->cursor[0] == 3 && !menu->timeChoice);
    assert(inputCodes == 0x4000 && progress.extra[1].rank[0] == -1);
    menuButtons[0] = 0;
    pressedButtons[0] = confirmButton;
    runTasks(0);
    runTasks(0);
    assert(previews == 14 && lastPreview.first == 3 && lastPreview.flags == 1);
    assert(confirmations == 1 && lastConfirmation.first == 3 && !lastConfirmation.second);
    assert(menu->phase == 10 && menu->timer == 1);
    receiveSessionSignals(32);
    runTasks(0);
    assert(!remoteSignals);
    finishStages(menu, 12, 0);

    menu = openStages(1, 1, 0);
    menuButtons[0] = Up;
    pressedButtons[0] = cancelButton;
    receiveMenuPreview({0, 1, 3});
    runTasks(0);
    assert(menu->cursor[0] == 1 && menu->timeChoice == 3 && !previews);
    receiveMenuConfirmation({5, 2});
    runTasks(0);
    assert(!confirmations && !remoteSignals && queuedSignals == 32);
    finishStages(menu, 11, 2);

    menu = openStages(0, 1, 1);
    sessionExit = 1;
    runTasks(0);
    assert(menu->update == selectCoopRoster && !menu->phase);
    stopMenuSmoke(menu->smoke);
    destroyTask(menu);
    runTasks(0);
}

static MultiplayerMenu *openRoster(bool versus, unsigned mask, int online, int host)
{
    sessionHost = host;
    sessionConnected = onlineEnabled = online;
    playerPort[1] = 1;
    playerFramesReady = sessionExit = remoteSignals = queuedSignals = pendingActions = 0;
    menuButtons[0] = menuButtons[1] = pressedButtons[0] = pressedButtons[1] = 0;
    releases = loads = effects = finalChoices = 0;
    sessionFrame = 1;
    progress.unlocks = online ? 0 : mask;
    progress.flags[1] = 1;
    sessionRosterMask = mask;
    sessionCharacterFlags = 0;
    result = versus;
    musicReady = true;
    allowFade = fadeDone = false;
    MultiplayerMenu *menu = openMultiplayerMenu(&result);
    runTasks(0);
    assert(stageWind && stageWind->horizontal == .1f && stageWind->period == 3000);
    for (int tick = 0; tick < (versus ? 16 : 10); ++tick)
        runTasks(0);
    assert(!result && menu->phase == 10 && loads == 3 && !padDialogOpen);
    runTasks(0);
    assert(menu->cursor[0] == (versus ? 1 : 0) && menu->cursor[1] == (versus ? 2 : 1));
    assert(menu->phase == (online ? 5 : 11));
    assert(menu->art.sprites[versus ? 25 : 8].texture == (online ? 103 : 83));
    if (online) {
        assert(queuedSignals == 0x100);
        queuedSignals = 0;
        receiveSessionSignals(0x100);
        runTasks(0);
        assert(menu->phase == 11 && !sessionSignals());
        assert(menu->timer == (versus ? 0 : 1));
    }
    return menu;
}

static void cancelRoster(MultiplayerMenu *menu)
{
    if (onlineSessionActive())
        sessionExit = 1;
    else
        pressedButtons[0] = cancelButton;
    runTasks(0);
    assert(menu->phase == 200 && !sessionExit);
    pressedButtons[0] = 0;
    allowFade = true;
    runTasks(0);
    assert(menu->phase == 201 && fade == ToBlack && fadeFrames == 20);
    fadeDone = true;
    runTasks(0);
    assert(!stageWind && result == 2 && releases == 3 && menu->smoke->stop == 1);
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
}

static void finishRoster(MultiplayerMenu *menu, int first, int second)
{
    assert(menu->phase == 100 && menu->confirmed[0] && menu->confirmed[1]);
    assert(menu->flames[0]->origin.x == -20 && menu->flames[1]->origin.x == 20);
    assert(menu->flames[0]->width == 14.5f && menu->flames[1]->count == 180);
    menuButtons[0] = menuButtons[1] = pressedButtons[0] = pressedButtons[1] = 0;
    runTasks(0);
    assert(menu->phase == 101 && menu->timer == 19);
    assert(taskCount == 8 + (menu->versus ? 20 : 3));
    int ticks = 0;
    while (menu->update != selectMultiplayerStage) {
        assert(++ticks < 150);
        runTasks(0);
    }
    assert(!menu->flames[0] && !menu->flames[1] && !menu->phase);
    assert(missionStats[0].character == first && missionStats[1].character == second);
    assert(!result && !releases && !menu->smoke->stop);
    result = 1;
    stopMenuSmoke(menu->smoke);
    destroyTask(menu);
    destroyTask(stageWind);
    stageWind = 0;
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
}

static void checkRosters()
{
    MultiplayerMenu *menu = openRoster(false, 7, 0, 0);
    playerPort[1] = UnassignedPort;
    runTasks(0);
    assert(padDialogOpen && !padDialog.frame);
    for (int i = 0; i < 11; ++i)
        runTasks(0);
    assert(texture == missingPadArt.texture && padDialog.frame == 10);
    playerPort[1] = 1;
    menuButtons[1] = Left;
    pressedButtons[0] = pressedButtons[1] = confirmButton;
    runTasks(0);
    assert(menu->cursor[1] == 0 && menu->confirmed[0] && !menu->confirmed[1]);
    pressedButtons[0] = 0;
    runTasks(0);
    assert(menu->cursor[1] == 2);
    finishRoster(menu, 0, 2);

    menu = openRoster(true, 3, 0, 0);
    assert(versusGrid[16] == -1 && versusGrid[19] == -1);
    assert(!menu->art.sprites[17].uv[1].u && menu->art.sprites[3].uv[0].u == 400 * 16 + 8);
    menuButtons[0] = Left;
    runTasks(0);
    assert(menu->cursor[0] == 2);
    menuButtons[0] = Up;
    pressedButtons[0] = confirmButton;
    runTasks(0);
    assert(menu->cursor[0] == 22 && !menu->confirmed[0]);
    menuButtons[0] = Down;
    runTasks(0);
    assert(menu->cursor[0] == 2 && menu->confirmed[0]);
    pressedButtons[1] = confirmButton;
    runTasks(0);
    finishRoster(menu, 1, 1);

    menu = openRoster(true, 0xfffff, 0, 0);
    assert(versusGrid[16] == 16 && versusGrid[19] == 17);
    for (int cell = 0; cell < 24; ++cell) {
        if (versusGrid[cell] < 0)
            continue;
        menu->cursor[0] = cell;
        runTasks(0);
        int index = versusGrid[cell];
        assert(menu->art.sprites[25].texture == 83 + index);
        int row = index == 18 ? 1 : index == 19 ? 8 : index % 9;
        assert(menu->art.sprites[27].uv[0].v == row * 48 * 16 + 8);
        assert(menu->art.sprites[27].uv[0].u == index / 9 * 200 * 16 + 8);
    }
    cancelRoster(menu);

    menu = openRoster(false, 3, 0, 0);
    pressedButtons[1] = confirmButton;
    runTasks(0);
    assert(menu->confirmed[1]);
    pressedButtons[1] = cancelButton;
    runTasks(0);
    assert(!menu->confirmed[1] && menu->phase == 11);
    pressedButtons[1] = 0;
    cancelRoster(menu);
}

static void checkSessionRoster()
{
    for (int host = 0; host < 2; ++host) {
        MultiplayerMenu *menu = openRoster(true, 0xfffff, 1, host);
        receiveMenuChoice({0x80000001, 5});
        pressedButtons[0] = confirmButton;
        runTasks(0);
        assert(!playerFramesReady && !remoteSignals && finalChoices == 1);
        assert(lastChoice.value == (host ? 1 : 2) && (lastChoice.actions & 0x80000001) == 0x80000001);
        assert(menu->confirmed[0] && menu->confirmed[1]);
        pressedButtons[0] = 0;
        for (int t = 0; t < 21; ++t)
            runTasks(0);
        assert(queuedSignals == 32 && menu->phase == 11);
        receiveSessionSignals(32);
        runTasks(0);
        finishRoster(menu, host ? 0 : 2, host ? 2 : 1);
    }
    MultiplayerMenu *menu = openRoster(false, 7, 1, 1);
    cancelRoster(menu);
}

static void checkFlame()
{
    startWind(.1f, 0, 3000);
    Vec4 center = {0, 0, -150, 0};
    PortraitFlame *flame = startPortraitFlame(&center, 14.5f, 180);
    assert(flame->burst == 15 && flame->origin.w == 1 && flame->count == 180);
    randomCalls = flameDraws = 0;
    testParticle = true;
    runTasks(0);
    testParticle = false;
    assert(flameDraws == 90 && randomCalls == 3 + 180 * 6);
    assert(flame->burst == 14 && flame->life[179] == 15 && flame->size[179] == 8);
    assert(!flame->active[180] && flame->active[179]);
    runTasks(1);
    assert(flameDraws == 180 && flame->burst == 14);
    stageWind->velocity.x = .0625f;
    runTasks(0);
    assert(flame->alpha[0] == 112 && flame->life[0] == 14 && flame->position[0].x == .0625f);
    for (int i = 0; i < 15; ++i)
        runTasks(0);
    assert(!flame->burst && !flame->active[0]);
    runTasks(0);
    assert(flame->active[0] && flame->size[0] == 4 && flame->alpha[0] == 15 * 8);
    stageSignals = 1;
    runTasks(0);
    runTasks(0);
    stageSignals = 0;
    assert(!stageWind && taskCount == 2);
}

void drawCaptureQuad(int, unsigned) { assert(false); }

static void checkHaze(int count)
{
    Vec4 center = {0, 0, -150, 1};
    startWind(.1f, 0, 3000);
    PortraitFlame *haze = startPortraitHaze(&center, 10, count);
    randomCalls = 0;
    resetEffectQueue();
    runTasks(0);
    assert(randomCalls == 3 + count * 4 + (count / 2) * 8);
    assert(effectCount[0] == count / 2 && !effectCount[1]);
    for (int i = 0; i < count / 2; ++i) {
        EffectWord *words = effectWords + effectOffsets[i];
        assert(words[0].bits == 45 && words[1].bits == EFFECT_ADDRESS(drawCaptureQuad));
        assert(!words[2].scalar && words[3].bits == WorldTextureFormat && words[4].bits == 24);
        for (int j = 0; j < 4; ++j) {
            EffectWord *vertex = words + 21 + 6 * j;
            assert(vertex[0].scalar == (j & 1 ? 8 : -8));
            assert(vertex[1].scalar == (j < 2 ? -8 : 8));
            assert(!vertex[2].scalar && vertex[3].bits == 0x80ffffff);
            assert(vertex[4].scalar == (j & 1 ? captureWidth : 0));
            assert(vertex[5].scalar == (j < 2 ? captureHeight : 0));
        }
    }
    assert(haze->size[0] == 8 && haze->alpha[0] == 120 && !haze->spin[0]);
    resetEffectQueue();
    runTasks(0);
    assert(haze->size[0] == 8 && haze->alpha[0] == 120 && haze->life[0] == 14);
    assert(haze->position[0].y < -.41f && haze->position[0].y > -.43f);
    resetEffectQueue();
    runTasks(1);
    assert(effectCount[0] == count / 2 && haze->burst == 13);
    resetEffectQueue();
    stageSignals = 1;
    runTasks(0);
    runTasks(0);
    stageSignals = 0;
    assert(!effectCount[0] && !stageWind && taskCount == 2);
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    initView();
    checkSmoke();
    checkFlame();
    checkHaze(15);
    checkHaze(20);
    for (int mask = 0; mask < 8; ++mask) {
        setMenuRepeatBlock(mask & 1);
        sessionClosing = mask & 2;
        holdFade = mask & 4;
        assert(menuInputBlocked() == !!mask);
        assert(suppressMenuRepeat() == (mask & 1));
    }
    sessionClosing = holdFade = 0;
    setMenuRepeatBlock(0);
    checkSetup(0);
    checkSetup(1);
    confirmButton = ButtonA;
    cancelButton = ButtonB;
    checkStages();
    checkSessionStages();
    checkRosters();
    checkSessionRoster();
}
