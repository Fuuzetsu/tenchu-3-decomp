#include "audio_api.h"
#include "draw_queue.h"
#include "file_api.h"
#include "fixture_queue.h"
#include "movie.h"
#include "packet_api.h"
#include "save.h"

#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>

GameAudio *gameAudio;
SaveBuffer gameSave;
unsigned gameFlags;
BlockPool resourcePool;
FileQueue fileQueue;
struct Texture {};
struct Surface {};
static MovieDecoder decoder;
static Texture textures[2], *bound;
static Surface target;
static unsigned header[1024], readSize, readError, frameStatus;
static unsigned enabled, creates, frames, stops, draws, releases;
static bool failSurface;
static int lastLevel;
static unsigned render[256], stage[32];

float log10(float x) { return __builtin_log10f(x); }
MovieRect::operator float *() { return &left; }
int AudioMixer::setMusicLevel(int) { return 0; }
int AudioMixer::setEffectsLevel(int) { return 0; }

extern "C" int CreateFileA(const char *, unsigned access, unsigned share, void *, unsigned mode,
                            unsigned flags, int)
{
    assert(access == ReadAccess && share == ShareRead && mode == OpenExisting && flags == 0x60000080);
    return 7;
}
extern "C" int CloseHandle(int file) { return file == 7; }
extern "C" unsigned GetLastError() { return readError; }
extern "C" int GetOverlappedResult(int file, void *io, unsigned *bytes, int wait)
{
    assert(file == 7 && io == &movieRead.io);
    if (readError)
        return 0;
    *bytes = readSize;
    return 1;
}
extern "C" int ReadFile(int file, void *address, unsigned size, unsigned *count, void *io)
{
    assert(file == 7 && address == movieRead.reading && !count && io == &movieRead.io);
    readSize = size;
    return !readError;
}
extern "C" unsigned char *XPhysicalAlloc(unsigned bytes, unsigned highest, unsigned align, unsigned flags)
{
    assert(bytes == 2 * header[2] && highest == ~0u && !align && flags == 4);
    return new unsigned char[bytes];
}
extern "C" void XPhysicalFree(void *address) { delete[] (unsigned char *)address; }
unsigned FileQueue::transfer(FileOperation op, const char *, void **dest, unsigned size, unsigned offset)
{
    assert(op == AllocateReadExisting && size == sizeof(header) && !offset);
    *dest = header;
    return size;
}
void BlockPool::release(void **data) { assert(*data == header); *data = nullptr; }

extern "C" int createPacketMovie(unsigned flags, void *data, void *context,
                                 decltype(&pollMoviePacket) poll, decltype(&requestMoviePacket) request,
                                 MovieDecoder **out)
{
    assert(flags == 4 && data == header && context == &movieRead);
    assert(poll == pollMoviePacket && request == requestMoviePacket);
    *out = &decoder;
    return 0;
}
extern "C" int createFileMovie(unsigned flags, const char *, MovieDecoder **out)
{
    assert(flags == 6);
    *out = &decoder;
    return 0;
}
void MovieDecoder::close() {}
void MovieDecoder::stop() { ++stops; }
void MovieDecoder::describe(MovieInfo *info)
{
    *info = {header[5], header[6], 30, header[8] & 0xffff};
}
int MovieDecoder::enableAudio(unsigned index, unsigned flags, MixBins *mix, void *stream)
{
    assert(index == enabled++ && !flags && !stream && mix->count == 2);
    assert(mix->levels[0].channel == 0 && mix->levels[1].channel == 1);
    lastLevel = mix->levels[0].volume;
    assert(lastLevel == mix->levels[1].volume);
    return 0;
}
int MovieDecoder::nextFrame(Surface *surface, unsigned *result, unsigned *time)
{
    assert(surface == &target && !time);
    *result = frameStatus;
    ++frames;
    return 0;
}

extern "C" int CreateTexture(unsigned w, unsigned h, unsigned levels, unsigned usage, unsigned format,
                             unsigned pool, Texture **out)
{
    assert(w == header[5] && h == header[6] && levels == 1 && !usage && format == 0x24 && !pool);
    *out = &textures[creates++];
    return 0;
}
extern "C" int GetSurfaceLevel(Texture *texture, unsigned level, Surface **out)
{
    assert(texture == &textures[movieTarget] && !level);
    *out = &target;
    return failSurface;
}
extern "C" unsigned releaseGraphicsResource(void *) { return ++releases; }
extern "C" int GetRenderState(RenderState state, unsigned *out) { *out = render[state]; return 0; }
extern "C" int SetRenderState(RenderState state, unsigned value) { render[state] = value; return 0; }
extern "C" int GetStageState(unsigned, StageState state, unsigned *out) { *out = stage[state]; return 0; }
extern "C" int SetStageState(unsigned, StageState state, unsigned value) { stage[state] = value; return 0; }
extern "C" int SetTexture(unsigned slot, Texture *texture) { assert(!slot); bound = texture; return 0; }
extern "C" int SetVertexShader(unsigned format) { assert(format == TextureFormat); return 0; }
extern "C" int DrawPrimitiveUP(unsigned type, unsigned count, const void *vertices, unsigned stride)
{
    auto *v = (const TextureVertex *)vertices;
    assert(type == TriangleStrip && count == 2 && stride == sizeof(*v));
    assert(bound == movieTextures[movieTarget] && render[YuvEnable] && !render[DepthEnable]);
    assert(stage[AddressU] == Clamp && stage[AddressV] == Clamp && stage[ColorArg1] == UseTexture);
    for (unsigned i = 0; i < 4; ++i) {
        assert(v[i].x == (i & 1 ? movieRect.right : movieRect.left));
        assert(v[i].y == (i & 2 ? movieRect.bottom : movieRect.top));
        assert(v[i].u == (i & 1 ? movieInfo.width : 0) && v[i].v == (i & 2 ? movieInfo.height : 0));
        assert(!v[i].z && v[i].rhw == 1 && v[i].color == ~0u);
    }
    ++draws;
    return 0;
}

