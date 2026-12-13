#include "application.h"
#include "file_queue.h"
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
int GameApplication::update() { return 0; }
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
    assert(flags == 2 && ramp == &normalRamp);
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
    assert(movieStopped && overlayFrame == -1 && !storyMovie && !storyMoviePlaying);
}
