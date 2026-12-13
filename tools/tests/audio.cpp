#include "audio_api.h"
#include "block_pool.h"
#include "file_api.h"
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
static SoundBank *opened, *owned;
static unsigned short mapping[] = {3002, 3001};
static MusicStream music;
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
SoundBank *SoundEffect::bank() { return owned; }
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
    owned = &stage;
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

int main()
{
    GameAudio audio = {};
    checkBanks(audio);
    checkTracks(audio);
}
