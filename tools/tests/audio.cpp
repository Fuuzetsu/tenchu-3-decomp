#include "audio_api.h"
#include "block_pool.h"
#include "file_api.h"
#include "stage.h"
#include <algorithm>
#include <cassert>
#include <cstring>
#include <string>
#include <vector>

using std::string;
using std::vector;

// Stub the two library objects and all platform file operations in memory.
static vector<TrackEntry> entries;
static vector<string> removed, patterns;
static string name, folder, language, samples, indexName;
static int releases, searchStep, closes, requests, opens, streamReleases;
static bool readyFlag;
static MediaArchive *source;
static SoundBank *opened;
static unsigned short mapping[] = {3002, 3001};
static MusicStream music;

Actor *playerActors[2];
static int lockDepth, maxDepth, positionWrites, orientationWrites, environments;
static int channelCount, level, calls, spatialChanges, buffers;
static float sourceX, sourceY, sourceZ;
static MixLevel channels[7];
static SoundEffect effect;
static unsigned now;

ApiVector3::ApiVector3() {}
ApiMatrix::ApiMatrix() {}
ApiVector3::ApiVector3(float x, float y, float z) : x(x), y(y), z(z) {}
ApiVector3::operator const float *() const { return &x; }
int ApiVector3::operator!=(const ApiVector3 &v) const
{
    return x != v.x || y != v.y || z != v.z;
}
float apiLength3(const ApiVector3 *v)
{
    return __builtin_sqrtf(v->x*v->x + v->y*v->y + v->z*v->z);
}
float fabs(float value) { return __builtin_fabsf(value); }
float log10(float value) { return __builtin_log10f(value); }
unsigned sessionMilliseconds() { return now; }
int AudioMixer::setMusicLevel(int) { return 0; }
int MusicStream::stop() { return 0; }

extern "C" void RtlInitializeCriticalSection(void *lock) { assert(lock); }
extern "C" void RtlEnterCriticalSection(void *)
{
    ++lockDepth;
    maxDepth = std::max(maxDepth, lockDepth);
}
extern "C" void RtlLeaveCriticalSection(void *) { assert(lockDepth-- > 0); }
extern "C" int setDevicePosition(void *, float, float, float, unsigned mode)
{
    assert(mode == 1);
    return ++positionWrites;
}
extern "C" int setDeviceOrientation(void *, float, float, float, float x, float y, float z,
                                     unsigned mode)
{
    assert(!x && y == -1 && !z && mode == 1);
    return ++orientationWrites;
}
extern "C" int setDeviceEnvironment(void *, const AudioEnvironment *settings, unsigned mode)
{
    assert(settings->parameters[11] == 123 && mode == 1);
    return ++environments;
}

static void capture(const MixBins *bins)
{
    assert(lockDepth && bins->count <= 7);
    channelCount = bins->count;
    std::copy_n(bins->levels, channelCount, channels);
}
extern "C" int mixBuffer(void *, MixBins *bins)
{
    capture(bins);
    return 0;
}
extern "C" int routeBuffer(void *, MixBins *bins)
{
    capture(bins);
    ++spatialChanges;
    return 0;
}
extern "C" int setBufferMinDistance(void *, float value, unsigned mode)
{
    assert(lockDepth && value == 300 && mode == 1);
    return ++calls;
}
extern "C" int setBufferMaxDistance(void *, float value, unsigned mode)
{
    assert(lockDepth && value == 1000 && mode == 1);
    return ++calls;
}
extern "C" int setBufferRolloff(void *, float value, unsigned mode)
{
    assert(lockDepth && value == 1 && mode == 1);
    return ++calls;
}
extern "C" int setBufferVolume(void *, int volume)
{
    level = volume;
    return 0;
}
extern "C" int setBufferPosition(void *, float x, float y, float z, unsigned mode)
{
    assert(lockDepth && mode == 1);
    sourceX = x;
    sourceY = y;
    sourceZ = z;
    return ++buffers;
}
int SoundBank::getSound(SoundEffect **out, unsigned sample, AudioScene *scene)
{
    assert(sample == 78 && scene == gameAudio->scene);
    *out = &effect;
    return 0;
}
void SoundEffect::play(bool loop, int flags)
{
    assert(!loop && !flags);
    playFlag = true;
}
BlockPool resourcePool;

