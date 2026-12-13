#include "audio_api.h"
#include "mock_mixer_lists.h"
#include "mock_sample_queue.h"
#include "music_decoder.h"
#include "audio_path.h"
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
static string name, folder, language, samples, tailName;
static int releases, searchStep, closes, requests, opens, streamReleases;
static bool readyFlag;
static MediaArchive *source;
static SoundBank *opened;
static unsigned short mapping[] = {3002, 3001};
static AudioMixer musicMixer = {};
static MusicStream music(&musicMixer);

Actor *playerActors[2];
static int lockDepth, maxDepth, positionWrites, orientationWrites, environments;
static int channelCount, level, calls, spatialChanges, buffers;
static float sourceX, sourceY, sourceZ;
static MixLevel channels[7];
static SoundEffect effect;
static unsigned now;
struct TestStream : SoundStream {
    unsigned state, endings;
    vector<unsigned> sizes, contexts;
    unsigned retain() { return 1; }
    unsigned release() { return 0; }
    int getInfo(void *) { return 0; }
    int getStatus(unsigned *flags) { *flags = state; return 0; }
    int process(StreamPacket *packet, StreamPacket *out)
    {
        assert(!out && packet->data && packet->status && !packet->completed);
        sizes.push_back(packet->size);
        contexts.push_back(packet->context);
        *packet->status = 0x8000000a;
        return 0;
    }
    int discontinuity() { ++endings; return 0; }
};

static TestStream deviceStream;
static vector<unsigned> queue;
static vector<AudioRead *> reads;
static AudioReadCallback completion;
static int retirements, flushes, stops;
unsigned SampleQueue::size() const { return queue.size(); }
void SampleQueue::push_back(const unsigned &index) { queue.push_back(index); }
unsigned &SampleQueue::operator[](unsigned i) { return queue.at(i); }
void SampleQueue::pop_front() { queue.erase(queue.begin()); }
int AudioMixer::retireEffect(SoundEffect *) { ++retirements; return 0; }

