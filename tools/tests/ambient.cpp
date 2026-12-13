#include "ambient_sound.h"
#include "audio_path.h"
#include "camera_control.h"
#include "character.h"
#include "fade.h"
#include "mission_event.h"
#include "test_vectors.h"
#include <cassert>
#include <cstring>

short currentStage;
Actor *playerActors[2];
int ambienceDepth;
static Actor player;
StageActors stageActors;
CameraController *cameraControllers[2];
unsigned heldButtons[2];
GameAudio *gameAudio;
static AmbientCue cues[3];
static int cueCount, fade, suspended, complete, cameraEvents;
static Camera camera;
static CameraController controller;
static unsigned char *cameraDone;
static ApiVector3 listenerPosition, listenerDirection;
static RiverSound rivers[12];
static HiveSound hives[2];
static int riverCount, hiveCount, stopped, fixedEffects, placedEffects;
static int resets, updates, destroyed;
static bool activeArea;
static unsigned short soundId, lastLevel;
static Vec4 location;

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    Task *task;
    if (priority == 32000) {
        assert(cueCount < 3 && size == sizeof(AmbientCue));
        assert((currentStage == 3 && !std::strcmp(name, "03:02")) ||
               (currentStage == 4 && !std::strcmp(name, "04:WF")) ||
               (currentStage == 17 && !std::strcmp(name, "17:00")));
        cues[cueCount] = {};
        cues[cueCount].update = callback;
        return &cues[cueCount++];
    }
    assert(priority == 1);
    if (!std::strcmp(name, "SEriv")) {
        assert(callback == updateRiverSound && size == sizeof(RiverSound) && riverCount < 12);
        task = &rivers[riverCount++];
    } else {
        assert(!std::strcmp(name, "BeeHi") && callback == updateHiveSound);
        assert(size == sizeof(HiveSound) && hiveCount < 2);
        task = &hives[hiveCount++];
    }
    task->update = callback;
    return task;
}
void destroyTask(Task *task) { ++destroyed; task->update = 0; }
void stopStageAmbience() { ++stopped; }
ApiVector3::ApiVector3(float x, float y, float z) : x(x), y(y), z(z) {}
ApiVector3 ApiVector3::operator-(const ApiVector3 &other) const
{
    return ApiVector3(x - other.x, y - other.y, z - other.z);
}
TrackCache::TrackCache() {}
TrackCache::~TrackCache() {}
EffectSlot::EffectSlot() {}
GameAudio::GameAudio() : listener(0) {}
void GameAudio::setListener(int value) { listener = value; }
void GameAudio::moveListener(const ApiVector3 &value) { ::listenerPosition = value; }
void GameAudio::turnListener(const ApiVector3 &front, const ApiVector3 &up)
{
    assert(up.y == -1);
    listenerDirection = front;
}
void startCameraEvent(int id, int shot, unsigned char *done, Vec4 *eye, unsigned char skip)
{
    assert(!id && shot == 1 && !*done && eye == &ambientCameraEye && skip);
    cameraDone = done;
    ++cameraEvents;
}
void endCameraEvent(int id) { assert(!id); --cameraEvents; }
void startFade(int frames, FadeMode mode) { assert(frames == 60); fade = mode; }
int fadeComplete() { return complete; }
void setGameplaySuspension(short value) { suspended = value; }
int randomBelow(int n) { assert(n == 2); return 1; }
signed char areaIsActive(const Vec4 *, int *) { return activeArea; }
int resetAmbientChannel(unsigned short channel)
{
    assert(channel >= 19 && channel <= 22);
    ++resets;
    return 1;
}
int setAmbientLevels(unsigned short channel, unsigned short left, unsigned short right)
{
    assert(left == right && channel >= 19 && channel <= 22);
    ++updates;
    lastLevel = left;
    return 1;
}
int playFixedEffect(unsigned short id, unsigned short channel, unsigned short left, unsigned short right)
{
    assert(channel == 22 && left == right);
    lastLevel = left;
    soundId = id;
    ++fixedEffects;
    return 1;
}
float playLocatedSound(int sound, SoundLocations *positions, int *left, int *right)
{
    assert(!*left && !*right);
    location = positions->source;
    soundId = sound;
    ++placedEffects;
    return distanceXYZ(&location, &positions->listener);
}

