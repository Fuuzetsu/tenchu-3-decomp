#include "block_pool.h"
#include "draw_queue.h"
#include "fade.h"
#include "loading.h"
#include "screen.h"
#include "packet_api.h"
#include "stage_resources.h"
#include <cassert>

unsigned repeatButtons[2];
short currentStage;
unsigned short stageLayout;
PacketCursor *packetCursor;

static int strips;
static int lastTexture;
static int stripV[2];
static unsigned opacity[2];
static TexturedPacket buffer;
SpritePacket *spriteBuffer = (SpritePacket *)&buffer;
DrawQueue drawQueue;
DrawQueue::DrawQueue() {}
int indicatorGrayscale;
static int layers, quads, maps, images, black, pulses, restarts, fadeFrames;
static FadeMode fade;
static bool fadeReady;
static TexturedPoint shadow[4];

void DrawQueue::screenSprite(const TexturedPoint *points)
{
    assert(lastTexture == 18);
    if (layers % 2) {
        float distance = points[0].z > .11111f ? 3 : 4;
        for (int i = 0; i < 4; ++i) {
            assert(points[i].x == shadow[i].x - distance && points[i].y == shadow[i].y - distance);
            assert(points[i].z > shadow[i].z && points[i].u == shadow[i].u && points[i].v == shadow[i].v);
        }
    } else {
        for (int i = 0; i < 4; ++i)
            shadow[i] = points[i];
    }
    ++layers;
}
void DrawQueue::screenQuad(const ScreenPoint *points)
{
    assert(points[0].x == 0 && points[1].x == 640 && points[0].color == 0xff000000);
    assert(points[0].y == (quads ? 350 : 0) && points[3].y == (quads ? 480 : 94));
    ++quads;
}
void pulseMenuIndicator(int x, int y, int style, int restart)
{
    assert(x == 421 && y == (restart ? 151 : 135) && !style);
    if (restart)
        ++restarts;
    else
        ++pulses;
}
void startFade(int frames, FadeMode mode) { fadeFrames = frames; fade = mode; }
int fadeComplete() { return fadeReady; }
void prepareResultQuad(TexturedPacket *quad, int corners) { assert(quad == &buffer && corners == 4); }
PacketCursor *submitShadedQuad(PacketCursor *p, const TexturedPacket *quad)
{
    assert(lastTexture == 17 && quad == &buffer && quad->flags == EnableBlend);
    assert(quad->st[0].s < quad->st[1].s && quad->st[0].t < quad->st[2].t);
    assert(quad->position[3].z == 0xffff00 && quad->color[0].q == 1);
    ++maps;
    return p;
}
PacketCursor *submitRectangle(PacketCursor *p, const RectPacket *rect)
{
    assert(rect->rgba == 0x80000000 && rect->corners[1].y == (1936 + 240) * 16);
    ++black;
    return p;
}

void prepareSprite(SpritePacket *, int corners) { assert(corners == 2); }
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *packetStatePair(PacketCursor *p, unsigned a, unsigned b) { assert(a == b && a <= 1); return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int index) { lastTexture = index; return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned alpha) { assert(alpha == 68 || alpha == 0xaa); return p; }
PacketCursor *packetState(PacketCursor *p, unsigned value) { assert(!value); return p; }
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *s)
{
    if (s == spriteBuffer) {
        assert(lastTexture == 19 && s->uv[1].v == 448 * 16 + 8);
        ++images;
        return p;
    }
    assert(lastTexture == 19 && strips < 2);
    assert(s->flags == (EnableBlend | FixedUV));
    stripV[strips] = s->uv[0].v;
    opacity[strips++] = s->rgba >> 24;
    return p;
}

static void checkRoute(unsigned stage)
{
    int status = 0;
    LoadingScreen *screen = openLoadingScreen(&status, stage);
    assert(screen->priority == 4096 && screen->update == updateLoadingScreen);
    assert(screen->status == &status && screen->stage == stage && screen->fromStage == 255);
    assert(screen->toStage == (stage == 9 ? 8 : stage));
    assert(screen->points[255].size == 8 && screen->angle == 1000);
    RouteCommand *commands = stage < 10 ? loadingRoutes[stageLayout][stage] :
                             stage >= 29 ? extraRoutes[stageLayout][stage - 29] : loadingRoutes[0][0];
    assert(screen->command == commands);
    assert(!advanceRoute(screen));
    assert(screen->routePhase == 1 && screen->command == commands + 2);
    assert(screen->fromStage == commands[0].stage && screen->startX == commands[0].x && screen->startY == commands[0].y);
    assert(screen->targetX == commands[1].x && screen->targetY == commands[1].y);
    int frames = 0;
    while (screen->routePhase == 1) {
        float before = screen->position;
        assert(!advanceRoute(screen));
        assert(screen->position > before && screen->position <= 1);
        assert(++frames <= 601);
    }
    assert(frames >= 600 && screen->position == 1 && !screen->routePhase);
    assert(!advanceRoute(screen) && screen->routePhase == 10);
    assert(advanceRoute(screen) && !status);
    destroyTask(screen);
    runTasks(0);
    assert(taskCount == 2);
}