extern "C" int ReadFileEx(int file, void *, unsigned size, AudioRead *read, AudioReadCallback callback)
{
    assert(size == 512 && !read->completed && !read->offsetHigh);
    if (file == -1)
        return 0;
    reads.push_back(read);
    completion = callback;
    return 1;
}
extern "C" unsigned SleepEx(unsigned delay, int alertable)
{
    assert(!delay && alertable);
    return 0;
}
extern "C" int createSoundStream(void *, StreamDescription *desc, SoundStream **out, void *)
{
    assert(desc->packets == 2 && desc->flags == 16 && desc->format->sampleRate == 11025);
    assert(desc->callback == soundCallback && desc->context && !desc->routing);
    *out = &deviceStream;
    return 0;
}
int testMusicPause(SoundStream *stream, unsigned mode);
void checkMusicStream();
extern "C" int pauseSoundStream(SoundStream *stream, unsigned mode)
{
    if (stream != &deviceStream)
        return testMusicPause(stream, mode);
    assert(stream == &deviceStream && !mode);
    return 0;
}
extern "C" int flushSoundStream(SoundStream *, long long time, unsigned flags)
{
    assert(!time && flags == 1);
    ++flushes;
    return 0;
}
extern "C" int stopSoundStream(SoundStream *, long long time, unsigned flags)
{
    assert(!time && flags == 1);
    ++stops;
    return 0;
}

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
BlockPool resourcePool;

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
SampleList::SampleList() {}
SampleList::~SampleList() {}
SoundBank::SoundBank(AudioMixer *owner) : mixer(owner) {}
int SoundBank::open(const char *root, const char *dir, MediaArchive *archive,
                     const char *data, const char *tail)
{
    opened = this;
    folder = root;
    language = dir;
    source = archive;
    ::samples = data;
    ::tailName = tail;
    return 0;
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
    AudioMixer mixer = {};
    sound.mixer = &mixer;
    sound.buffer = 0;
    sound.owner = &stage;
    audio.effects[47].sound = &sound;
    for (int lang = -1; lang <= 7; ++lang) {
        bool jp = lang < 0 || lang == 0 || lang == 2 || lang > 6;
        string dir = jp ? "Japan\\" : "English\\";
        audio.loadStageBank(1, 0, 1, lang);
        assert(!audio.effects[47].active() && !audio.stageMap && audio.stageIndex == 28);
        assert(opened == &stage && source == (jp ? &japanese : &english));
        assert(language == dir && folder == "z:\\" + dir);
        assert(samples == "RSTAGE1_1.mlp" && tailName == "RSTAGE1_1.mls");
        readyFlag = false;
        assert(!audio.stageBankReady() && !audio.stageMap);
        readyFlag = true;
        assert(audio.stageBankReady() && name == dir + "RSTAGE1_1.ext");
        unsigned short id = 0;
        assert(audio.selectBank(3001, &id) == &stage && id == 3002);

        audio.loadSceneBank(1, 1, 0, lang);
        assert(opened == &scene && source == (jp ? &japanese : &english));
        assert(language == (lang == 6 ? "English2\\" : dir) && folder == "z:\\" + language);
        assert(samples == "RST01CUT2.mlp" && tailName == "RST01CUT2.mls");

        audio.loadPlayerBank(105, 1, lang);
        assert(language == dir && folder == "z:\\" + dir);
        assert(opened == &players[1] && source == (jp ? &japanese : &english));
        assert(samples == "PlayYuge.mlp" && tailName == "PlayYuge.mls");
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
int AudioMixer::openStream(const char *path, MusicStream **out)
{
    assert(string(path) == "z:\\BGM\\STM5.wma");
    if (++opens > 1)
        *out = &music;
    return 0;
}
int AudioMixer::retireStream(MusicStream *) { ++streamReleases; return 0; }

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
    effect.buffer = &deviceStream;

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
    sound.buffer = &deviceStream;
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

static void checkSampleStream()
{
    static_assert(sizeof(SampleHeader) == 36 && sizeof(SampleSlot) == 32);
    SampleHeader header = {40, 512, 4096, {1, 1, 11025, 22050, 2, 16, 0, 18}, 650};
    unsigned char preload[512] = {53}, data[1024] = {};
    AudioSample sample(&header, preload, 3, 512);
    AudioRead read = {};
    unsigned actual = 0;
    assert(sample.info() == &header && sample.byteCount() == 1300);
    assert(sample.read(1, data, 512, &read, &actual) < 0);
    assert(!sample.read(0, data, sizeof(data), &read, &actual));
    assert(actual == 512 && read.completed == actual && data[0] == 53 && reads.empty());
    sample.file = -1;
    assert(sample.read(512, data, 512, &read, &actual) < 0 && !read.completed);
    sample.file = 3;

    SampleSlot slots[2] = {};
    SoundEffect sound = {};
    AudioMixer mixer = {};
    sound.mixer = &mixer;
    sound.sample = &sample;
    sound.data = data;
    sound.slots = slots;
    sound.slotCount = 2;
    sound.chunkSize = 512;
    sound.startGrace = 10;
    assert(!sound.createStream(16));
    assert(!sound.play(false, false) && !sound.canRelease());
    assert(!sound.update() && reads.size() == 1 && reads[0]->offset == 4096);
    assert(deviceStream.sizes.size() == 1 && deviceStream.sizes[0] == 512);
    assert(sound.offset == 1024 && slots[1].reading && !sound.findAvailable(0));
    slots[0].status = 0;
    assert(!sound.update() && reads.size() == 2 && reads[1]->offset == 4608);
    assert(sound.endOfSample && sound.offset == 1536 && queue.size() == 2);

    // A late first read must hold back a completed second read.
    completion(0, 512, reads[1]);
    sound.update();
    assert(queue.size() == 2 && deviceStream.sizes.size() == 1);
    completion(0, 480, reads[0]);
    sound.update();
    assert(queue.empty() && deviceStream.sizes == vector<unsigned>({512, 480, 276}));
    assert(deviceStream.contexts == vector<unsigned>({0, 0, 1}) && deviceStream.endings == 1);

    now = 50;
    sound.stop();
    assert(sound.fading && sound.playing() && sound.fadeStart == now);
    now = 150;
    sound.update();
    assert(sound.fadeLevel == -3200 && sound.playing());
    now = 250;
    sound.update();
    assert(!sound.playing() && !sound.fading && flushes == 1 && stops == 1);
    assert(!sound.canRelease() && sound.stopGrace == 4 && sound.startGrace == 4);
    for (int i = 0; i < 4; ++i)
        sound.update();
    assert(sound.canRelease() && retirements == 2 && !lockDepth);
    deviceStream.state = 0x10000;
    assert(!sound.canRelease());

    sound.offset = 1024;
    sound.endOfSample = false;
    sound.repeat = true;
    assert(!sound.queueRead(0) && !sound.offset && !sound.endOfSample && slots[0].size == 276);
    queue.clear();
    reads.clear();
}

int main()
{
    GameAudio audio = {};
    checkBanks(audio);
    checkTracks(audio);
    checkListener();
    checkMix();
    checkSampleStream();
    checkMusicStream();
    assert(!lockDepth);
}

AudioService::~AudioService() {}
AudioMixer::~AudioMixer() {}
void AudioMixer::update() {}

// The bank, listener and track tests supply their own devices and paths.
TrackCache::TrackCache() {}
TrackCache::~TrackCache() {}
GameAudio::GameAudio()
    : listener(0), nextSlot(0), distanceOnly(false), stageMap(nullptr),
      stream(nullptr), musicState(MusicIdle), loadState(0), environment{} {}
