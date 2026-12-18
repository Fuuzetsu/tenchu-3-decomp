#include "fixture_voice_service.h"
#include "fixture_online_tasks.h"
#include "application.h"
#include "audio.h"
#include "debug_text.h"
#include "dialog.h"
#include "draw_queue.h"
#include "fade.h"
#include "input.h"
#include "lighting.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_frame.h"
#include "model_pool.h"
#include "movie.h"
#include "overlay.h"
#include "paired_effect.h"
#include "pause.h"
#include "player_frame.h"
#include "recorded_frame.h"
#include "save.h"
#include "scene_actor.h"
#include "screen_capture.h"
#include "session_packet.h"
#include "view.h"

#include <cassert>
#include <string>

PlatformApplication::PlatformApplication() {}
int PlatformApplication::initialize() { return 0; }
int PlatformApplication::update() { return 0; }
int PlatformApplication::render() { return 0; }
int PlatformApplication::cleanup() { return 0; }
GameApplication::GameApplication() {}
int GameApplication::initialize() { return 0; }
int GameApplication::update() { return 0; }

DrawQueue::DrawQueue() {}
DrawQueue drawQueue;
Camera cameras[4], *primaryCamera = cameras, *secondaryCamera = cameras + 1;
ProjectionSettings viewports[3];
ControllerPort controllerPorts[4];
SaveBuffer gameSave;
VoiceService voiceService;
OnlineTasks onlineTasks;
int onlineEnabled, sessionConnected, sessionHost, jointPlayback, playbackPaused;
int voiceActive, onlineTasksActive, modelPacketBank, recordingFrame, viewPlaybackFrame;
unsigned heldButtons[2], pressedButtons[2], controlLocks, renderFrame;

static int messages, pauseSound, music, paused, mist, records, ready = 1;
static int opens, closes, polls, pulses, first, tasks, presents, service, dimmed;
static std::string order;

int resetText() { order = ""; return 0; }
void aimCamera(Camera *) {}
void updatePrimaryView(Camera *view) { assert(view == primaryCamera); }
void updateSecondaryView(Camera *view) { assert(view == secondaryCamera); }
void saveModelProjection() {}
void beginInputFrame() {}
int updateGameSession() { return ready; }
int updateMenuSession() { return ready; }
int VoiceService::pump() { ++service; return 0; }
int OnlineTasks::pump() { ++service; return 0; }
int updateInput() { ++polls; return 0; }
void updateSharedInput() {}
short gameplaySuspended() { return 0; }
int messageWindowCount() { return messages; }
void openPauseMenu() { ++opens; }
void closePauseMenu() { ++closes; }
int pauseMusic() { return ++music; }
int resumeMusic() { return --music; }
unsigned short volumeSetting(signed char volume) { return volume; }
int tryPauseEffect(int, unsigned short left, unsigned short right)
{
    assert(left == 55 && right == 55);
    return 0;
}
int playOnChannel(unsigned short sound, unsigned char channel)
{
    assert(!channel);
    pauseSound = sound;
    return 1;
}
void setDimmer(float amount) { assert(!amount); ++dimmed; }
void clearDynamicLights() { order += 'l'; }
int runTasks(int alternate)
{
    order += 't';
    ++tasks;
    paused = alternate;
    if (onlineEnabled) {
        assert(secondaryCamera->eye.x == 9 && secondaryCamera->target.z == 6);
        if (sessionHost) {
            secondaryCamera->eye.x = 15;
            secondaryCamera->target.z = 14;
            secondaryCamera->focalLength = 75;
        } else {
            assert(viewports[2].centerX == 2208 && viewports[2].centerY == 2048);
            assert(secondaryCamera->focalLength == 22);
            viewports[2].centerX = 0;
        }
    }
    return 0;
}
void updateAudio() { order += 'a'; }
void drawModelFrame() { order += 'm'; }
void drawRecordedItems() { order += 'i'; }
void drawFrameEffects() { order += 'f'; }
void drawPauseScreen() { order += 'p'; }
void pulseIndicator(int x, int y, int style, int restart)
{
    assert(x == 421 && y == 135 && style == 1);
    first = restart;
    ++pulses;
}
void fadeIndicator(int, int, int) {}
void recordPlayerFrames() { ++records; }
void recordEnemyFrames() { ++records; }
void resetJointPlaybackMist() { --mist; }
void updateJointPlaybackMist() { ++mist; }
void queueMovie() { order += 'v'; }
void submitDeferredFade() { order += 'd'; }
void submitDeferredIndicator() { order += 'o'; }
void drawWarning() { order += 'w'; }
void captureScreen() { order += 'c'; }
void drawCamouflageCloth() { order += 's'; }
void drawHistory() { order += 'h'; }
void DrawQueue::flush() { order += 'q'; }
extern "C" int Present(void *, void *, void *, void *)
{
    order += 'x';
    ++presents;
    return 0;
}

