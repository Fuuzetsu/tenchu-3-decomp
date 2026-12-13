#include "block_pool.h"
#include "loading.h"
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
void updateLoadingScreen(void *) { assert(false); }
void prepareSprite(SpritePacket *, int corners) { assert(corners == 2); }
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *packetStatePair(PacketCursor *p, unsigned a, unsigned b) { assert(!a && !b); return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int index) { lastTexture = index; return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned alpha) { assert(alpha == 68); return p; }
PacketCursor *packetState(PacketCursor *p, unsigned value) { assert(!value); return p; }
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *s)
{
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
}
