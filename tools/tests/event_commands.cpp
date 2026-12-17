#include "audio.h"
#include "credits.h"
#include "draw_queue.h"
#include "environment.h"
#include "event_props.h"
#include "results.h"
#include "save.h"
#include "screen.h"
#include "settings.h"
#include "sky.h"
#include "stage_callbacks.h"
#include "stage_props.h"
#include "view.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <vector>

void checkEventChoice();
unsigned *captionGroup, captionLines, frameBlend, screenEffects;
unsigned short releaseLanguage;
unsigned char eventChannels[24], sceneFlags;
signed char stageEventIndex, stageEventCount;
float eventOrigin[3];
GameProgress progress;
static Camera camera;
Camera *primaryCamera = &camera;
AreaBinding *stage9EventBindings;
static Actor player;
Actor *playerActors[2] = {&player, nullptr};
EventPropType *eventPropTypes[31][3];
static EventProp prop;
static int times, credits, lightLoads, sky, stops;
static Vec4 ambient;
static unsigned lastStopped;

void setEnvironment(int stage) { assert(stage == currentStage); }
void selectSky(int index) { sky = index; }
int setAmbientColor(int, const Vec4 *color) { ambient = *color; return 1; }
int loadLight(int, const LightPreset *light)
{
    assert(light->enabled && !light->flags);
    return ++lightLoads;
}
int enableLight(int, int enabled) { assert(!enabled); return 1; }
void recordMissionTime(int index) { assert(index == player.playerIndex); ++times; }
void prepareSolid(SolidPacket *, int count) { assert(count == 4); }
Credits *startCredits(unsigned *ready, int)
{
    assert(!*ready);
    ++credits;
    return nullptr;
}
int loopChannelEffect(unsigned short, unsigned char channel, unsigned short left, unsigned short right)
{
    assert(channel == 17 && left == MaxVolume && right == MaxVolume);
    return 1;
}
int stopChannel(unsigned char channel)
{
    lastStopped = channel;
    return ++stops;
}
void drawSceneProp(void *) {}
Task *createTask(TaskCallback callback, short priority, unsigned bytes, const char *name)
{
    assert(callback == drawSceneProp && priority == 9420 && bytes == sizeof(EventProp));
    assert(!strcmp(name, "EvtS"));
    prop = {};
    return &prop;
}

static void decisions()
{
    unsigned script[] = {0x58000000, 0x00070008, 0x0040001e, 0x00500078, 0x98000003,
                         0x42000000, 0x98000004};
    for (int choice = 0; choice < 2; ++choice) {
        EventManager manager = {};
        manager.endA = 10;
        manager.endB = 11;
        manager.commands = (unsigned char *)script;
        stageLayout = 0;
        currentStage = 4;
        missionFlags = SceneRunning;
        eventFlags = 0;
        eventRoute[0] = 2;
        processEventCommands(&manager);
        assert(manager.nextCommand == 3 && (missionFlags & SceneChoice));
        assert(choicePositions[0].x == 64 && choicePositions[1].y == 120);
        pressedButtons[0] = ButtonA | (choice ? Down : Up);
        stickButtons[0] = 0;
        updateEventChoice(&manager);
        assert(manager.nextCut == 7 + choice && manager.lastCut == 10 + choice);
        assert(eventRoute[0] == (choice ? 2 : 18));
        manager.frame = 2;
        processEventCommands(&manager);
        assert(times == choice && manager.commands == (unsigned char *)(script + 5));
        manager.frame = 3;
        processEventCommands(&manager);
        assert(times == choice + 1 && missionFlags == EndMissionAfterScene);
        assert(progress.flags[0] == !choice && progress.flags[1] == 1);
    }
}

