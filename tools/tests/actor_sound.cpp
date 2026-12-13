#include "actor_events.h"
#include "actor_sound.h"
#include "audio_path.h"

GameAudio *gameAudio;
Actor *playerActors[2];
short currentStage;
static const AudioEnvironment *room;
static unsigned records, centered, placed;
static unsigned short recorded, played;
static Vec4 point;

ApiVector3::ApiVector3() {}
ApiVector3::ApiVector3(float x, float y, float z) : x(x), y(y), z(z) {}
TrackCache::TrackCache() {}
TrackCache::~TrackCache() {}
EffectSlot::EffectSlot() {}
GameAudio::GameAudio() : listenerPosition(0, 0, 0), listener(0) {}
void GameAudio::setEnvironment(const AudioEnvironment &settings) { room = &settings; }

void recordEffect(unsigned short id, unsigned source)
{
    recorded = id;
    ++records;
}

SoundEffect *GameAudio::startEffect(unsigned short sound, bool loop, bool spatial)
{
    assert(!loop && spatial);
    played = sound;
    ++centered;
    return nullptr;
}

SoundEffect *GameAudio::startAt(unsigned short sound, float x, float y, float z, bool loop, bool spatial)
{
    assert(!loop && spatial);
    played = sound;
    ++placed;
    point = {x, y, z};
    return nullptr;
}

static void checkRooms()
{
    struct Region {
        short stage;
        float minX, maxX, minZ, maxZ, minY;
    };
    const Region regions[] = {
        {0, 200, 1700, -11901, -7854, -1300},
        {0, 3200, 6500, -2050, -100, -1600},
        {0, 8400, 9600, -7400, -4660, -800},
        {1, 6600, 10210, -17210, -13110, -1500}
    };
    for (const auto &r : regions) {
        currentStage = r.stage;
        float x = r.minX + 1, y = r.minY + 1, z = r.minZ + 1;
        Vec4 inside = {x, y, z};
        Vec4 boundary[] = {{r.minX, y, z}, {r.maxX, y, z}, {x, y, r.minZ},
                           {x, y, r.maxZ}, {x, r.minY, z}};
        reverbPlayers = 2;
        for (auto &edge : boundary) {
            updateReverb(1, &inside);
            assert(reverbPlayers == 3 && room == (r.stage ? &defaultRoom : &pipeRoom));
            updateReverb(1, &edge);
            assert(reverbPlayers == 2 && room == &dryRoom);
        }
    }
    Vec4 position = {};
    for (short stage = -1; stage <= 14; ++stage) {
        currentStage = stage;
        updateReverb(2, &position);
        bool wet = stage == 4 || stage == 10 || stage == 12 || stage == 13;
        assert(reverbPlayers == (wet ? 2 : 0) && room == (wet ? &defaultRoom : &dryRoom));
    }
    currentStage = 13;
    position.y = -290;
    updateReverb(1, &position);
    assert(!reverbPlayers && room == &dryRoom);
}

int main()
{
    GameAudio audio;
    gameAudio = &audio;
    checkRooms();
    Actor first = {}, second = {};
    CollisionBody source = {};
    reverbPlayers = 3;
    playActorSound(1020, &source);
    assert(!reverbPlayers && records == 1 && !centered && !placed);
    unsigned short mask;
    first.position.y = 300;
    second.position.y = -300;
    playerActors[1] = &second;
    assert(nearestListener(&mask, &source.position) == &second && mask == 2);
    playerActors[0] = &first;
    assert(nearestListener(&mask, &source.position) == &first && mask == 1);
    assert(reverbPlayers == 1 && room == &dryRoom);
    second.position.y = -299;
    assert(nearestListener(&mask, &source.position) == &second && mask == 2);

    source.category = 4;
    playActorSound(1020, &source);
    assert(recorded == 1020 && played == 2020 && centered == 1);
    playerActors[1] = nullptr;
    playActorSound(1000, &source);
    assert(played == 1000);
    playActorSound(2000, &source);
    assert(played == 2000);
    source.category = 5;
    playActorSound(1020, &source);
    assert(played == 1020);
    playActorSound(1020, &first);
    assert(played == 1020 && placed == 1 && point.y == 300);

    audio.listenerPosition.x = -10;
    source.position.x = 190;
    playActorSound(1, &source);
    assert(played == 1 && placed == 2 && point.x == -190);
    source.position.x = 1510;
    playActorSound(2, &source);
    assert(placed == 3 && played == 2);
    source.position.x++;
    playActorSound(3, &source);
    assert(placed == 3 && played == 2);
    audio.setListener(2);
    audio.setDistanceOnly(true);
    assert(audio.listenerMode() == 2 && audio.distanceOnly);
    playActorSound(4, &source);
    assert(placed == 4 && played == 4);
    source.position = {10, 3000, 100};
    playActorSound(5, &source);
    assert(placed == 4 && played == 5 && centered == 5);
}