static void checkSpline()
{
    Vec4 control[] = {{2, 4}, {10, 20}, {14, 8}, {18, 2}};
    Vec4 point = {};
    sampleLoadingTrail(&point, control, 0, 0);
    assert(point.x == 6 && point.y == 12);
    sampleLoadingTrail(&point, control, .5f, 0);
    assert(point.x == 9.5f && point.y == 16.5f);
    sampleLoadingTrail(&point, control, 1, 0);
    assert(point.x == 12 && point.y == 14);
    sampleLoadingTrail(&point, control, 0, 1);
    assert(point.x == 12 && point.y == 14);
    sampleLoadingTrail(&point, control, 1, 1);
    assert(point.x == 16 && point.y == 5);
}

static void checkHints()
{
    for (int i = 0; i < 3; ++i) {
        strips = 0;
        drawLoadingHints(2, 960 * i + 480);
        assert(strips == 2 && opacity[0] == 128 && opacity[1] == 128);
        assert(stripV[0] == 8 && stripV[1] == (72 + 48 * i) * 16 + 8);
    }
    strips = 0;
    drawLoadingHints(.5f, 480);
    assert(opacity[0] == 64 && opacity[1] == 96);
    strips = 0;
    drawLoadingHints(-1, 480);
    assert(!opacity[0] && !opacity[1]);
    strips = 0;
    drawLoadingHints(1, 2880);
    assert(opacity[0] == 128 && !opacity[1]);
    currentStage = 20;
    strips = 0;
    drawLoadingHints(1, 480);
    assert(!strips);
}

static void checkAnimation(short stage, bool split, bool readyEarly)
{
    currentStage = stage;
    gameFlags = split ? SplitScreen : 0;
    bool onMap = (!split && stage <= 9) || stage >= 29;
    int status = readyEarly ? 1 : 0;
    indicatorGrayscale = restarts = 0;
    fadeReady = false;
    LoadingScreen *screen = openLoadingScreen(&status, stage);
    int ticks = 0;
    int atWhite = 0;
    while (status != -1) {
        strips = pulses = layers = quads = maps = black = images = 0;
        runTasks(0);
        if (status == -1)
            break;
        assert(++ticks < 1100 && loadingScreenActive && restarts == 1);
        if (ticks == 1)
            assert(fade == FromBlack && fadeFrames == 10);
        if (onMap) {
            assert(maps == 1 && quads == 2 && strips == 2 && !black && !images && !pulses);
            assert(layers % 2 == 0 && screen->trailTime < 256 * 16);
            if (screen->fromStage == 255) {
                assert(!screen->trailTime && screen->angle == 1000);
            } else if (screen->trailTime >= 32) {
                assert(screen->points[0].active && screen->points[0].size >= 3 && screen->angle != 1000);
                assert(layers >= 6);
            }
            if (screen->phase >= 12) {
                assert(screen->position == 1 && screen->labelWidth == 256);
                assert(screen->centerX == screen->targetX && screen->centerY == screen->targetY);
            }
        } else {
            assert(!maps && !layers && !quads && !strips && pulses == 1);
            assert(images == (stage >= 20 && stage <= 25) && black + images == 1);
            assert(screen->labelWidth == 256);
        }
        if (!readyEarly && ticks == 810) {
            assert(!status && screen->phase == 11 && screen->labelWidth == 256);
            status = 1;
        }
        if (screen->phase == 14) {
            assert(fade == ToWhite && fadeFrames == 60 && screen->zoom < 1);
            if (!atWhite)
                atWhite = ticks;
            if (ticks - atWhite == 59)
                fadeReady = true;
        }
    }
    assert(atWhite && !loadingScreenActive && indicatorGrayscale && (gameFlags & 0x1000000));
    runTasks(0);
    assert(taskCount == 2);
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    for (stageLayout = 0; stageLayout < 3; ++stageLayout)
        for (currentStage = 0; currentStage <= 30; ++currentStage)
            checkRoute(currentStage);
    currentStage = 29;
    stageLayout = 2;
    checkSpline();
    checkHints();
    for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
        for (short stage = 0; stage <= 30; ++stage)
            checkAnimation(stage, false, stage % 2 == 0);
        checkAnimation(1, true, true);
        checkAnimation(29, true, false);
    }
}
