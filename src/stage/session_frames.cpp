#include "session_frames.h"
#include "controller.h"
#include "health_display.h"
#include "linkage.h"
#include "model_draw.h"
#include "recorded_frame.h"
#include "session_packet.h"
#include "sound_frame.h"

DATA_SECTION SessionPad hostPadFrames[PlaybackFrames] = {};
DATA_SECTION int hostPadRead = 0;
DATA_SECTION int hostPadWrite = 0;
DATA_SECTION int enemyWriteFrame = 0;
DATA_SECTION int lastEnemyFrame = 0;
DATA_SECTION int eventReadFrame = 0;
DATA_SECTION int eventWriteFrame = 0;

#define ADVANCE(cursor)                             \
    if (++cursor >= PlaybackFrames)                  \
        cursor = 0

#define NEXT_BATCH(cursor)                          \
    cursor += InputBatchSize;                       \
    if (cursor >= PlaybackFrames)                    \
        cursor = 0

void advanceRecording()
{
    if (!sessionHost)
        return;
    ADVANCE(recordingFrame);
    soundFrames[recordingFrame].count = 0;
    healthFrames[recordingFrame].count = 0;
    ADVANCE(effectWriteFrame);
    ADVANCE(eventWriteFrame);
    if (recordingFrame % InputBatchSize == 0) {
        packPlayerFrames();
        packEnemyFrames();
        sendWorldFrames();
        NEXT_BATCH(viewPlaybackFrame);
        NEXT_BATCH(effectReadFrame);
        NEXT_BATCH(eventReadFrame);
    }
}

// The secondary cursors skip ahead from the already adjusted view.
#define SKIP_POSES(step)                                       \
    viewPlaybackFrame = (viewPlaybackFrame + step) % PlaybackFrames; \
    effectReadFrame = (viewPlaybackFrame + step) % PlaybackFrames;   \
    eventReadFrame = (viewPlaybackFrame + step) % PlaybackFrames;    \
    playerFramesReady -= step

#define CATCH_UP_POSES(queued)                \
    if (queued > 60) {                        \
        SKIP_POSES(InputBatchSize);           \
    } else if (queued > 8) {                  \
        SKIP_POSES(1);                        \
    }

#define CATCH_UP_ENEMIES(queued)                                         \
    if (queued > 60)                                                     \
        playbackFrame = (playbackFrame + InputBatchSize) % PlaybackFrames; \
    else if (queued > 8)                                                 \
        playbackFrame = (playbackFrame + 1) % PlaybackFrames

#define HOLD_LAST(cursor, end)             \
    if (cursor == end) {                   \
        if (--cursor < 0)                  \
            cursor = 0;                    \
    }

int updateGameSession()
{
    pollLinkStatus();
    if (sessionSuspended)
        return 1;
    sendSessionSignals();
    if (onlineEnabled) {
        sendHeartbeat();
        unsigned now = sessionMilliseconds();
        unsigned elapsed = now - lastMessageTime;
        if (elapsed > 8000) {
            if (!sessionClosing)
                closeSession();
            playbackPaused = 0;
            return 1;
        }
        while (1) {
            if (!receiveSessionPacket())
                break;
        }
        if (sessionSignals() & 4) {
            playbackPaused = 0;
            return 1;
        }
        if (playbackPaused)
            return 0;
    }
    if (onlineEnabled && !ignoreSessionTimeout && !peerReady) {
        if (sessionHost) {
            if (!playbackPaused) {
                hostPadFrames[hostPadWrite] = padPackets[playerPort[0]].pad;
                ADVANCE(hostPadWrite);
                if (playerFrameSteps) {
                    advanceRecording();
                    playerFrameSteps = 0;
                }
            }
            if (remotePlayback) {
                HOLD_LAST(hostPadRead, hostPadWrite);
                ADVANCE(hostPadRead);
                if (!playerFramesReady)
                    return 0;
            } else {
                return 0;
            }
            ++sessionFrame;
        } else {
            if (remotePlayback) {
                if (playerFramesReady && playersPlayed >= 2) {
                    if (viewPlaybackFrame != recordingFrame) {
                        playRecordedSounds();
                        playHealthDisplays();
                        playRecordedEffects();
                        if (recordingFrame > viewPlaybackFrame) {
                            CATCH_UP_POSES(recordingFrame - viewPlaybackFrame)
                        } else if (recordingFrame < viewPlaybackFrame) {
                            CATCH_UP_POSES(recordingFrame + PlaybackFrames - viewPlaybackFrame)
                        }
                        ADVANCE(viewPlaybackFrame);
                        HOLD_LAST(viewPlaybackFrame, recordingFrame);
                        ADVANCE(effectReadFrame);
                        HOLD_LAST(effectReadFrame, effectWriteFrame);
                        ADVANCE(eventReadFrame);
                        HOLD_LAST(eventReadFrame, eventWriteFrame);
                        playersPlayed = 0;
                        --playerFramesReady;
                    } else {
                        --viewPlaybackFrame;
                        ++playerReadStalls;
                    }
                }
                if (enemyWriteFrame > playbackFrame) {
                    CATCH_UP_ENEMIES(enemyWriteFrame - playbackFrame);
                } else if (enemyWriteFrame < playbackFrame) {
                    CATCH_UP_ENEMIES(enemyWriteFrame + PlaybackFrames - playbackFrame);
                }
                lastEnemyFrame = playbackFrame;
                ADVANCE(playbackFrame);
                HOLD_LAST(playbackFrame, enemyWriteFrame);
            }
            renderFrame = sessionFrame;
            ++sessionFrame;
        }
    }
    return 1;
}