AudioPath::AudioPath() { storage[0] = 0; }
AudioPath::AudioPath(const char *text) { *this = text; }
AudioPath::~AudioPath() {}
const char *AudioPath::c_str() { return (const char *)storage; }
AudioPath &AudioPath::operator=(const char *text)
{
    assert(strlen(text) < sizeof(storage));
    strcpy((char *)storage, text);
    return *this;
}
AudioPath &AudioPath::operator=(const AudioPath &other)
{
    return *this = (const char *)other.storage;
}
AudioPath operator+(const AudioPath &prefix, const char *text)
{
    return AudioPath((string((const char *)prefix.storage) + text).c_str());
}

TrackIterator::TrackIterator(TrackEntry *entry) : item(entry) {}
TrackEntry &TrackIterator::operator*() const { return *item; }
bool TrackIterator::operator!=(const TrackIterator &other) const { return item != other.item; }
TrackIterator TrackCache::begin() { return entries.data(); }
TrackIterator TrackCache::end() { return entries.data() + entries.size(); }
TrackEntry &TrackCache::operator[](unsigned i) { return entries.at(i); }
unsigned TrackCache::size() const { return entries.size(); }
TrackIterator TrackCache::erase(TrackIterator it)
{
    auto i = it.item - entries.data();
    entries.erase(entries.begin() + i);
    return entries.data() + i;
}
void TrackCache::push_back(const TrackEntry &entry) { entries.push_back(entry); }
TrackIterator findTrack(TrackIterator first, TrackIterator last, const TrackEntry &entry)
{
    return std::find(first.item, last.item, entry);
}

extern "C" int DeleteFileA(const char *path)
{
    removed.push_back(path);
    return 1;
}
extern "C" int FindFirstFileA(const char *pattern, FindData *result)
{
    patterns.push_back(pattern);
    if (patterns.size() == 2)
        return InvalidHandle;
    searchStep = 0;
    strcpy(result->name, "one.mlp");
    return 11;
}
extern "C" int FindNextFileA(int search, FindData *result)
{
    assert(search == 11);
    strcpy(result->name, "two.mls");
    return !searchStep++;
}
extern "C" int CloseHandle(int search)
{
    assert(search == 11);
    ++closes;
    return 1;
}

ArchiveIndex::ArchiveIndex() {}
ArchiveIndex::~ArchiveIndex() {}
MediaArchive::MediaArchive() {}
MediaArchive::~MediaArchive() {}
void *MediaArchive::readEntry(const char *path, unsigned *)
{
    assert(this == source);
    name = path;
    return mapping;
}
void BlockPool::release(PoolAddress *handle)
{
    assert(handle && *handle == mapping);
    ++releases;
}
void SoundEffect::stop() {}
void SoundBank::open(const char *root, const char *dir, MediaArchive *archive,
                     const char *data, const char *index)
{
    opened = this;
    folder = root;
    language = dir;
    source = archive;
    samples = data;
    indexName = index;
}
bool SoundBank::ready() { return readyFlag; }

