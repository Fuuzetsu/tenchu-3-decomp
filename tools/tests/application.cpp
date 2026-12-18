#include "application.h"
#include "fixture_queue.h"
#include "input.h"
#include "model_frame.h"
#include "movie.h"
#include "projection.h"
#include "screen.h"
#include "task.h"
#include "texture_cache.h"
#include <cassert>
#include <cstring>

void gameEntry();
extern SpritePacket *spriteBuffer;
extern SpritePacket spritePackets[256];
int modelPacketBank;
Matrix4 identity;
IntVec4 clipMin, clipMax;
TextureCache textureCache;
FileQueue fileQueue;
DrawQueue drawQueue;
ArchiveIndex stageArchive;
static int runCount, created, queries, cleared, warnings, audioStarted, requests;
static int createResult;
static unsigned states[256], stages[16];

PlatformApplication::PlatformApplication() : device(&created) {}
int PlatformApplication::initialize() { return 0; }
int PlatformApplication::update() { return 0; }
int PlatformApplication::render() { return 0; }
int PlatformApplication::cleanup() { return 0; }
int GameApplication::render() { return 0; }
int PlatformApplication::create()
{
    ++created;
    assert(interval == 0x80000001 && multisampling == 0x41021 && presentFlags == 256);
    auto *app = static_cast<GameApplication *>(this);
    assert(app->activePort == &combined && app->black == 0 && app->white == 255);
    return createResult < 0 ? createResult : initialize();
}
void PlatformApplication::run() { ++runCount; }

void setWarning(int warning) { warnings = warning; }
extern "C" unsigned XGetLaunchInfo(unsigned *type, LaunchData *data)
{
    assert(type == &launchType && data == &launchData);
    *type = 4;
    return 0;
}
void queryOnlineState() { ++queries; }
extern "C" int Clear(unsigned, const void *, unsigned flags, unsigned color, float depth, unsigned)
{
    assert(flags == 0xf1 && !color && depth == 1);
    return ++cleared;
}
extern "C" void SetFlickerFilter(unsigned strength) { assert(strength == 1); }
extern "C" void SetSoftDisplayFilter(int enable) { assert(!enable); }
extern "C" void SetGammaRamp(unsigned flags, const GammaRamp *ramp)
{
    assert(flags == 2 && (ramp == &normalRamp || ramp->blue[77] == 77));
}
extern "C" void configureD3dx(unsigned value) { assert(value == 1); }
extern "C" int SetStageState(unsigned slot, StageState state, unsigned value)
{
    assert(!slot);
    stages[state] = value;
    return 0;
}
extern "C" int SetRenderState(RenderState state, unsigned value) { states[state] = value; return 0; }
extern "C" void initMaterial(struct DeviceMaterial *, float, float, float, float) {}
extern "C" void initDeviceLight(struct DeviceLight *, unsigned, float, float, float) {}
extern "C" int SetMaterial(const DeviceMaterial *) { return 0; }
extern "C" int SetLight(unsigned, const DeviceLight *) { return 0; }
extern "C" int LightEnable(unsigned, int) { return 0; }
void initWarningTexture() {}
void initScreenCapture() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
DrawQueue::DrawQueue() {}
ArchiveIndex::ArchiveIndex() {}
ArchiveIndex::~ArchiveIndex() {}
void FileQueue::init(BlockPool *memory) { pool = memory; }
void TextureCache::open(void *device, const char *name)
{
    assert(device == &created && !strcmp(name, "D:\\Media\\t.con"));
}
int ArchiveIndex::loadIndex(const char *name, BlockPool *memory)
{
    assert(memory == fileQueue.pool && !strcmp(name, "D:\\Media\\g.con"));
    return 1;
}
void initializeSaveState() {}
void initLanguages() {}
int resetText() { return 0; }
void initCameras() {}
int initInput() { return 0; }
void initAudio() { ++audioStarted; }
int initMusic() { assert(audioStarted == 1); return 0; }
void initModelDrawList() {}
void resetModelResources() {}
void identityMatrix(Matrix4 *out) { assert(out == &identity); }
void updatePauseTask(void *) {}
void createMission(short mode, short option) { assert(!mode && !option && taskCount == 3); }
void clearCameraControllers() {}
void resetEffectQueue() {}
void initResourceReads(int, int, int) { ++requests; }

ControllerPort controllerPorts[4];
int onlineEnabled, sessionConnected, sessionHost;
ApiMatrix firstViewMatrix, secondViewMatrix, firstProjection, secondProjection, firstOrtho, secondOrtho;
ProjectionSettings viewports[3];
static Camera first, second;
Camera *primaryCamera = &first, *secondaryCamera = &second;
static unsigned views, projections, orthos, transforms, feedbacks, stops;
static float expectedWidth;
static MovieDecoder decoder;

