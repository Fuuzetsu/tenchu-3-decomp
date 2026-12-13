#include "audio_api.h"
#include "mock_mixer_lists.h"
#include "audio_path.h"
#include <algorithm>
#include <deque>
#include <list>
#include <vector>

static AudioMixer *current;
static std::list<EffectEntry> active, retiring;
static std::deque<unsigned char> slots;
static unsigned depth, commits, services, releases, ticks, tracksDeleted;
static int error;
static bool releaseEffects, releaseMusic;

// Keep the iterators stable across removal of another effect.
static std::list<EffectEntry> &effects(EffectMap *map)
{
    assert(map == &current->activeEffects || map == &current->retiringEffects);
    return map == &current->activeEffects ? active : retiring;
}
SoundSlot::SoundSlot(SoundEffect *const &e, const unsigned char &i) : effect(e), slot(i) {}
EffectEntry::EffectEntry(const SoundSlot &p) : effect(p.effect), slot(p.slot) {}
EffectIterator::EffectIterator(EffectEntry *p) : item(p) {}
bool EffectIterator::operator==(const EffectIterator &it) const { return item == it.item; }
bool EffectIterator::operator!=(const EffectIterator &it) const { return item != it.item; }
EffectEntry *EffectIterator::operator->() const { return item; }
EffectEntry &EffectIterator::operator*() const { return *item; }
EffectIterator &EffectIterator::operator++()
{
    for (auto *map : {&active, &retiring}) {
        for (auto it = map->begin(); it != map->end(); ++it) {
            if (&*it == item) {
                item = ++it == map->end() ? nullptr : &*it;
                return *this;
            }
        }
    }
    assert(false);
}
unsigned EffectMap::size() const { return effects(const_cast<EffectMap *>(this)).size(); }
EffectIterator EffectMap::begin() { return size() ? &effects(this).front() : nullptr; }
EffectIterator EffectMap::end() { return nullptr; }
EffectIterator EffectMap::find(SoundEffect *const &effect)
{
    for (auto &entry : effects(this))
        if (entry.effect == effect)
            return &entry;
    return end();
}
InsertResult EffectMap::insert(const EffectEntry &entry)
{
    assert(find(entry.effect) == end());
    effects(this).push_back(entry);
    return {&effects(this).back(), true};
}
EffectIterator EffectMap::erase(EffectIterator it)
{
    auto &map = effects(this);
    auto old = std::find_if(map.begin(), map.end(), [&](auto &entry) { return &entry == it.item; });
    assert(old != map.end());
    auto next = map.erase(old);
    return next == map.end() ? nullptr : &*next;
}
unsigned FreeSoundSlots::size() const { return slots.size(); }
unsigned char &FreeSoundSlots::front() { return slots.front(); }
void FreeSoundSlots::pop() { slots.pop_front(); }
void FreeSoundSlots::push(const unsigned char &slot) { slots.push_back(slot); }

// Model the deque's advancing front offset when its first entry is erased.
struct TrackList {
    std::deque<MusicStream *> entries;
    unsigned first;
};
static TrackList liveMusic, oldMusic;
static TrackList &music(void *queue)
{
    assert(queue == &current->activeMusic || queue == &current->retiringMusic);
    return queue == &current->activeMusic ? liveMusic : oldMusic;
}
MusicIterator::MusicIterator(void *q, unsigned index) : queue(q), offset(index) {}
bool MusicIterator::operator==(const MusicIterator &it) const
{
    return queue == it.queue && offset == it.offset;
}
bool MusicIterator::operator!=(const MusicIterator &it) const { return !(*this == it); }
MusicIterator &MusicIterator::operator++() { ++offset; return *this; }
MusicStream *&MusicIterator::operator*() const
{
    auto &list = music(queue);
    return list.entries.at(offset - list.first);
}
MusicIterator MusicQueue::begin() { return {this, music(this).first}; }
MusicIterator MusicQueue::end()
{
    auto &list = music(this);
    return {this, list.first + (unsigned)list.entries.size()};
}
void MusicQueue::push_back(MusicStream *const &track) { music(this).entries.push_back(track); }
MusicIterator MusicQueue::erase(MusicIterator it)
{
    auto &list = music(this);
    unsigned i = it.offset - list.first;
    list.entries.erase(list.entries.begin() + i);
    if (!i)
        ++list.first;
    return {this, list.first + i};
}
MusicIterator findStream(MusicIterator first, MusicIterator last, MusicStream *const &track)
{
    while (first != last && *first != track)
        ++first;
    return first;
}