static void checkBanks(GameAudio &audio)
{
    SoundBank stage, scene, players[2];
    MediaArchive japanese, english;
    audio.stageBank = &stage;
    audio.sceneBank = &scene;
    audio.playerBanks[0] = &players[0];
    audio.playerBanks[1] = &players[1];
    audio.musicFiles = &japanese;
    audio.voiceFiles = &english;
    SoundEffect sound;
    sound.owner = &stage;
    audio.effects[47].sound = &sound;
    for (int lang = -1; lang <= 7; ++lang) {
        bool jp = lang < 0 || lang == 0 || lang == 2 || lang > 6;
        string dir = jp ? "Japan\\" : "English\\";
        audio.loadStageBank(1, 0, 1, lang);
        assert(!audio.effects[47].active() && !audio.stageMap && audio.stageIndex == 28);
        assert(opened == &stage && source == (jp ? &japanese : &english));
        assert(language == dir && folder == "z:\\" + dir);
        assert(samples == "RSTAGE1_1.mlp" && indexName == "RSTAGE1_1.mls");
        readyFlag = false;
        assert(!audio.stageBankReady() && !audio.stageMap);
        readyFlag = true;
        assert(audio.stageBankReady() && name == dir + "RSTAGE1_1.ext");
        unsigned short id = 0;
        assert(audio.selectBank(3001, &id) == &stage && id == 3002);

        audio.loadSceneBank(1, 1, 0, lang);
        assert(opened == &scene && source == (jp ? &japanese : &english));
        assert(language == (lang == 6 ? "English2\\" : dir) && folder == "z:\\" + language);
        assert(samples == "RST01CUT2.mlp" && indexName == "RST01CUT2.mls");

        audio.loadPlayerBank(105, 1, lang);
        assert(language == dir && folder == "z:\\" + dir);
        assert(opened == &players[1] && source == (jp ? &japanese : &english));
        assert(samples == "PlayYuge.mlp" && indexName == "PlayYuge.mls");
    }
    assert(releases == 8);
    audio.loadSceneBank(7, -1, 3, 1);
    assert(!audio.cut && !audio.stage && !audio.character && samples == "RST00CUT1.mlp");
    static const int indices[] = {12, 11, 0, 0, 10, 9, 7, 6, 8, 14, 13, 0, 4, 4, 15, 3, 5, 14, 16, 17};
    for (int i = 0; i < 20; ++i) {
        audio.loadPlayerBank(86 + i, i & 1 ? -1 : 2, 0);
        assert(audio.playerBankIndex == indices[i] && opened == &players[0]);
    }
    audio.loadPlayerBank(2, 0, 1);
    assert(samples == "PlayTetusyu.mlp");
    audio.clearBankCache();
    assert(closes == 2 && patterns.size() == 3 && patterns[1] == "z:\\English2\\*.*");
    assert(removed.size() == 4 && removed[0] == "z:\\English\\one.mlp");
    assert(removed[3] == "z:\\Japan\\two.mls");
    removed.clear();
}

int MediaArchive::extractFile(const char *file, const char *destination, unsigned offset)
{
    assert(string(destination) == string("z:\\BGM\\") + file && !offset);
    return ++requests >= 2;
}
void AudioMixer::openStream(const char *path, MusicStream **out)
{
    assert(string(path) == "z:\\BGM\\STM5.wma");
    if (++opens > 1)
        *out = &music;
}
void MusicStream::release() { ++streamReleases; }

static void checkTracks(GameAudio &audio)
{
    MediaArchive files;
    AudioMixer mixer;
    audio.musicFiles = &files;
    audio.mixer = &mixer;
    assert(!audio.openTrack(66) && !audio.track && !audio.loadState);
    assert(!audio.pollTrack() && !audio.loadState);
    assert(!audio.pollTrack() && audio.loadState == 1);
    assert(audio.pollTrack() == 1 && audio.pollTrack() == 2 && opens == 2);
    for (int count = 2; count <= 5; ++count) {
        audio.openTrack(0);
        assert(audio.loadState == 1 && entries.size() == 1 && entries[0].plays == count);
        assert(audio.pollTrack() == 1 && requests == 2);
    }
    assert(removed.empty() && streamReleases == 4);
    audio.openTrack(0);
    assert(!audio.loadState && entries[0].plays == 1);
    assert(removed.size() == 1 && removed[0] == "z:\\BGM\\STM5.wma");
    // The same filename can have two distinct cache keys.
    audio.openTrack(63);
    audio.openTrack(1);
    assert(entries.size() == 3 && !audio.loadState && !strcmp(trackNames[1], trackNames[63]));
    entries.erase(entries.begin() + 1, entries.end());
    for (int i = 1; i < 10; ++i)
        audio.openTrack(i);
    audio.openTrack(0);
    assert(entries.front().track == 1 && entries.back().track == 0 && entries.size() == 10);
    audio.openTrack(10);
    assert(entries.front().track == 2 && entries.back().track == 10 && entries.size() == 10);
    assert(removed.size() == 2 && removed.back() == "z:\\BGM\\STM10.wma");
}