static void checkStream(const char *path)
{
    resetMovie();
    readError = 0;
    creates = enabled = 0;
    assert(!openStreamedMovie(path) && movieStep == 1);
    assert(!openStreamedMovie(path) && movieStep == 2);
    readError = MovieReadPending;
    assert(openStreamedMovie(path) && !movieStopped);
    assert(readSize == header[1] && movieRead.capacity == header[2]);
    assert(creates == 2 && enabled == (header[8] & 0xffff));

    unsigned char *packet = movieBuffer;
    unsigned bytes = 100;
    readError = 996;
    assert(!pollMoviePacket(&movieRead, &packet, &bytes) && !packet && !bytes);
    readError = 0;
    assert(!pollMoviePacket(&movieRead, &packet, &bytes) && packet == movieBuffer && bytes == header[1]);
    assert(requestMoviePacket(&movieRead, 0, header[2] + 1) < 0);
    assert(!requestMoviePacket(&movieRead, 0x100000004ull, 64));
    assert(movieRead.io.offset == 4 && movieRead.io.offsetHigh == 1);
    assert(!pollMoviePacket(&movieRead, &packet, &bytes) && packet == movieBuffer + header[2] && bytes == 64);
    assert(!requestMoviePacket(&movieRead, 128, 0));
    readError = 5;
    assert((unsigned)requestMoviePacket(&movieRead, 128, 64) == 0x80070005);
    assert((unsigned)pollMoviePacket(&movieRead, &packet, &bytes) == 0x80070005);
    closeMovie();
    assert(!movieDecoder && movieBuffer);
    readError = 0;
    closeMovie();
    assert(!movieBuffer && !movieHeader && !movieTextures[0] && !movieTextures[1]);
}

static void checkBlendSelectors()
{
    assert(drawQueue.decodeBlend(0x00) == MoviePass);
    assert(drawQueue.decodeBlend(0x44) == Translucent);
    assert(drawQueue.decodeBlend(0x48) == Additive);
    assert(drawQueue.decodeBlend(0x42) == Subtractive);
    assert(drawQueue.decodeBlend(0x46) == Subtractive);
    assert(drawQueue.decodeBlend(0xaa) == Clamped);
}

static void checkDraw(unsigned flags, unsigned rate)
{
    gameFlags = flags;
    creates = frames = draws = stops = releases = 0;
    assert(openMovie(mapPreviewMovies[0], 1));
    setMovieRate(rate);
    frameStatus = 1;
    assert(advanceMovie() && movieFrameIndex == 0 && movieTarget == 0);
    queueMovie();
    assert(!drawQueue.first && !drawQueue.count);
    assert(advanceMovie() && frames == 1 && movieTime == 1000);
    assert(advanceMovie() && frames == 2 && movieTarget == 1);
    // Submit the higher depth first. Both entries must be sorted by the
    // marker rectangle and then drawn from the current YUV texture.
    for (int fullScreen : {1, 0}) {
        movieFullScreen = fullScreen;
        queueMovie();
    }
    assert(drawQueue.count == 2);
    auto *first = drawQueue.first;
    assert(first == &drawQueue.commands[1] && first->next == &drawQueue.commands[0]);
    assert(first->blend == MoviePass && first->next->blend == MoviePass);
    assert(first->solid[0].z == 0x00ffffff / 150994944.0f);
    assert(first->next->solid[0].z == 0x04ffffff / 150994944.0f);

    movieRect = {10, 12, 320, 240};
    for (auto &state : render)
        state = 33;
    for (auto &state : stage)
        state = 7;
    drawMovieFrame();
    assert(!bound && draws == 1);
    for (auto state : render)
        assert(state == 33);
    for (auto state : stage)
        assert(state == 7);
    drawQueue.flush();
    assert(!bound && draws == 3 && !drawQueue.first && !drawQueue.count);
    assert(render[YuvEnable] == 33 && render[DepthEnable] == 1);
    for (auto state : stage)
        assert(state == 7);
    movieStopRequested = 1;
    frameStatus = 2;
    assert(advanceMovie() && !advanceMovie() && stops == 1);
    closeMovie();
    assert(releases == 5 && movieStopped && movieFrameIndex == -1);
}

int main(int argc, char **)
{
    if (argc > 1) {
        int count = 0;
        while (fread(header, sizeof(header), 1, stdin)) {
            if (header[5] == 640) {
                checkStream("disc");
            } else {
                creates = 0;
                assert(openMovie("preview", 1) && !movieInfo.audioStreams);
                closeMovie();
            }
            ++count;
        }
        assert(count == 42);
        return 0;
    }
    checkBlendSelectors();
    header[1] = 4096;
    header[2] = 8192;
    header[5] = 640;
    header[6] = 480;
    header[8] = 2;
    checkStream(storyMovies[1]);
    assert(lastLevel == -6400);
    gameSave.data.musicVolume = 100;
    checkStream(storyMovies[1]);
    assert(lastLevel == 0);
    creates = enabled = 0;
    assert(!openMovie("with audio", 1) && enabled == 1 && movieStopped);
    closeMovie();
    header[8] = 0;
    checkDraw(0, 30);
    checkDraw(0x08000000, 25);
    creates = 0;
    failSurface = true;
    assert(openMovie(tutorialMovies[0][0], 1));
    assert(!advanceMovie());
    closeMovie();
}