static void commands()
{
    unsigned captions[] = {2, 12, 16, 'x', 0};
    eventCaptions = (unsigned char *)captions;
    captionGroup = captions;
    captionLines = 2;
    releaseLanguage = English;
    EventPropType type = {drawSceneProp, 160, 0};
    currentStage = 0;
    stageLayout = 1;
    eventPropTypes[0][1] = &type;
    unsigned data[] = {
        0x74000000, 0x00180028, 0x74000001, 0x00050007, 0x45020000,
        0x3f800000, 0, 0, 0, 0x46000002, 0x64050006, 0x36000004, 0x38000009,
        0x09050080, 0x55000001, 0, 0x3f800000, 0, 0x73000008, 0x98000001,
        0x47000002, 0x06000000, 0x59000a0b, 0x43000000, 0x9900000c
    };
    EventManager manager = {};
    manager.commands = (unsigned char *)data;
    processEventCommands(&manager);
    assert(!strcmp(manager.top.text, "x") && !manager.bottom.text);
    assert(manager.top.x == 24 && manager.top.y == 40 && manager.bottom.y == 7);
    assert(prop.file == 160 && prop.index == 2 && prop.manager == &manager && prop.placement.x == 1);
    assert(manager.propState[2] == PropActive && eventChannels[5]);
    assert(eventMusicAction == 2 && eventTrack == 4 && !eventOneShot);
    assert(queuedMusicAction == 2 && queuedTrack == 9 && queuedOneShot);
    assert((screenEffects & 7) == 5 && frameBlend == 128 && sky == 8);
    assert(ambient.y == 1 && ambient.w == 1);
    stageEventIndex = 2;
    manager.frame = 1;
    processEventCommands(&manager);
    assert(manager.relativeDelay == 12 && manager.nextCut == 10 && !manager.top.text);
    assert(manager.nextCommand == 1);
    assert(manager.propState[2] == PropFinished && player.requests == 1 && stageEventCount == 3);
    assert(manager.commands == (unsigned char *)(data + sizeof(data) / sizeof(*data)));
}

// Each record carries one cut's manager track and its duration.
// Traverse all cuts independently so that branch choices cannot skip any.
static void discTracks()
{
    unsigned header[6];
    unsigned tracks = 0, schedules = 0, cameras = 0, images = 0;
    while (fread(header, sizeof(header), 1, stdin) == 1) {
        currentStage = (short)header[0];
        stageLayout = (unsigned short)header[1];
        assert(currentStage >= 0 && currentStage < 31 && stageLayout < 3);
        EventManager manager = {};
        manager.cut = (short)header[2];
        manager.lastCut = (unsigned char)header[3];
        manager.duration = (int)header[4];
        assert(header[5] && header[5] <= 1024 * 1024 && manager.duration > 0);
        std::vector<unsigned> data(header[5]);
        assert(fread(data.data(), 4, data.size(), stdin) == data.size());
        manager.commands = (unsigned char *)data.data();
        auto *end = (unsigned char *)(data.data() + data.size());
        missionFlags = SceneRunning;
        eventFlags = 0;
        drawQueue.first = nullptr;
        drawQueue.count = 0;
        imageCommand = nullptr;
        for (manager.frame = 0; manager.frame < manager.duration; ++manager.frame) {
            if (manager.frame == manager.nextCommand) {
                unsigned char *before = manager.commands;
                processEventCommands(&manager);
                assert(manager.commands > before && manager.commands <= end);
                assert(manager.nextCommand > manager.frame && manager.nextCommand <= manager.duration);
                assert(((unsigned *)manager.commands)[-1] == (0x98000000u | manager.nextCommand));
                ++schedules;
            }
            if (manager.cameraData) {
                assert(manager.cameraKeys > 0 && (unsigned char *)(manager.cameraData + manager.cameraKeys * 6) <= end);
                moveEventCamera(&manager);
            }
        }
        assert(manager.nextCommand == manager.duration);
        assert(manager.commands == end || *(unsigned *)manager.commands == 0xffffffff);
        if (manager.cameraData)
            ++cameras;
        if (imageCommand)
            ++images;
        ++tracks;
    }
    assert(feof(stdin) && tracks == 3768 && schedules == 14848);
    assert(cameras == 3392 && images == 12 && credits == 8 && lightLoads == 181);
}

int main(int argc, char **)
{
    if (argc > 1) {
        discTracks();
        return 0;
    }
    checkEventChoice();
    decisions();
    commands();
}