static void begin(int stage, int category)
{
    currentStage = stage;
    player.category = category;
    riverCount = hiveCount = cueCount = stopped = destroyed = fixedEffects = placedEffects = 0;
    resets = updates = 0;
    setGameMode(InMission);
    frameTimers[SessionFrames] = 120;
    startAmbientSounds();
}

static void end()
{
    stopAmbientSounds();
    assert(!ambientCount && stopped == 1);
    for (auto *sound : ambientSounds)
        assert(!sound);
    for (int i = 0; i < riverCount; ++i)
        rivers[i].update(rivers + i);
    for (int i = 0; i < hiveCount; ++i)
        hives[i].update(hives + i);
    for (int i = 0; i < cueCount; ++i)
        if (cues[i].update)
            cues[i].update(cues + i);
    assert(!ambientCount && destroyed == riverCount + hiveCount + cueCount);
}

static void checkSources()
{
    begin(0, Tesshu);
    assert(ambientCount == 12 && resets == 4);
    for (const auto &river : rivers) {
        assert(river.delay == 10800 && river.active && river.group == 17);
        assert(river.end.x <= river.start.x && river.end.z <= river.start.z);
        assert(river.update == river.alternate);
    }
    assert(!rivers[3].ownsChannel && rivers[3].channel == 22);
    end();
    assert(resets == 8);
    begin(3, Tesshu);
    assert(cueCount == 1 && ambientCount == 6 && hives[1].delay == 10800);
    assert(!hives[0].ownsChannel && hives[1].ownsChannel);
    end();
    begin(3, 4);
    assert(!cueCount && hives[0].delay == 10);
    end();
    begin(4, Rikimaru);
    assert(cueCount == 3 && riverCount == 3);
    end();
    begin(17, Ayame);
    assert(cueCount == 1 && cues[0].update == updateStage17Sound);
    end();
    AmbientSound slots[17] = {};
    for (int i = 0; i < 16; ++i)
        assert(registerAmbient(&slots[i]) == i && slots[i].position.w == 1);
    assert(registerAmbient(&slots[16]) == -1 && ambientCount == 16);
    unregisterAmbient(&slots[7]);
    assert(registerAmbient(&slots[16]) == 7 && ambientCount == 16);
    stopAmbientSounds();
    assert(!slots[16].active && slots[7].active);
}

static void checkLevels()
{
    unsigned short left, right;
    Vec4 a = {0, 0, 0, 1}, b = {8, 0, 0, 1}, p = {4, 3, 0, 1}, out;
    assert(nearestRiverPoint(&out, &p, &a, &b) == 3 && out.x == 4);
    p.x = -4;
    assert(nearestRiverPoint(&out, &p, &a, &b) == 5 && out.x == 0);
    p.x = 12;
    assert(nearestRiverPoint(&out, &p, &a, &b) == 5 && out.x == 8);
    pointLevels(&left, &right, &p, &b, 2);
    assert(left == MaxVolume - 50 && left == right);
    pointLevels(&left, &right, &p, &b, -1);
    assert(left == MaxVolume && left == right);
    p.x = 1500;
    p.y = 0;
    assert(playPointSound(1, &p, &a) == 1);
    p.x = 1501;
    assert(playPointSound(1, &p, &a) == -1);
    playPlayerSoundAt(2, &left, &right, &p);
    assert(!left && !right && soundId == 2);
}

static void checkRiver()
{
    begin(1, Rikimaru);
    RiverSound &river = rivers[0];
    player.position = {7200, -1190, -19000, 1};
    int &frame = frameTimers[SessionFrames];
    frame += 9;
    river.update(&river);
    assert(!fixedEffects);
    ++frame;
    river.update(&river);
    assert(river.phase == 1 && fixedEffects == 1 && lastLevel == MaxVolume && soundId == 3827);
    player.position.x += 500;
    frame += 6;
    river.update(&river);
    assert(!updates);
    ++frame;
    river.update(&river);
    assert(updates == 1 && lastLevel == MaxVolume - 3000);
    frame += 193;
    river.update(&river);
    assert(placedEffects == 1 && location.x == 7200 && location.z == -19000);
    player.position.x += 1800;
    frame += 200;
    river.update(&river);
    assert(!river.phase && river.delay == 1 && lastLevel == 1);
    ++frame;
    river.update(&river);
    assert(river.delay == 180);
    changeGameMode(InCutscene);
    river.update(&river);
    assert(!river.delay);
    end();
}