extern "C" void RtlInitializeCriticalSection(void *) {}
extern "C" void RtlEnterCriticalSection(void *) { ++depth; }
extern "C" void RtlLeaveCriticalSection(void *) { assert(depth-- > 0); }
extern "C" int commitAudioChanges(void *) { assert(depth); ++commits; return 0; }
extern "C" void serviceAudioDevice() { assert(depth); ++services; }
extern "C" int setStreamPitch(SoundStream *, int value) { assert(!value); return 0; }

SampleQueue::SampleQueue() {}
SampleQueue::~SampleQueue() {}
SampleList::SampleList() {}
SampleList::~SampleList() {}
ApiVector3::ApiVector3() {}
ApiMatrix::ApiMatrix() {}

struct Output : SoundStream {
    unsigned retain() { return 1; }
    unsigned release() { ++releases; return 0; }
    int getInfo(void *) { return 0; }
    int getStatus(unsigned *) { return 0; }
    int process(StreamPacket *, StreamPacket *) { return 0; }
    int discontinuity() { return 0; }
};
static Output output;
int SoundEffect::createStream(unsigned flags)
{
    assert(flags == (scene ? 16u : 0u));
    buffer = &output;
    return 0;
}
int SoundEffect::setSpatial(bool enabled) { assert(!enabled); return 0; }
int SoundEffect::applyLevel() { return error; }
int SoundEffect::requestStop() { playFlag = false; return 0; }
void SoundEffect::stop() { assert(!mixer->retireEffect(this)); }
bool SoundEffect::canRelease() { return releaseEffects; }
int SoundEffect::update()
{
    ++ticks;
    mixer->markChanged();
    return 0;
}

MusicStream::MusicStream(AudioMixer *audio) : mixer(audio) {}
MusicStream::~MusicStream() { ++tracksDeleted; }
int MusicStream::open(const char *) { return error; }
int MusicStream::setMixerLevel(int value) { mixerLevel = value; return error; }
int MusicStream::setPitch(int value) { pitch = value; return 0; }
int MusicStream::stop() { playing = false; return 0; }
int MusicStream::update() { ++ticks; return 0; }
bool MusicStream::canRelease() { return releaseMusic; }

static unsigned devicesReleased, priorities, scales, downloads;

AudioService::AudioService(unsigned rate) { assert(rate == 30); }
bool AudioService::setPriority(int priority)
{
    assert(priority == 1);
    ++priorities;
    return true;
}

extern "C" int createAudioDevice(void *id, void **out, void *outer)
{
    assert(!id && !outer);
    *out = error == -1 ? nullptr : &output;
    return *out ? 0 : -1;
}
extern "C" void enableSpatialAudio() {}
extern "C" int setSpatialScale(void *device, float scale, unsigned apply)
{
    assert(device == &output && scale == 2 && !apply);
    ++scales;
    return 0;
}
extern "C" int downloadEffectsImage(const char *path, const unsigned *indices, unsigned flags, void **out)
{
    assert(path && indices[0] == 3 && indices[1] == 4 && !flags);
    ++downloads;
    if (error)
        return error;
    *out = &downloads;
    return 0;
}
extern "C" unsigned releaseAudioDevice(void *device)
{
    assert(device == &output);
    ++devicesReleased;
    return 0;
}

