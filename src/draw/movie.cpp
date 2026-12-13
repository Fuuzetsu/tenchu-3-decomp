#include "movie.h"
#include "block_pool.h"
#include "file_api.h"
#include "game_state.h"
#include "linkage.h"

extern "C" {
unsigned __stdcall GetLastError();
int __stdcall GetOverlappedResult(int file, void *io, unsigned *bytes, int wait);
void __stdcall XPhysicalFree(void *address);
}

DATA_SECTION int overlayFrame = 0;
DATA_SECTION int movieStep = 0;
DATA_SECTION Texture *movieTextures[2] = {};
DATA_SECTION float movieTime = 0;
DATA_SECTION int movieStreaming = 0;
DATA_SECTION int movieStopped = 0;
DATA_SECTION unsigned char *movieBuffer = 0;
DATA_SECTION MovieDecoder *movieDecoder = 0;
DATA_SECTION void *movieHeader = 0;
DATA_SECTION int movieTarget = 0;
DATA_SECTION unsigned movieResult = 0;
DATA_SECTION MovieRead movieRead = {};
DATA_SECTION MovieInfo movieInfo = {};
DATA_SECTION int overlayActive = 0;
DATA_SECTION MovieRect movieRect = {};
DATA_SECTION signed char movieStopRequested = 0;

enum { ReadIncomplete = 996 };
const int MovieError = (int)0x80004005;

#define READ_ERROR(code) ((int)(code) <= 0 ? (int)(code) : (int)(((code) & 0xffff) | 0x70000 | 0x80000000))

int __stdcall pollMoviePacket(void *context, unsigned char **packet, unsigned *bytes)
{
    MovieRead *read = (MovieRead *)context;
    if (!read)
        return MovieError;
    unsigned transferred;
    if (GetOverlappedResult(read->file, &read->io, &transferred, 0)) {
        read->available = read->current;
        read->current = read->reading;
        read->reading = 0;
        *bytes = transferred;
        *packet = read->current;
    } else {
        unsigned error = GetLastError();
        if (error != ReadIncomplete)
            return READ_ERROR(error);
        *packet = 0;
        *bytes = 0;
    }
    return 0;
}

int __stdcall requestMoviePacket(void *context, unsigned long long offset, unsigned bytes)
{
    MovieRead *read = (MovieRead *)context;
    if (!read)
        return MovieError;
    if (bytes) {
        read->io.offset = (unsigned)(offset & 0xffffffff);
        read->io.offsetHigh = (unsigned)(offset >> 32);
        if (bytes > read->capacity)
            return MovieError;
        read->reading = read->available;
        read->available = 0;
        if (!ReadFile(read->file, read->reading, bytes, 0, &read->io)) {
            if (GetLastError() != MovieReadPending)
                return READ_ERROR(GetLastError());
        }
    }
    return 0;
}

void resetMovie()
{
    movieStep = 0;
    movieTarget = 1;
    overlayFrame = -1;
    movieTime = 1000.0f;
    movieStopped = 1;
}

void closeMovie()
{
    if (movieDecoder) {
        movieDecoder->close();
        movieDecoder = 0;
    }
    if (movieStreaming == 1 && movieRead.file != InvalidHandle) {
        unsigned bytes;
        if (!GetOverlappedResult(movieRead.file, &movieRead.io, &bytes, 1))
            return;
        if (!CloseHandle(movieRead.file))
            return;
        movieRead.file = InvalidHandle;
    }
    if (movieStreaming) {
        if (movieBuffer) {
            XPhysicalFree(movieBuffer);
            movieBuffer = 0;
        }
        resourcePool.release(&movieHeader);
    }
    if (movieTextures[1]) {
        releaseGraphicsResource(movieTextures[1]);
        movieTextures[1] = 0;
    }
    if (movieTextures[0]) {
        releaseGraphicsResource(movieTextures[0]);
        movieTextures[0] = 0;
    }
    resetMovie();
}

void setMovieRate(unsigned rate)
{
    movieInfo.rate = rate;
}

int advanceMovie()
{
    if (!movieStopped) {
        // Resetting the result also forces a retry on the tick after a skipped frame.
        movieResult = 0;
        if (gameFlags & 0x08000000)
            movieTime += 20.0f;
        else
            movieTime += 16.7f;
        if (movieTime > 1000.0f / movieInfo.rate) {
            movieTime = 0.0f;
            Surface *surface;
            if (!GetSurfaceLevel(movieTextures[movieTarget], 0, &surface)) {
                if (movieStopRequested)
                    movieDecoder->stop();
                int result = movieDecoder->nextFrame(surface, &movieResult, 0);
                releaseGraphicsResource(surface);
            } else {
                movieStopped = 1;
                return 0;
            }
        }
        switch (movieResult) {
        case 0:
            movieTime = 1000.0f;
            break;
        case 1:
            ++overlayFrame;
            movieTarget ^= 1;
            break;
        case 2:
        case 3:
            movieStopped = 1;
        }
    }
    return !movieStopped;
}
