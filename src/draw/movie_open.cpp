#include "movie.h"
#include "audio_api.h"
#include "file_api.h"
#include "file_queue.h"
#include "save.h"

extern "C" {
void *memset(void *address, int value, unsigned bytes);
unsigned __stdcall GetLastError();
unsigned char *__stdcall XPhysicalAlloc(unsigned size, unsigned highest, unsigned alignment, unsigned flags);
int __stdcall createFileMovie(unsigned flags, const char *path, MovieDecoder **decoder);
int __stdcall createPacketMovie(unsigned flags, void *header, void *context,
                               int (__stdcall *poll)(void *, unsigned char **, unsigned *),
                               int (__stdcall *request)(void *, unsigned long long, unsigned),
                               MovieDecoder **decoder);
}

int clampLevel(const int &low, const int &value, const int &high);
float log10(float value);

enum { MovieYuy2 = 0x24, MovieFlags = 4, MovieRepeat = 2 };

struct MovieHeader {
    unsigned nextPacketBytes, firstPacketBytes, capacity;
};

#define CREATE_TARGET(index) CreateTexture(movieInfo.width, movieInfo.height, 1, 0, \
                                           MovieYuy2, 0, &movieTextures[index])

#define SET_MOVIE_LEVELS(mix, levels)                                         \
    volume = volumeSetting(gameSave.data.musicVolume) / 16383.0f;             \
    if (volume != 0.0f)                                                       \
        attenuation = clampLevel(-10000, (int)(log10(volume) * 2000.0f), 0);  \
    else                                                                      \
        attenuation = -6400;                                                  \
    levels[0].channel = 0;                                                    \
    levels[0].volume = attenuation;                                           \
    levels[1].channel = 1;                                                    \
    levels[1].volume = attenuation;                                           \
    mix.count = 2;                                                            \
    mix.levels = levels

int openMovie(const char *path, int repeat)
{
    unsigned options;
    int error;  // The audio result is stored but never tested.
    float volume;
    int attenuation;
    MixBins mix;
    movieStreaming = 0;
    if (repeat)
        options = MovieFlags | MovieRepeat;
    else
        options = MovieFlags;
    if (createFileMovie(options, path, &movieDecoder)) {
        movieDecoder = 0;
        return 0;
    }
    movieDecoder->describe(&movieInfo);
    if (CREATE_TARGET(0)) {
        movieTextures[0] = 0;
        return 0;
    }
    if (CREATE_TARGET(1)) {
        movieTextures[1] = 0;
        return 0;
    }
    {
        MixLevel levels[2];
        SET_MOVIE_LEVELS(mix, levels);
        // The direct path returns inside the loop, even if enabling audio succeeds.
        for (options = 0; options < movieInfo.audioStreams; ++options) {
            error = movieDecoder->enableAudio(options, 0, &mix, 0);
            return 0;
        }
    }
    movieStopped = 0;
    movieStopRequested = 0;
    return 1;
}

int openStreamedMovie(const char *path)
{
    // Step 2 reuses the return slot for packet sizes, the read error and the audio index.
    unsigned work;
    int error;  // The audio result is stored but never tested.
    float volume;
    int attenuation;
    MixBins bins;
    switch (movieStep) {
    case 0:
        movieStreaming = 1;
        memset(&movieRead, 0, sizeof(movieRead));
        ++movieStep;
        work = 0;
        break;
    case 1:
        movieRead.io.offset = 0;
        movieRead.io.offsetHigh = 0;
        movieRead.file = CreateFileA(path, ReadAccess, ShareRead, 0, OpenExisting, 0x60000080, 0);
        if (movieRead.file == InvalidHandle) {
            work = 1;
            return 1;
        }
        fileQueue.transfer(AllocateReadExisting, path, &movieHeader, 4096, 0);
        ++movieStep;
        work = 0;
        break;
    case 2:
        if (createPacketMovie(MovieFlags, movieHeader, &movieRead, pollMoviePacket,
                              requestMoviePacket, &movieDecoder)) {
            movieDecoder = 0;
            return 1;
        }
        work = ((MovieHeader *)movieHeader)->capacity;
        movieBuffer = XPhysicalAlloc(work << 1, -1, 0, 4);
        movieRead.capacity = work;
        movieRead.reading = movieBuffer;
        movieRead.current = movieBuffer + work;
        work = ((MovieHeader *)movieHeader)->firstPacketBytes;
        movieRead.io.offset = 0;
        movieRead.io.offsetHigh = 0;
        if (!ReadFile(movieRead.file, movieBuffer, work, 0, &movieRead.io)) {
            work = GetLastError();
            switch (work) {
            case MovieReadPending:
                break;
            default:
                return 1;
            }
        }
        movieDecoder->describe(&movieInfo);
        if (CREATE_TARGET(0))
            return 1;
        if (CREATE_TARGET(1))
            return 1;
        {
            MixLevel levels[2];
            SET_MOVIE_LEVELS(bins, levels);
            for (work = 0; work < movieInfo.audioStreams; ++work)
                error = movieDecoder->enableAudio(work, 0, &bins, 0);
        }
        movieStopped = 0;
        work = 1;
        movieStopRequested = 0;
    }
    return work;
}
