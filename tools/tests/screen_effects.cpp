#include "application.h"
#include "debug_text.h"
#include "player_frame.h"
#include "save.h"
#include "settings.h"
#include "stage_resources.h"
#include <cstring>
#include "controller.h"
#include "fade.h"
#include "game_math.h"
#include "overlay.h"
#include "packet_api.h"
#include "pause.h"
#include "screen.h"
#include "screen_capture.h"
#include <cassert>
#include <cmath>

unsigned gameFlags, missionFlags, screenEffects, frameBlend;
int holdFade, requestedRamp;
PacketCursor *packetCursor;
static int ramps, fades, bars, alpha, both, connected, texture, dividers, labels, indicators;
static unsigned short mode = InMission;
static unsigned color;
static float dim;

void beginFrameEffects() {}
void updateGamma() { ++ramps; }
void enableHistory(unsigned char amount) { alpha = amount; }
void disableHistory() { alpha = -1; }
void drawLetterbox() { ++bars; }
void drawFade() { ++fades; }
unsigned short getGameMode() { return mode; }
int bothControllersPresent() { return both; }
int isSessionConnected() { return connected; }
int truncateFloat(float x) { return (int)x; }
float sine(float x) { return std::sin(x); }
float wrapAngle(float x) { return std::remainder(x, 6.2831853f); }
float absoluteValue(float x) { return std::fabs(x); }
void setDimmer(float x) { dim = x; }

PacketCursor *resetPacketBlend(PacketCursor *c) { return c; }
PacketCursor *setPacketBlend(PacketCursor *c, unsigned blend) { assert(blend == 0x44); return c; }
PacketCursor *passPacket(PacketCursor *c) { return c; }
PacketCursor *passPacket(PacketCursor *c, unsigned) { return c; }
PacketCursor *packetStatePair(PacketCursor *c, unsigned, unsigned) { return c; }
PacketCursor *packetState(PacketCursor *c, unsigned state) { assert(state == 1); return c; }
PacketCursor *clearPacketTexture(PacketCursor *c) { texture = -1; return c; }
PacketCursor *setPacketTexture(PacketCursor *c, int id) { texture = id; return c; }
void selectPacketLayer(int layer, int enable) { assert(layer == 200 && enable); }
PacketCursor *submitRectangle(PacketCursor *c, const RectPacket *r)
{
    assert(r->corners[1].x - r->corners[0].x == 2 * 16 && r->rgba == 0x80000000);
    assert(r->corners[1].y - r->corners[0].y == 256 * 16 && !r->flags);
    ++dividers;
    return c;
}
PacketCursor *submitSprite(PacketCursor *c, const SpritePacket *s)
{
    if (texture == 14) {
        assert(s->rgba == 0x80808080 && s->uv[1].v == 0x3f8);
        ++labels;
    } else {
        assert(texture == 5 && s->flags == (EnableBlend | FixedUV));
        assert(s->corners[1].x - s->corners[0].x == 184 * 16);
        assert(s->corners[1].y - s->corners[0].y == 57 * 16);
        color = s->rgba;
        ++indicators;
    }
    return c;
}

unsigned char pauseMessage[256];
unsigned short stageLayout, gameLanguage;
unsigned inputCodes;
short currentStage;
signed char stageEventIndex;
GameProgress progress;
static int messages, colors;
static const char *lines;
static const unsigned short *glyphs;

int setTextColor(unsigned color)
{
    assert(color == 0x80808080);
    return ++colors;
}

int drawMessageLines(const char *text)
{
    lines = text;
    return ++messages;
}

int drawWideMessageLines(const unsigned short *text)
{
    glyphs = text;
    return ++messages;
}