void pollResourceReads() {}
void clearRecordedEffects() {}
int releaseStartupResources() { return 1; }
ApiVector3::ApiVector3() {}
ApiVector3::ApiVector3(float x, float y, float z) : x(x), y(y), z(z) {}
extern "C" ApiMatrix *apiView(ApiMatrix *out, const ApiVector3 *eye,
                               const ApiVector3 *target, const ApiVector3 *up)
{
    assert(!up->x && up->y == 1 && !up->z);
    bool primary = out == (ApiMatrix *)&firstViewMatrix;
    assert(eye->x == (primary ? 11 : 16) && eye->y == -10 && eye->z == 2);
    assert(target->y == -20 && target->z == 9);
    views |= primary ? 1 : 2;
    return out;
}
extern "C" ApiMatrix *apiPerspectiveOffCenter(ApiMatrix *out, float left, float right,
                                               float bottom, float top, float nearZ, float farZ)
{
    assert(-left == right && -bottom == top && right == expectedWidth / 4 && top == 120);
    assert(nearZ == 20 && farZ == 4000);
    projections |= out == (ApiMatrix *)&firstProjection ? 1 : 2;
    return out;
}
extern "C" ApiMatrix *apiOrtho(ApiMatrix *out, float width, float height, float nearZ, float farZ)
{
    assert(width == expectedWidth && height == 480 && nearZ == 20 && farZ == 4000);
    orthos |= out == (ApiMatrix *)&firstOrtho ? 1 : 2;
    return out;
}
extern "C" int SetTransform(TransformSlot slot, const Matrix4 *matrix)
{
    assert(slot == ProjectionSlot && matrix == &firstProjection);
    ++transforms;
    return 0;
}
extern "C" unsigned XInputSetState(void *handle, ControllerFeedback *feedback)
{
    assert(feedback == &((ControllerPort *)handle)->feedback);
    ++feedbacks;
    return 0;
}

MovieRect::operator float *() { return &left; }
int openStreamedMovie(const char *path)
{
    assert(path == storyMovies[1]);
    movieDecoder = &decoder;
    movieStopped = movieStreaming = 0;
    return 1;
}
void MovieDecoder::stop() { ++stops; }
void MovieDecoder::close() {}
int MovieDecoder::nextFrame(Surface *, unsigned *result, unsigned *)
{
    *result = stops ? 2 : 1;
    return 0;
}
extern "C" unsigned releaseGraphicsResource(void *) { return 0; }
extern "C" int GetSurfaceLevel(Texture *, unsigned, Surface **surface) { *surface = nullptr; return 0; }
extern "C" int GetOverlappedResult(int, void *, unsigned *, int) { return 1; }
extern "C" int CloseHandle(int) { return 1; }
extern "C" void XPhysicalFree(void *) {}
static float captureWidth;
void setCaptureSize(float w, float h)
{
    assert(w == 640 || w == 1280);
    assert(h * 8 == w * 3);
    captureWidth = w;
}

static void checkUpdate()
{
    GameApplication app;
    app.ports = controllerPorts;
    app.combined = {};
    first.eye = {10, 12, 2};
    second.eye = {15, 12, 2};
    first.target = second.target = {0, 22, 9};
    unsigned slot = 0;
    for (auto &viewport : viewports) {
        viewport.focalLength = 40;
        viewport.nearPlane = 20;
        viewport.farPlane = 4000;
        viewport.centerY = 2050;
        viewport.centerX = slot == 0 ? 2049 : slot == 1 ? 1889 : 2209;
        ++slot;
    }
    auto frame = [&](unsigned expected, float width) {
        views = projections = orthos = transforms = 0;
        expectedWidth = width;
        assert(!app.update());
        assert(views == expected && projections == expected && orthos == expected);
        assert(transforms == (expected == 1));
    };
    frame(1, 640);
    gameFlags = SplitScreen;
    app.ports[1].handle = &app.ports[1];
    app.ports[3].handle = &app.ports[3];
    app.ports[3].buttons = Start;
    playerPort[0] = 1;
    leftMotor[0] = 0.5f;
    rightMotor[1] = 1;
    app.ports[3].feedback.status = 997;
    frame(3, 320);
    assert(app.controllerCount == 2 && app.activePort == &app.ports[3] && playerPort[1] == 3);
    assert(feedbacks == 1 && app.ports[1].feedback.left == 32767);
    app.ports[3].feedback.status = 0;
    onlineEnabled = sessionConnected = sessionHost = 1;
    frame(3, 640);
    assert(!app.controllerCount && feedbacks == 1);
    sessionHost = 0;
    frame(2, 640);
    sessionConnected = 0;
    gameFlags = Timing50Hz;
    storyMovie = 2;
    frame(1, 640);
    assert(storyMoviePlaying && captureWidth == 640 && movieInfo.rate == 25);
    assert(feedbacks == 2 && app.ports[3].feedback.right == 65535);
    app.combined.pressed = Start;
    frame(1, 640);
    assert(stops == 1 && !storyMoviePlaying && !storyMovie && captureWidth == 1280);
}

int main()
{
    playerPort[0] = 2;
    leftMotor[1] = rightMotor[0] = 1;
    warnings = 2;
    createResult = -1;
    gameEntry();
    assert(created == 1 && !runCount && !requests && !cleared);
    assert(launchType == 4 && queries == 1 && !warnings);
    assert(playerPort[0] == UnassignedPort && playerPort[1] == UnassignedPort);
    assert(!leftMotor[1] && !rightMotor[0]);

    createResult = 0;
    gameFlags = ~0u;
    gameEntry();
    assert(created == 2 && runCount == 1 && requests == 1 && cleared == 1);
    assert(taskHead->next->alternate == updatePauseTask && taskHead->next->group == 1);
    assert(!strcmp(taskHead->next->name, "PAUS"));
    assert(!gameFlags && spriteBuffer == spritePackets && frameBlend == 64);
    assert(clipMin.x == 0x5300 && clipMax.y == 0xa120 && clipMax.w == 0x489c4000);
    assert(stages[ColorOp] == Modulate && states[DepthEnable] && states[AlphaBlendEnable]);
    assert(normalRamp.red[100] == 130 && normalRamp.blue[200] == 255);
    assert(invertedRamp.green[0] == 95 && !invertedRamp.red[96]);
    assert(movieStopped && movieFrameIndex == -1 && !storyMovie && !storyMoviePlaying);
    checkUpdate();
}
