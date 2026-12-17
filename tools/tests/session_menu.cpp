#include "online_lobby.h"
#include "audio.h"
#include "controller.h"
#include "fade.h"
#include "game_state.h"
#include "mission.h"
#include "packet_api.h"
#include "texture_cache.h"
#include <cassert>
#include <cstring>

unsigned onlinePort, lastMessageTime, gameFlags;
int playerPort[2] = {3, 1};
int holdFade, onlineEnabled, sessionConnected, cableConnected, sessionMode;
TextureCache textureCache;
DrawQueue drawQueue;
PacketCursor *packetCursor;
SessionTimer heartbeatTimer;
static LobbyTask lobby;
static Mission process;
static int loads, music, fades, starts, resets, titles, mode, sprites, blend;
static bool faded;

SessionTimer::SessionTimer() {}
void SessionTimer::restart() { assert(this == &heartbeatTimer); ++starts; }
void SessionTimer::reset() { assert(this == &lobby.notificationTimer); ++resets; }
unsigned sessionMilliseconds() { return 885; }
void resetSessionFrames()
{
    assert(lastMessageTime == 885 && onlineEnabled && sessionConnected && cableConnected);
}
void resetMissionProcess(Mission *state) { assert(state == &process); state->phase = 0; }
void selectMultiplayerCharacters(void *) {}
void setNextMode(signed char value) { mode = value; }
void returnToTitle(void *data) { assert(data == &process); ++titles; }
int musicState() { return music; }
int closeMusic() { music = MusicIdle; return 1; }
int fadeMusic(unsigned short rate) { assert(rate == 550); music = MusicFading; return 1; }
int fadeComplete() { return faded; }
void finishFade(FadeMode mode) { assert(mode == ToBlack); }
void startFade(int frames, FadeMode direction)
{
    assert(direction == ToBlack ? frames == 30 : frames == 15);
    ++fades;
}
unsigned short changeGameMode(unsigned short next) { assert(next == TitleScreen); return 0; }
void runLobby(void *) {}
Task *createTask(TaskCallback update, short priority, unsigned size, const char *name)
{
    assert(priority == 30000 && update == loadLobby && size == sizeof(lobby));
    assert(!std::strcmp(name, "LMain"));
    lobby.update = update;
    return &lobby;
}
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
int TextureCache::loadGroup(const char *name, int flags)
{
    assert(!std::strcmp(name, "live_E.con") && flags == 0x200000);
    return ++loads == 2;
}
DrawQueue::DrawQueue() {}
void DrawQueue::screenSprite(const TexturedPoint *v)
{
    if (!sprites) {
        assert(v[0].x == 420 && v[0].y == 240);
        assert(v[1].y > 339 && v[2].y < 141 && v[3].x < 221);
        assert(v[0].color == 0xc0c0c0c0 && v[3].color == v[0].color);
        assert(v[0].u == 0 && v[1].u == 112.0f / 255);
        assert(v[0].v == 130.0f / 256 && v[2].v == 240.0f / 256);
    }
    ++sprites;
}
PacketCursor *setPacketBlend(PacketCursor *cursor, unsigned alpha)
{
    assert(alpha == 68);
    ++blend;
    return cursor;
}
PacketCursor *setPacketTexture(PacketCursor *cursor, int slot)
{
    assert(slot == 8 && blend == sprites + 1);
    return cursor;
}

static void step() { updateSessionMenu(&process); }

static void startLobby()
{
    process = {};
    process.menuChoice = 99;
    step();
    assert(process.phase == 1 && !process.menuChoice && onlinePort == 3);
    step();
    assert(process.phase == 2);
    step();
    step();
    assert(process.phase == 11 && lobby.result == &process.menuChoice);
    gameFlags = 0x01800000;
    holdFade = 1;
    lobby.update(&lobby);
    lobby.update(&lobby);
    assert(lobby.phase == 1 && !resets);
    lobby.update(&lobby);
    assert(lobby.phase == 2);
    lobby.update(&lobby);
    assert(lobby.update == runLobby && lobby.title == -1 && !lobby.phase);
    assert(resets == 1 && !gameFlags && !holdFade && fades == 1);
}

static void beginMatch(int type)
{
    sessionMode = type;
    process.menuChoice = 10;
    process.phase = 11;
    onlineEnabled = cableConnected = sessionConnected = 0;
    faded = false;
    step();
    assert(process.phase == 20);
    music = type ? MusicStopped : MusicPlaying;
    step();
    assert(process.phase == (type ? 26u : 22u));
    step();
    assert(process.phase == (type ? 27u : 23u));
    step();
    faded = true;
    step();
    if (!type) {
        assert(process.phase == 24 && music == MusicFading);
        music = MusicStopped;
        step();
        step();
    }
    assert(process.phase == 28 && music == MusicIdle);
    step();
    step();
    assert(mode == type + 2 && process.update == selectMultiplayerCharacters);
    assert(!process.phase && unused478c && starts == type + 1);
}

int main()
{
    startLobby();
    beginMatch(0);
    beginMatch(1);
    assert(fades == 3);
    process.phase = 11;
    process.menuChoice = 100;
    step();
    music = MusicPlaying;
    step();
    assert(process.phase == 110);
    music = MusicIdle;
    step();
    assert(!process.phase && !titles);
    process.phase = 11;
    process.menuChoice = 1000;
    step();
    music = MusicPlaying;
    step();
    assert(process.phase == 100 && !titles);
    music = MusicIdle;
    step();
    assert(titles == 1);

    drawLobbySpinner(0);
    assert(!sprites && lobbySpinAngle == 0);
    for (int i = 0; i < 361; ++i)
        drawLobbySpinner(1);
    assert(sprites == 361 && lobbySpinAngle == 361);
}