static void checkListener()
{
    GameAudio audio = {};
    gameAudio = &audio;
    AudioMixer mixer = {};
    AudioScene scene(&mixer);
    SoundBank common;
    audio.commonBank = &common;
    audio.mixer = &mixer;
    audio.scene = &scene;
    audio.listenerPosition = ApiVector3(0, 0, 0);
    effect.mixer = &mixer;
    effect.buffer = &common;

    Actor actors[2] = {};
    actors[0].position = {3, 4, 0};
    actors[1].position = {-8, 0, 0};
    playerActors[0] = &actors[0];
    playerActors[1] = &actors[1];
    audio.update();
    assert(positionWrites == 1 && orientationWrites == 1 && scene.changed && mixer.pendingChanges);
    assert(scene.position.x == -3 && scene.position.y == 4 && scene.front.z < -0.999f);
    assert(scene.up.y == -1);
    audio.update();
    assert(positionWrites == 1 && orientationWrites == 2);
    audio.listener = 1;
    audio.update();
    assert(scene.position.x == 8 && positionWrites == 2);
    AudioEnvironment room = {};
    room.parameters[11] = 123;
    audio.setEnvironment(room);
    audio.setEnvironment(room);
    assert(environments == 1);

    Vec4 point = {3, -4, 0};
    playPositionSound(79, &point);
    assert(sourceX == -3 && sourceY == -4 && !sourceZ && effect.playing());
    assert(channelCount == 7 && channels[5].channel == 10);
    audio.distanceOnly = true;
    audio.update();
    assert(!scene.position.x && !scene.position.y && scene.front.x == 1);
    audio.startAt(79, 0, 6, 0, false, true);
    assert(!sourceX && sourceY == 2 && !sourceZ);
    audio.listener = 0;
    audio.startAt(79, -3, -4, 0, false, false);
    assert(!sourceY && channelCount == 6 && channels[5].channel == 3);
    audio.listener = 2;
    audio.startAt(79, 10, 0, 0, false, true);
    assert(sourceY == 2);
    playerActors[1] = 0;
    audio.startAt(79, 5, 0, 0, false, true);
    assert(sourceY == 2 && buffers == 4 && calls == 15 && spatialChanges == 5);
    playerActors[0] = 0;
    gameAudio = 0;
}

static void checkMix()
{
    SoundEffect sound = {};
    assert(sound.setPan(0) < 0 && sound.requestStop() < 0 && sound.setMinDistance(1) < 0);
    sound.buffer = &sound;
    assert(sound.setPan(0) < 0);
    sound.setLevel(2);
    assert(!sound.level && !level);
    sound.stereo = true;
    sound.setLevel(0);
    assert(level == -1045);
    sound.setLevel(-7000);
    assert(sound.level == -6400 && level == -6400);
    sound.stereo = false;
    sound.setLevel(-3200);
    assert(level == -602);
    sound.setFadeLevel(-3200);
    assert(level == -1204);
    sound.stereo = true;
    assert(sound.setPan(-6401) < 0 && sound.setPan(6401) < 0);
    assert(!sound.setPan(-1200) && channelCount == 5);
    assert(!channels[0].volume && channels[1].volume == -1200 && channels[4].volume == -2400);
    assert(!sound.setPan(6400) && channels[0].volume == -6400 && !channels[1].volume);
    assert(channels[4].volume == -6400);

    soundCallback(&sound, 0, 0);
    soundCallback(&sound, 1, 1);
    assert(!sound.fading);
    now = 33;
    soundCallback(&sound, 1, 0);
    assert(sound.fading && sound.fadeTime == 200 && !sound.fadeLevel && sound.fadeStart == 33);
    assert(!sound.fade(20) && sound.fadeTime == 200 && !lockDepth && maxDepth == 3);
}

int main()
{
    GameAudio audio = {};
    checkBanks(audio);
    checkTracks(audio);
    checkListener();
    checkMix();
}