static void checkPlayback(AudioMixer &mixer)
{
    auto memory = mixer.storage;
    SoundBank *first, *second;
    AudioScene *scene;
    assert(!mixer.createBank(&first) && !mixer.createBank(&second));
    assert(!mixer.createScene(&scene) && scene->mixer == &mixer);
    SoundEffect *a, *b, *c;
    slots = {1, 0, 2};
    assert(!mixer.createEffect(first, 0, scene, &a));
    assert(!mixer.createEffect(second, 0, 0, &b));
    assert(!mixer.createEffect(first, 0, scene, &c));
    assert(a->data == memory + 16384 && !a->stereo && b->stereo && b->data == memory);
    assert(a->chunkSize == 8192 && a->slotCount == 2 && !a->slots[1].reading);
    assert(a->startGrace == 10 && a->stopGrace == 5 && !a->autoRelease);
    SoundEffect *unchanged = a;
    assert(mixer.createEffect(first, 0, 0, &unchanged) < 0 && unchanged == a);
    assert(!mixer.setEffectsLevel(-1200) && a->mixerLevel == -1200 && c->mixerLevel == -1200);
    error = -17;
    assert(mixer.setEffectsLevel(-900) == error && !depth);
    error = 0;
    assert(!mixer.stopBank(first) && active.size() == 1 && retiring.size() == 2);
    assert(mixer.usesBank(first) && mixer.usesBank(second) && mixer.retireEffect(c) < 0);
    mixer.markChanged();
    mixer.service();
    assert(ticks == 3 && commits == 2 && services == 1 && slots.empty());
    releaseEffects = true;
    mixer.update();
    assert(!mixer.usesBank(first) && mixer.usesBank(second) && releases == 2);
    assert(slots.size() == 2 && slots.front() == 1 && slots.back() == 2);
    b->autoRelease = true;
    mixer.update();
    assert(releases == 3 && active.empty() && retiring.empty() && slots.size() == 3);
    assert(!mixer.createEffect(second, 0, 0, 0));
    mixer.clearEffects();
    assert(active.empty() && retiring.size() == 1);
    mixer.update();
    assert(releases == 4 && slots.size() == 3);

    MusicStream *track = 0;
    error = -11;
    assert(mixer.openStream("bad", &track) == error && !track && tracksDeleted == 1 && !depth);
    error = 0;
    assert(!mixer.openStream("good", &track) && track && !track->pitch);
    assert(!mixer.setMusicLevel(-400) && track->mixerLevel == -400);
    assert(!mixer.retireStream(track) && mixer.retireStream(track) < 0);
    mixer.update();
    assert(oldMusic.entries.size() == 1 && liveMusic.entries.empty());
    releaseMusic = true;
    mixer.update();
    assert(oldMusic.entries.empty() && tracksDeleted == 2 && !depth);

    // Leave an object in each collection for shutdown.
    assert(!mixer.createEffect(first, 0, scene, &a));
    assert(!mixer.createEffect(second, 0, 0, &b));
    assert(!mixer.retireEffect(b));
    assert(!mixer.openStream("one", &track));
    assert(!mixer.retireStream(track));
    assert(!mixer.openStream("two", &track));

    delete scene;
    delete first;
    delete second;
}

AudioService::~AudioService() {}

int main()
{
    for (int failure : {-1, -2, 0}) {
        error = failure;
        AudioMixer mixer("ten3fx.bin");
        current = &mixer;
        if (failure) {
            assert(mixer.failed && !mixer.storage && !mixer.effectsImage && !priorities);
            assert(!devicesReleased && slots.empty());
            continue;
        }
        assert(!mixer.failed && mixer.storage && mixer.effectsImage == &downloads);
        assert(!mixer.pendingChanges && !mixer.effectsLevel && !mixer.musicLevel && !mixer.masterLevel);
        assert(scales == 2 && downloads == 2 && devicesReleased == 1 && priorities == 1);
        assert(slots.size() == 62);
        for (unsigned i = 0; i < slots.size(); ++i)
            assert(slots[i] == i);
        mixer.storage[62 * 16384 - 1] = 1;
        checkPlayback(mixer);
    }
    assert(devicesReleased == 2 && releases == 6 && tracksDeleted == 4 && !depth);
}
