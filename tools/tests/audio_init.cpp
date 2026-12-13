#include "audio_api.h"
#include "audio_path.h"
#include "mock_mixer_lists.h"
#include "save.h"

SaveBuffer gameSave;
GameAudio *gameAudio;
extern const float soundDistanceFactor = 0.01f;
static unsigned opens, polls, starts, updates, clears, loads;
static MediaArchive *music;
static int musicVolume, effectsVolume;

AudioLock::AudioLock() {}
AudioLock::~AudioLock() {}
TrackCache::TrackCache() {}
TrackCache::~TrackCache() {}
SampleList::SampleList() {}
SampleList::~SampleList() {}
ArchiveIndex::ArchiveIndex() {}
ArchiveIndex::~ArchiveIndex() {}
MediaArchive::MediaArchive() {}
MediaArchive::~MediaArchive() {}
ApiVector3::ApiVector3() {}
ApiVector3::ApiVector3(float x, float y, float z) : x(x), y(y), z(z) {}
ApiMatrix::ApiMatrix() {}
SoundBank::SoundBank(AudioMixer *audio) : mixer(audio) {}
AudioScene::AudioScene(AudioMixer *audio) : mixer(audio) {}
AudioService::~AudioService() {}
AudioMixer::~AudioMixer() {}
void AudioMixer::service() {}
void *AudioMixer::device() { return this; }
void AudioMixer::markChanged() { pendingChanges = true; }
int AudioMixer::setEffectsLevel(int level) { effectsVolume = level; return 0; }
int AudioMixer::setMusicLevel(int level) { musicVolume = level; return 0; }

int MediaArchive::open(const char *path)
{
    assert(!strcmp(path, opens ? "d:\\Media\\e.con" : "d:\\Media\\s.con"));
    if (!opens++)
        music = this;
    return 1;
}
void GameAudio::clearBankCache() { assert(opens == 2); ++clears; }
int MediaArchive::extractFile(const char *name, const char *path, unsigned offset)
{
    assert(this == music && clears == 1 && !offset);
    assert(!strcmp(name, "ten3fx.bin") && !strcmp(path, "z:\\ten3fx.bin"));
    return ++polls == 3;
}
AudioMixer::AudioMixer(const char *path) : pendingChanges(false)
{
    assert(polls == 3 && !strcmp(path, "z:\\ten3fx.bin"));
}
extern "C" int setDistanceFactor(void *device, float scale, unsigned mode)
{
    assert(device && scale == 0.01f && mode == 1);
    return 0;
}
void GameAudio::loadCommonBank() { assert(commonBank && mixer->pendingChanges); ++loads; }
SoundEffect *GameAudio::startAt(unsigned short id, float x, float y, float z, bool loop, bool spatial)
{
    assert(id == 79 && !x && !y && !z && loop && !spatial);
    assert(++starts == loads);
    return nullptr;
}
void GameAudio::update() { ++updates; }

int main()
{
    gameSave.data.effectsVolume = 0;
    gameSave.data.musicVolume = 100;
    initAudio();
    GameAudio *audio = gameAudio;
    assert(!musicVolume && effectsVolume == -6400 && starts == 1);
    assert(audio->mixer == audio->scene->mixer && !audio->nextSlot && !audio->stageMap);
    assert(!audio->stream && audio->track == -1 && audio->musicState == MusicIdle);
    for (auto &slot : audio->effects)
        assert(!slot.sound && slot.id == 0xffff && slot.channel == 0xffff);
    AudioEnvironment dry = {};
    assert(!memcmp(&audio->environment, &dry, sizeof(dry)));

    gameSave.data.effectsVolume = 100;
    gameSave.data.musicVolume = 0;
    initAudio();
    updateAudio();
    assert(gameAudio == audio && starts == 2 && polls == 3 && updates == 1);
    assert(musicVolume == -6400 && effectsVolume == -1000);
    for (auto *bank : {audio->commonBank, audio->sceneBank, audio->stageBank,
                       audio->playerBanks[0], audio->playerBanks[1]}) {
        assert(bank->mixer == audio->mixer);
        delete bank;
    }
    delete audio->scene;
    delete audio->mixer;
    delete audio->musicFiles;
    delete audio->voiceFiles;
    delete audio;
}
