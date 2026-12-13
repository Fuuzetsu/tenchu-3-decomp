#include "audio_api.h"
#include "block_pool.h"
#include "file_api.h"
#include "file_queue.h"

extern "C" {
int __stdcall CreateDirectoryA(const char *path, void *attributes);
unsigned __stdcall GetLastError();
unsigned __stdcall GetDiskSectorSizeA(const char *drive);
char *strcpy(char *out, const char *name);
char *strchr(const char *text, int c);
}

enum BankStep { ExtractTail, ReadPreload, OpenTail, BuildSamples, BankReady };
const int BankError = (int)0x80004005;

SoundBank::SoundBank(AudioMixer *owner)
    : mixer(owner), preload(0), headers(0), count(0), stream(0)
{
}

int SoundBank::open(const char *folder, const char *language, MediaArchive *archive,
                    const char *residentName, const char *streamName)
{
    while (close() < 0)
        mixer->update();
    files = archive;
    cacheDir = folder;
    archiveDir = language;
    CreateDirectoryA(cacheDir.c_str(), 0);
    preloadName = residentName;
    tailName = streamName;
    int check = CreateFileA((cacheDir + tailName).c_str(), ReadAccess, ShareRead, 0,
                            OpenExisting, 0, 0);
    if (check == InvalidHandle) {
        if (GetLastError() == 2)
            step = ExtractTail;
        else
            showDiscError(1);
    } else {
        CloseHandle(check);
        step = ReadPreload;
    }
    char drive[264];
    strcpy(drive, cacheDir.c_str());
    char *end = strchr(drive, '\\');
    if (end)
        end[1] = 0;
    alignment = GetDiskSectorSizeA(drive);
    return 0;
}

bool SoundBank::ready()
{
    unsigned i;
    switch (step) {
    case ExtractTail: {
        int extracted = files->extractFile((archiveDir + tailName).c_str(),
                                           (cacheDir + tailName).c_str(), 0);
        if (extracted)
            step = ReadPreload;
        return false;
    }
    case ReadPreload:
        preload = (unsigned char *)files->readEntry((archiveDir + preloadName).c_str(), 0);
        if (preload)
            step = OpenTail;
        return false;
    case OpenTail:
        stream = CreateFileA((cacheDir + tailName).c_str(), ReadAccess, ShareRead, 0,
                             OpenExisting, 0x60000000, 0);
        if (stream == InvalidHandle)
            showDiscError(1);
        step = BuildSamples;
        return false;
    case BuildSamples:
        step = BankReady;
        count = *(unsigned *)preload;
        headers = (SampleHeader *)(preload + 4);
        for (i = 0; i < count; ++i)
            samples.push_back(new AudioSample(&headers[i], preload + headers[i].preloadOffset,
                                              stream, alignment));
        return false;
    case BankReady:
        return true;
    }
    return false;
}

int SoundBank::close()
{
    if (mixer->usesBank(this)) {
        mixer->stopBank(this);
        return BankError;
    }
    for (SampleIterator it = samples.begin(); it != samples.end(); ++it)
        delete *it;
    samples.clear();
    if (stream) {
        CloseHandle(stream);
        stream = 0;
    }
    if (preload) {
        resourcePool.release((void **)&preload);
        preload = 0;
    }
    return 0;
}

int SoundBank::getSound(SoundEffect **out, unsigned sample, AudioScene *scene)
{
    if (out) {
        *out = 0;
        if (sample < count)
            return mixer->createEffect(this, samples[sample], scene, out);
        return BankError;
    }
    return BankError;
}
