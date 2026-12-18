#include "application.h"
#include "effect_playback.h"
#include "effect_queue.h"
#include "input.h"
#include "movie.h"
#include "resource.h"
#include "screen_capture.h"
#include "stage_resources.h"
#include "view.h"

extern "C" unsigned __stdcall XInputSetState(void *handle, ControllerFeedback *feedback);
extern "C" ApiMatrix *__stdcall apiOrtho(ApiMatrix *out, float width, float height, float nearPlane, float farPlane);

#define SET_VIEW(camera, slot, center, view)                                              \
    from.x = (viewports[slot].centerX - center) + camera->eye.x;                          \
    from.y = -camera->eye.y + (viewports[slot].centerY - 2048.0f);                        \
    from.z = camera->eye.z;                                                               \
    look.x = (viewports[slot].centerX - center) + camera->target.x;                       \
    look.y = -camera->target.y + (viewports[slot].centerY - 2048.0f);                     \
    look.z = camera->target.z;                                                            \
    apiView((ApiMatrix *)&view, &from, &look, &up)

#define SET_PROJECTIONS(slot, halfWidth, projection, ortho)                               \
    bounds = ApiVector3(halfWidth * scale, 240.0f * scale, viewports[slot].nearPlane);     \
    apiPerspectiveOffCenter((ApiMatrix *)&projection, -bounds.x, bounds.x, -bounds.y,     \
                            bounds.y, viewports[slot].nearPlane, viewports[slot].farPlane); \
    apiOrtho((ApiMatrix *)&ortho, 2 * halfWidth, 480,                                     \
             viewports[slot].nearPlane, viewports[slot].farPlane)

int GameApplication::update()
{
    pollResourceReads();
    clearRecordedEffects();
    controllerCount = 0;
    unsigned i;
    for (i = 0; i < 4; ++i) {
        if (controllerPorts[i].handle && ((gameFlags & SplitScreen) || checkBothPads) &&
            hasTwoControllers() && !onlineSessionActive()) {
            if (playerPort[0] >= 0 && playerPort[1] < 0 && playerPort[0] != i &&
                (controllerPorts[i].buttons & Start))
                playerPort[1] = i;
            activePort = &ports[i];
            ++controllerCount;
        }
    }

    ApiVector3 from(0, 0, 0), look(0, 0, 0), up(0, 1, 0);
    if (gameFlags & SplitScreen) {
        float scale;
        ApiVector3 bounds;
        if (isSessionConnected()) {
            if (isSessionHost()) {
                SET_VIEW(primaryCamera, 1, 1888.0f, firstViewMatrix);
                scale = viewports[1].nearPlane / viewports[1].focalLength;
                SET_PROJECTIONS(1, 320.0f, firstProjection, firstOrtho);
            }
            // The host also computes the second view. A guest skips only the first.
            SET_VIEW(secondaryCamera, 2, 2208.0f, secondViewMatrix);
            scale = viewports[2].nearPlane / viewports[2].focalLength;
            SET_PROJECTIONS(2, 320.0f, secondProjection, secondOrtho);
        } else {
            SET_VIEW(primaryCamera, 1, 1888.0f, firstViewMatrix);
            scale = viewports[1].nearPlane / viewports[1].focalLength;
            SET_PROJECTIONS(1, 160.0f, firstProjection, firstOrtho);
            SET_VIEW(secondaryCamera, 2, 2208.0f, secondViewMatrix);
            scale = viewports[2].nearPlane / viewports[2].focalLength;
            SET_PROJECTIONS(2, 160.0f, secondProjection, secondOrtho);
        }
    } else {
        SET_VIEW(primaryCamera, 0, 2048.0f, firstViewMatrix);
        float scale = viewports[0].nearPlane / viewports[0].focalLength;
        ApiVector3 bounds;
        SET_PROJECTIONS(0, 320.0f, firstProjection, firstOrtho);
        SetTransform(ProjectionSlot, &firstProjection);
    }

    if (storyMoviePlaying) {
        if ((combined.pressed & Start) || combined.analogPressed[0]) {
            movieTime = 1000.0f;
            movieStopRequested = 1;
        }
        storyMoviePlaying = advanceMovie();
        if (!storyMoviePlaying) {
            setCaptureSize(1280, 480);
            closeMovie();
            SetGammaRamp(2, &normalRamp);
            storyMovie = 0;
            storyMoviePlaying = 0;
        }
    } else if (storyMovie) {
        if (openStreamedMovie(storyMovies[storyMovie - 1])) {
            setCaptureSize(640, 240);
            gameFlags &= ~0x01800000;
            if (gameFlags & Timing50Hz)
                setMovieRate(25);
            else
                setMovieRate(30);
            movieFullScreen = 1;
            for (i = 0; i < 256; ++i)
                movieRamp.red[i] = movieRamp.green[i] = movieRamp.blue[i] = (unsigned char)i;
            SetGammaRamp(2, &movieRamp);
            movieRect[0] = 0;
            movieRect[1] = 0;
            movieRect[2] = 640;
            movieRect[3] = 480;
            storyMoviePlaying = 1;
        }
    }

#define PORT ports[playerPort[player]]
    {
        for (unsigned player = 0; player < 2; ++player) {
            if (onlineSessionActive() && player == 1)
                break;
            if (playerPort[player] >= 0 && PORT.handle && PORT.feedback.status != 997) {
                unsigned short left = (unsigned short)(leftMotor[player] * 65535.0f);
                unsigned short right = (unsigned short)(rightMotor[player] * 65535.0f);
                if (PORT.feedback.left != left || PORT.feedback.right != right) {
                    PORT.feedback.left = left;
                    PORT.feedback.right = right;
                    XInputSetState(PORT.handle, &PORT.feedback);
                }
            }
        }
    }
#undef PORT
    releaseStartupResources();
    return 0;
}
