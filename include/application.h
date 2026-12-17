#pragma once

#include "controller.h"
#include "screen.h"

struct LaunchData {
    unsigned reason, context, target, parameter;
    unsigned char payload[3056];
};

extern unsigned launchType;
extern LaunchData launchData;

// Only the layout and calls needed by the derived game application.
class PlatformApplication {
public:
    unsigned width, height, format, backBuffers;
    unsigned multisampling, swapEffect, window, windowed;
    unsigned autoDepth, depthFormat, presentFlags, refresh, interval;
    unsigned reserved38[4];
    void *graphics, *device;
    struct Surface *backBuffer, *depthBuffer;
    unsigned char timing[0x4c];
    ControllerPort *ports;
    ControllerPort combined;

    PlatformApplication();
    int create();
    void run();
    void warningLoop(int error);
    virtual int initialize();
    virtual int update();
    virtual int render();
    virtual int cleanup();
};

class GameApplication : public PlatformApplication {
public:
    int controllerCount;
    ControllerPort *activePort;
    GammaRamp movieRamp;
    float black, white;

    GameApplication();
    int initialize();
    int update();
    int render();
};

void queryOnlineState();
extern PlatformApplication *activeApplication;

extern signed char storyMovie;
extern short storyMoviePlaying;
void initializeSaveState();
void initializeDrawing();
void updatePauseTask(void *task);
void createMission(short idleSeconds, short limitSeconds);