static void checkObjectives()
{
    gameFlags = PlayerOneConnected;
    currentStage = 4;
    stageLayout = 1;
    stageEventIndex = 1;
    gameLanguage = English;
    updatePauseTask(nullptr);
    assert(lines == (const char *)pauseMessage);
    ++stageEventIndex;
    const char *initials = " DDSDDD";
    for (gameLanguage = Japanese; gameLanguage <= 6; ++gameLanguage) {
        drawPauseObjective(0);
        if (gameLanguage == Japanese) {
            assert(glyphs[0] == 27 && glyphs[1] == 28);
            const unsigned short *row = glyphs;
            for (int i = 0; i < 8; ++i) {
                assert((*row == 0xffff) == (i % 2 == 1));
                while (*row++ != 0xffff) {}
            }
            assert(row - glyphs == 60);
        } else {
            assert(lines != (const char *)pauseMessage && lines[0] == initials[gameLanguage]);
            const char *row = lines;
            for (int i = 0; i < 8; ++i) {
                assert(!*row == (i % 2 == 1));
                row += std::strlen(row) + 1;
            }
        }
    }
    assert(!useAlternatePlayerMoves(nullptr));
    stageLayout = 0;
    assert(useAlternatePlayerMoves(nullptr));
    gameLanguage = Japanese;
    updatePauseTask(nullptr);
    assert(glyphs == (const unsigned short *)pauseMessage);
    currentStage = 28;
    assert(!useAlternatePlayerMoves(nullptr));
    progress.flags[1] = 1;
    assert(useAlternatePlayerMoves(nullptr));
    updatePauseTask(nullptr);
    currentStage = 4;
    inputCodes = FirstSkillMenu;
    updatePauseTask(nullptr);
    inputCodes = 0;
    pauseMessage[0] = 0xff;
    updatePauseTask(nullptr);
    pauseMessage[0] = 0;
    pauseMessage[1] = 0xfe;
    updatePauseTask(nullptr);
    pauseMessage[1] = 0;
    gameFlags |= SplitScreen;
    updatePauseTask(nullptr);
    assert(messages == 9 && colors == 18);
}

int main()
{
    checkObjectives();
    gameFlags = SplitScreen | PlayerOneConnected;
    screenEffects = SecondRamp | BlendPreviousFrame;
    missionFlags = 1;
    frameBlend = 64;
    drawFrameEffects();
    assert(alpha == 112 && requestedRamp && dividers == 1 && bars == 1);
    connected = 1;
    missionFlags |= 0x800;
    screenEffects = 0;
    drawFrameEffects();
    assert(alpha == -1 && !requestedRamp && dividers == 1 && bars == 1);
    connected = 0;
    pulseIndicator(421, 135, 1, 1);
    assert(!pendingOverlays.hasIndicator);
    for (int i = 0; i <= 45; ++i)
        pulseIndicator(421, 135, 1, 0);
    drawFrameEffects();
    assert(dividers == 1 && pendingOverlays.hasIndicator && ramps == 3 && fades == 3);
    submitDeferredIndicator();
    assert(indicators == 1 && color == 0x80808080);
    fadeIndicator(421, 135, 1);
    submitDeferredIndicator();
    assert(color == 0x66808080);
    for (int i = 0; i < 32; ++i) {
        fadeIndicator(421, 135, 1);
        submitDeferredIndicator();
    }
    int count = indicators;
    fadeIndicator(421, 135, 1);
    submitDeferredIndicator();
    assert(indicators == count);
    indicatorGrayscale = 1;
    pulseMenuIndicator(421, 151, 0, 1);
    pulseMenuIndicator(421, 135, 0, 0);
    submitDeferredIndicator();
    assert(color == 0x80000000);
    pulseMenuIndicator(421, 135, 0, 0);
    submitDeferredIndicator();
    assert(color == 0x80040404);
    drawFrameEffects();
    assert(dividers == 2);
    for (int i = 0; i < 16; ++i)
        drawPauseScreen();
    assert(!labels && std::fabs(dim - 0.54f) < 0.0001f);
    both = 1;
    for (int i = 0; i < 17; ++i)
        drawPauseScreen();
    assert(labels == 16 && dim == 0.3f);
}