int main()
{
    GameApplication app;
    gameSave.data.effectsVolume = 55;
    controllerPorts[0].handle = controllerPorts[1].handle = &app;
    playerPort[0] = 0;
    playerPort[1] = 1;
    gameMode = InMission;
    gameFlags = PlayerOneConnected | SplitScreen;
    pressedButtons[1] = Start;
    assert(!app.render());
    assert(paused && music == 1 && opens == 1 && pauseSound == 4);
    assert(order == "ltamfpvdowcshqx" && !frameTimers[MissionFrames]);
    pressedButtons[1] = 0;
    pressedButtons[0] = Start;
    app.render();
    assert(paused && !closes);
    messages = 1;
    pressedButtons[1] = Start;
    app.render();
    assert(paused && !closes);
    messages = 0;
    app.render();
    assert(!paused && !music && closes == 1 && dimmed && pauseSound == 5);
    assert(order == "ltamfvdowcshqx" && frameTimers[MissionFrames] == 1);

    pressedButtons[0] = pressedButtons[1] = 0;
    heldButtons[0] = Start | BlackButton;
    heldButtons[1] = LeftTrigger | RightTrigger;
    for (int i = 0; i < 32; ++i)
        app.render();
    assert(gameMode == InMission);
    heldButtons[1] |= Start | BlackButton;
    for (int i = 0; i < 31; ++i)
        app.render();
    assert(gameMode == InMission);
    app.render();
    assert(gameMode == 12 && previousGameMode == InMission);

    ready = 0;
    int before = tasks, inputs = polls;
    for (gameMode = 7; gameMode <= 11; gameMode += 2)
        app.render();
    assert(tasks == before && presents == before);
    gameMode = InMission;
    app.render();
    assert(tasks == before + 1 && polls == inputs);

    ready = onlineEnabled = sessionConnected = sessionHost = 1;
    onlineTasksActive = voiceActive = 1;
    secondaryCamera->eye = {9, 8, 7, 1};
    secondaryCamera->target = {4, 5, 6, 1};
    recordingFrame = PlaybackFrames - 1;
    gameFlags |= 0x1800000;
    app.render();
    assert(pulses == 1 && first && !(gameFlags & 0x800000));
    assert(service == 2 && records == 2);
    const RecordedView &view = recordedViews[recordingFrame];
    assert(view.startEye[1] == 8 && view.endEye[2] == 7 && view.endTarget[0] == 4);
    assert(view.focalLength == 75 && !recordedViews[0].focalLength);

    sessionHost = 0;
    viewPlaybackFrame = recordingFrame;
    recordingFrame = 0;
    playbackPaused = jointPlayback = 1;
    secondaryCamera->focalLength = 22;
    app.render();
    assert(viewports[2].centerX == 2208 && viewports[2].centerY == 2048);
    assert(secondaryCamera->focalLength == 75 && secondaryCamera->eye.x == 15);
    assert(secondaryCamera->target.z == 14 && secondaryCamera->eye.w == 1);
    assert(paused && mist == 1 && records == 2 && pulses == 2 && !first);
    assert(order == "ltamifvdowcshqx");
    playbackPaused = jointPlayback = 0;
    secondaryCamera->focalLength = 22;
    app.render();
    assert(!paused && !mist && renderFrame == (unsigned)presents && tasks == presents);
}
