#pragma once

#include "render.h"

struct MixBins;
enum { MovieReadPending = 997 };
struct MovieInfo {
    unsigned width, height, rate, audioStreams;
};

// The decoder belongs to the platform. The game supplies packet buffers
// for streamed playback and a pair of textures for presenting its output.
struct MovieDecoder {
    void close();
    void describe(MovieInfo *info);
    int enableAudio(unsigned index, unsigned flags, MixBins *mix, void *stream);
    void stop();
    int nextFrame(Surface *target, unsigned *result, unsigned *time);
};

struct MovieRead {
    unsigned capacity;
    unsigned char *available, *current, *reading;
    int file;
    struct {
        unsigned internal, internalHigh, offset, offsetHigh, event;
    } io;
    unsigned reserved[4];
};

struct MovieRect {
#ifdef _MSC_VER
    MovieRect();
#endif
    float left, top, right, bottom;
    operator float *();
};

extern int overlayFrame, overlayActive;
extern int movieStep, movieStreaming, movieStopped, movieTarget;
extern float movieTime;
extern signed char movieStopRequested;
extern Texture *movieTextures[2];
extern unsigned char *movieBuffer;
extern void *movieHeader;
extern MovieDecoder *movieDecoder;
extern MovieRead movieRead;
extern MovieInfo movieInfo;
extern unsigned movieResult;
extern MovieRect movieRect;

int __stdcall pollMoviePacket(void *context, unsigned char **packet, unsigned *bytes);
int __stdcall requestMoviePacket(void *context, unsigned long long offset, unsigned bytes);
void resetMovie();
int openMovie(const char *path, int repeat);
int openStreamedMovie(const char *path);
void closeMovie();
void setMovieRate(unsigned rate);
int advanceMovie();
void queueMovie();
extern "C" void DrawSpecialPass();

extern const char *storyMovies[6];
extern const char *mapPreviewMovies[31];
extern const char *tutorialMovies[3][9];