static void checkHive()
{
    begin(6, Ayame);
    HiveSound &hive = hives[0];
    player.position = hive.position;
    hive.update(&hive);
    assert(hive.delay == 180 && !hive.phase);
    activeArea = true;
    frameTimers[SessionFrames] += 180;
    hive.update(&hive);
    assert(placedEffects == 1 && soundId == 3829 && hive.phase == 1);
    frameTimers[SessionFrames] += 110;
    hive.update(&hive);
    assert(placedEffects == 2 && updates == 1 && lastLevel == MaxVolume);
    player.position.x += 1001;
    frameTimers[SessionFrames] += 110;
    hive.update(&hive);
    assert(!hive.phase && hive.delay == 1 && placedEffects == 2);
    end();
}

static void checkStageCues()
{
    begin(4, Ayame);
    AmbientCue &sound = cues[0];
    assert(sound.channel == 22 && cues[2].channel == 20 && sound.alternate == sound.update);
    player.position = sound.position;
    int &frame = frameTimers[SessionFrames];
    sound.update(&sound);
    assert(sound.phase == 1 && soundId == 3132 && placedEffects == 1);
    frame += 100;
    player.position.x += 2001;
    for (int i = 0; i < 15; ++i)
        sound.update(&sound);
    assert(sound.phase == 1 && placedEffects == 2);
    sound.update(&sound);
    assert(!sound.phase);
    end();

    begin(17, Rikimaru);
    player.position = sound.position;
    stageActors.alertLevel = 1;
    sound.update(&sound);
    assert(soundId == 3554 && location.x == 2200 && sound.phase == 1);
    for (int i = 0; i <= 600; ++i)
        sound.update(&sound);
    assert(sound.active);
    sound.update(&sound);
    assert(!sound.active);
    end();
    begin(17, Rikimaru);
    stageActors.alertLevel = 2;
    sound.update(&sound);
    assert(!sound.active && !placedEffects);
    end();
}

static void checkCameraSound()
{
    begin(3, Rikimaru);
    AmbientCue &sound = cues[0];
    controller.camera = &camera;
    cameraControllers[0] = &controller;
    camera.eye = {10, 20, 30, 1};
    camera.target = {110, 20, 30, 1};
    player.position = sound.position;
    player.position.x += 1901;
    sound.update(&sound);
    assert(!sound.phase && !suspended);
    --player.position.x;
    sound.update(&sound);
    assert(sound.phase == 1 && suspended && cameraEvents && gameAudio->listener == 3);
    ambientCameraEye = sound.source;
    sound.update(&sound);
    assert(listenerPosition.x == -10 && listenerDirection.x == -1);
    assert(sound.playing && soundId == 3118 && sound.left == MaxVolume);
    *cameraDone = 1;
    stageActors.groupActive[1] = 1;
    sound.update(&sound);
    assert(!gameAudio->listener && !stageActors.groupActive[1] && fade == ToBlack);
    frameTimers[SessionFrames] += 11;
    sound.update(&sound);
    assert(suspended && sound.left == MaxVolume - 0x500);
    complete = 1;
    sound.update(&sound);
    assert(!suspended && !cameraEvents && fade == FromBlack && sound.update == updateStage3Sound);
    player.position = sound.position;
    sound.update(&sound);
    assert(sound.phase == 1 && sound.left && sound.right);
    frameTimers[SessionFrames] += 440;
    sound.update(&sound);
    assert(placedEffects == 3);
    stageActors.hitFlags = 1;
    for (int i = 0; i < 16 && sound.active; ++i)
        sound.update(&sound);
    assert(!sound.active && !sound.left && !sound.right);
    end();
}

int main()
{
    GameAudio audio;
    gameAudio = &audio;
    playerActors[0] = &player;
    checkLevels();
    checkSources();
    checkRiver();
    checkHive();
    checkStageCues();
    checkCameraSound();
}
