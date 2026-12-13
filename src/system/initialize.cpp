#include "application.h"
#include "audio.h"
#include "debug_text.h"
#include "dialog.h"
#include "effect_queue.h"
#include "file_queue.h"
#include "input.h"
#include "linkage.h"
#include "model_frame.h"
#include "movie.h"
#include "resource.h"
#include "screen.h"
#include "screen_capture.h"
#include "settings.h"
#include "task.h"
#include "texture_cache.h"

DATA_SECTION GammaRamp normalRamp = {};
DATA_SECTION GammaRamp invertedRamp = {};
DATA_SECTION int requestedRamp = 0;
DATA_SECTION int appliedRamp = 0;
DATA_SECTION SpritePacket spritePackets[256] = {};
DATA_SECTION SpritePacket *spriteBuffer = 0;
DATA_SECTION signed char storyMovie = 0;
DATA_SECTION short storyMoviePlaying = 0;

struct DeviceMaterial { unsigned data[18]; };
struct DeviceLight { unsigned data[26]; };
extern "C" {
void __stdcall SetFlickerFilter(unsigned strength);
void __stdcall SetSoftDisplayFilter(int enabled);
void __stdcall configureD3dx(unsigned level);
void initMaterial(DeviceMaterial *material, float red, float green, float blue, float alpha);
void initDeviceLight(DeviceLight *light, unsigned type, float x, float y, float z);
int __stdcall SetMaterial(const DeviceMaterial *material);
int __stdcall SetLight(unsigned index, const DeviceLight *light);
int __stdcall LightEnable(unsigned index, int enable);
}
void clearCameraControllers();

int GameApplication::initialize()
{
    Clear(0, 0, ClearColor | 1, 0, 1.0f, 0);
    SetFlickerFilter(1);
    SetSoftDisplayFilter(0);

    int step;
    float channel;
    for (step = 0; step < 256; ++step) {
        channel = step * 1.3f;
        if (channel > 255)
            channel = 255;
        normalRamp.red[step] = normalRamp.green[step] = normalRamp.blue[step] = (unsigned char)channel;
    }
    requestedRamp = 0;
    appliedRamp = 0;
    for (step = 0; step < 256; ++step) {
        if (step < 160)
            invertedRamp.red[255 - step] = invertedRamp.green[255 - step] = invertedRamp.blue[255 - step] = 0;
        else
            invertedRamp.red[255 - step] = invertedRamp.green[255 - step] = invertedRamp.blue[255 - step]
                = (unsigned char)((step - 160) / 255.0f * 255.0f);
    }
    SetGammaRamp(2, &normalRamp);
    initWarningTexture();
    spriteBuffer = spritePackets;
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    fileQueue.init(&resourcePool);
    initScreenCapture();
    configureD3dx(1);
    textureCache.open(device, "D:\\Media\\t.con");
    stageArchive.loadIndex("D:\\Media\\g.con", &resourcePool);

    SetStageState(0, ColorOp, Modulate);
    SetStageState(0, ColorArg1, UseTexture);
    SetStageState(0, ColorArg2, UseDiffuse);
    SetStageState(0, MagFilter, LinearFilter);
    SetStageState(0, MinFilter, LinearFilter);
    SetRenderState(EdgeAntialias, 1);
    SetRenderState(MultisampleAntialias, 1);
    SetRenderState(DitherEnable, 1);
    SetRenderState(SpecularEnable, 1);
    SetRenderState(DepthEnable, 1);
    SetRenderState(AlphaReference, 1);
    SetRenderState(AlphaFunction, CompareGreaterEqual);
    SetRenderState(AlphaBlendEnable, 1);
    SetRenderState(ColorVertexEnable, 1);
    SetRenderState(SourceBlend, SourceAlpha);
    SetRenderState(DestinationBlend, InverseSourceAlpha);
    SetRenderState(AmbientColor, 0x808080);
    SetRenderState(FogTableMode, 3);
    DeviceMaterial base;
    DeviceLight directional;
    initMaterial(&base, 1, 1, 1, 1);
    SetMaterial(&base);
    initDeviceLight(&directional, 3, 0, -100, 0);
    SetLight(0, &directional);
    LightEnable(0, 1);
    SetRenderState(LightingEnable, 0);

    initializeSaveState();
    initLanguages();
    setGameMode(0);
    initTimers();
    initTasks();
    gameFlags = 0;
    resetText();
    initCameras();
    initInput();
    initAudio();
    initMusic();
    initModelDrawList();
    resetModelResources();
    initializeDrawing();
    drawQueue.initialize();

    Task *pause = createTask(0, 0, 32, "PAUSE");
    pause->group = 1;
    pause->alternate = updatePauseTask;
    createMission(0, 0);
    clearCameraControllers();
    deferredStage.reset();
    remoteEffectCount = 0;
    resetEffectQueue();
    resetMovie();
    storyMovie = 0;
    storyMoviePlaying = 0;
    movieStopRequested = 0;
    forceControllerCheck = 0;
    initResourceReads(0, 0, 0);
    return 0;
}
