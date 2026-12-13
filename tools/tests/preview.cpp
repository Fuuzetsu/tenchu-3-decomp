#include "audio.h"
#include "block_pool.h"
#include "character.h"
#include "fade.h"
#include "mission_preview.h"
#include "packet_api.h"
#include "screen.h"
#include "settings.h"
#include "stage_resources.h"
#include "title.h"
#include <cassert>

unsigned repeatButtons[2], pressedButtons[2];
unsigned short stageLayout, releaseLanguage, textLanguage, voiceLanguage;
short missionNumber, currentStage;
PacketCursor *packetCursor;
static TexturedPacket buffer;
SpritePacket *spriteBuffer = (SpritePacket *)&buffer;

static int music, track, narration, sheets, quads, lastTexture, closed;
static bool fadeDone, canLoad, sceneReady, canPlay, canFade;
static int fadeFrames, sceneRequests;
static FadeMode direction;

int loadLoopingMusic(unsigned short id) { track = id; return canLoad; }
int playMusic(unsigned short id)
{
    assert(id == track);
    if (!canPlay)
        return 0;
    music = MusicPlaying;
    return 1;
}
int playOnChannel(unsigned short id, unsigned char channel)
{
    assert(channel == 1 && !narration);
    narration = id;
    return 1;
}
int stopChannel(unsigned char channel) { assert(channel == 1); narration = 0; return 1; }
void loadSceneSounds(int cut, int stage, int character)
{
    assert(!cut && stage == currentStage && character == stageLayout);
    ++sceneRequests;
}
void closeSceneSounds() { ++closed; }
int sceneSoundsReady() { return sceneReady; }
int musicState() { return music; }
int fadeMusic(unsigned short rate)
{
    assert(rate == 550);
    if (canFade)
        music = MusicFading;
    return canFade;
}
int closeMusic() { music = MusicIdle; return 1; }
int fadeComplete() { return fadeDone; }
void startFade(int frames, FadeMode mode) { direction = mode; fadeFrames = frames; }

void prepareResultQuad(TexturedPacket *packet, int n) { assert(n == 4 && packet == &buffer); }
void prepareSprite(SpritePacket *, int n) { assert(n == 2); }
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *packetStatePair(PacketCursor *p, unsigned a, unsigned b) { assert(a && b); return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int index) { lastTexture = index; return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned mode) { assert(mode == 68); return p; }
PacketCursor *clearPacketTexture(PacketCursor *p) { return p; }
PacketCursor *packetState(PacketCursor *p, unsigned value) { assert(!value); return p; }
PacketCursor *passPacket(PacketCursor *p, unsigned value) { assert(!value); return p; }
PacketCursor *submitShadedQuad(PacketCursor *p, const TexturedPacket *quad)
{
    assert(quad == &buffer && lastTexture == 43 && quad->flags == (EnableBlend | SmoothShading));
    assert(quad->st[0].s >= 0 && quad->st[0].s <= 1 && quad->st[1].s == quad->st[0].s + .3f);
    ++quads;
    return p;
}
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *sprite)
{
    assert(sprite->texture == lastTexture && lastTexture == 137 + sheets);
    ++sheets;
    return p;
}

static void tick()
{
    sheets = quads = 0;
    runTasks(0);
}

static void checkNarration(int language, int voice, bool pal, bool skip)
{
    unsigned result = 0;
    releaseLanguage = textLanguage = language;
    voiceLanguage = voice;
    gameFlags = pal ? Timing50Hz : 0;
    closed = sceneRequests = 0;
    fadeDone = canLoad = canPlay = canFade = sceneReady = false;
    MissionPreview *task = openMissionPreview(&result, currentStage);
    assert(task->priority == 4096 && task->phase == 0);
    tick();
    assert(task->phase == 100 && !sceneRequests && (gameFlags & 0x1000000));
    canLoad = true;
    tick();
    assert(task->phase == 1 && sceneRequests == 1);
    int duration = previewTiming[voice == 6 ? English : voice][stageLayout][missionNumber].frames;
    int pixels = previewTiming[language == 6 ? English : language][stageLayout][missionNumber].pixels;
    int span = language == Japanese ? 640 : 448;
    assert(duration && pixels);
    assert(task->duration == (pal ? duration * 50 / 60 + 1 : duration));
    assert(task->sheets == 2 + (pixels - 1) / span && task->sheets <= 5);
    sceneReady = true;
    tick();
    assert(task->phase == 2 && track == previewAudio[stageLayout][missionNumber].music);
    canPlay = true;
    tick();
    assert(task->phase == 3 && fadeFrames == 100 && direction == FromBlack && !quads);
    tick();
    assert(task->phase == 3 && !narration && sheets == task->sheets && quads == 2);
    fadeDone = true;
    tick();
    assert(task->phase == 4 && task->frame == 1 && narration == 4001);
    int x = task->sprites[1].corners[0].x;
    int y = task->sprites[1].corners[0].y;
    tick();
    assert((task->sprites[1].corners[0].x > x) == (language == Japanese));
    assert((task->sprites[1].corners[0].y < y) == (language != Japanese));
    if (skip) {
        pressedButtons[0] = Start;
        tick();
        pressedButtons[0] = 0;
        assert(task->frame == 3);
    } else {
        while (task->phase == 4 && task->frame < task->duration * 2) {
            tick();
            assert(quads == 2 && sheets == task->sheets);
        }
        assert(task->frame > task->duration);
    }
    assert(task->phase == 10 && fadeFrames == 10 && direction == ToBlack);
    tick();
    assert(task->phase == 10 && !result);
    canFade = true;
    tick();
    assert(task->phase == 11 && music == MusicFading && !result);
    music = MusicStopped;
    tick();
    assert(music == MusicIdle && !closed);
    tick();
    assert(result == 1 && closed == 1 && !narration);
    tick();
    assert(taskCount == 2);
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    int count = 0;
    for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
        for (missionNumber = 0; missionNumber < 13; ++missionNumber) {
            currentStage = missionStages[stageLayout][missionNumber];
            if (currentStage < 0 || currentStage == 9)
                continue;
            for (int language = 0; language < 6; ++language)
                checkNarration(language, (language + 1) % 6, language % 2, false);
            checkNarration(6, 6, false, true);
            ++count;
        }
    }
    assert(count == 31);
}
