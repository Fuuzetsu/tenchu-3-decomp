#include "audio_api.h"
#include "mock_mixer_lists.h"
#include "mock_sample_queue.h"
#include "audio_path.h"
#include "block_pool.h"
#include "file_api.h"
#include <cstdio>
#include <vector>

static std::vector<AudioSample *> samples;
static std::vector<unsigned char> preload;
static bool busy, cached, diskError;
static unsigned extracts, loads, releases, closes, updates, stops, errors;
static unsigned nextOffset;
static AudioSample *selected;
BlockPool resourcePool;

SampleList::SampleList() {}
SampleList::~SampleList() { assert(samples.empty()); }
void SampleList::clear() { samples.clear(); }
void SampleList::push_back(AudioSample *const &sample) { samples.push_back(sample); }
AudioSample *&SampleList::operator[](unsigned i) { return samples.at(i); }
SampleIterator SampleList::begin() { return samples.data(); }
SampleIterator SampleList::end() { return samples.data() + samples.size(); }
SampleIterator::SampleIterator(AudioSample **entry) : item(entry) {}
SampleIterator &SampleIterator::operator++() { ++item; return *this; }
AudioSample *&SampleIterator::operator*() const { return *item; }
bool SampleIterator::operator!=(const SampleIterator &other) const { return item != other.item; }

AudioLock::AudioLock() {}
AudioLock::~AudioLock() {}
void AudioMixer::update() { ++updates; busy = false; }
int AudioMixer::stopBank(SoundBank *) { ++stops; return 0; }
bool AudioMixer::usesBank(SoundBank *) { return busy; }
int AudioMixer::createEffect(SoundBank *bank, AudioSample *sample, AudioScene *, SoundEffect **out)
{
    static SoundEffect sound = {};
    sound.owner = bank;
    selected = sample;
    *out = &sound;
    return 0;
}

ArchiveIndex::ArchiveIndex() {}
ArchiveIndex::~ArchiveIndex() {}
MediaArchive::MediaArchive() {}
MediaArchive::~MediaArchive() {}
int MediaArchive::extractFile(const char *name, const char *dest, unsigned offset)
{
    assert(!strcmp(name, "Japan\\bank.mls") && !strcmp(dest, "z:\\Japan\\bank.mls") && !offset);
    return ++extracts % 2 == 0;
}
void *MediaArchive::readEntry(const char *name, unsigned *)
{
    assert(!strcmp(name, "Japan\\bank.mlp"));
    return ++loads % 2 ? 0 : preload.data();
}
void BlockPool::release(PoolAddress *address)
{
    assert(*address == preload.data());
    ++releases;
}

extern "C" int CreateDirectoryA(const char *path, void *)
{
    assert(!strcmp(path, "z:\\Japan\\"));
    return 1;
}
extern "C" int CreateFileA(const char *name, unsigned access, unsigned share, void *,
                           unsigned mode, unsigned flags, int)
{
    assert(!strcmp(name, "z:\\Japan\\bank.mls"));
    assert(access == ReadAccess && share == ShareRead && mode == OpenExisting);
    if (!flags)
        return cached ? 9 : InvalidHandle;
    assert(flags == 0x60000000);
    return 10;
}
extern "C" int CloseHandle(int file)
{
    assert(file == 9 || file == 10);
    ++closes;
    return 1;
}
extern "C" unsigned GetLastError() { return diskError ? 5 : 2; }
extern "C" unsigned GetDiskSectorSizeA(const char *path)
{
    assert(!strcmp(path, "z:\\"));
    return 512;
}
void showDiscError(int error) { assert(error == 1); ++errors; }

extern "C" int ReadFileEx(int file, void *, unsigned size, AudioRead *request,
                           AudioReadCallback callback)
{
    assert(file == 10 && request->offset == nextOffset && !request->offsetHigh);
    callback(0, size, request);
    return 1;
}

static unsigned long long checkSamples(SoundBank &bank)
{
    assert(bank.count == samples.size());
    unsigned long long bytes = 0;
    unsigned char output[8192];
    unsigned cursor = 4 + bank.count * 36;
    unsigned stream = 0;
    SoundEffect *sound = 0;
    for (unsigned i = 0; i < bank.count; ++i) {
        assert(!bank.getSound(&sound, i, 0) && sound->owner == &bank);
        assert(selected == samples[i] && selected->preload == preload.data() + cursor);
        assert(selected->header == &bank.headers[i] && selected->alignment == 512);
        unsigned resident = selected->header->preloadBytes;
        unsigned size = selected->byteCount();
        assert(resident <= size && cursor + resident <= preload.size());
        AudioRead request = {};
        unsigned actual;
        for (unsigned offset = 0; offset < resident; offset += actual) {
            assert(!selected->read(offset, output, sizeof(output), &request, &actual));
            assert(actual && actual <= resident - offset && actual == request.completed);
            assert(!memcmp(output, preload.data() + cursor + offset, actual));
        }
        assert(selected->header->streamOffset == stream);
        if (size > resident) {
            nextOffset = stream;
            assert(!selected->read(resident, output, sizeof(output), &request, &actual));
            assert(actual == sizeof(output) && request.completed == actual);
            stream += (size - resident + 511) & ~511u;
        }
        cursor += resident;
        bytes += size;
    }
    assert(bank.getSound(&sound, bank.count, 0) < 0 && !sound);
    assert(bank.getSound(0, 0, 0) < 0);
    return bytes;
}

int main(int argc, char **)
{
    static_assert(sizeof(SampleHeader) == 36);
    if (argc > 1) {
        unsigned char chunk[8192];
        while (size_t n = fread(chunk, 1, sizeof(chunk), stdin))
            preload.insert(preload.end(), chunk, chunk + n);
    } else {
        preload.resize(552);
        preload[0] = 1;
        SampleHeader header = {40, 512, 0, {1, 1, 11025, 22050, 2, 16, 0, 18}, 800};
        memcpy(preload.data() + 4, &header, 36);
    }
    assert(preload.size() >= 40);
    AudioMixer mixer = {};
    MediaArchive archive;
    SoundBank bank(&mixer);
    assert(!bank.open("z:\\Japan\\", "Japan\\", &archive, "bank.mlp", "bank.mls"));
    assert(!bank.ready() && !bank.ready() && extracts == 2);
    assert(!bank.ready() && !bank.ready() && loads == 2);
    assert(!bank.ready() && bank.stream == 10);
    assert(!bank.ready() && bank.ready() && bank.ready());
    unsigned long long size = checkSamples(bank);
    if (argc > 1)
        printf("%u %llu\n", bank.count, size);

    busy = cached = true;
    assert(!bank.open("z:\\Japan\\", "Japan\\", &archive, "bank.mlp", "bank.mls"));
    assert(stops == 1 && updates == 1 && releases == 1 && closes == 2);
    assert(!bank.ready() && !bank.ready() && extracts == 2 && loads == 4);
    assert(!bank.ready() && !bank.ready() && bank.ready());
    assert(!bank.close() && releases == 2 && closes == 3 && !bank.preload && !bank.stream);
    cached = false;
    diskError = true;
    bank.open("z:\\Japan\\", "Japan\\", &archive, "bank.mlp", "bank.mls");
    assert(errors == 1 && !bank.close());
}

AudioService::~AudioService() {}
AudioMixer::~AudioMixer() {}
void AudioMixer::service() { update(); }
