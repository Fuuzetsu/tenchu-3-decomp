#include "player_frame.h"
#include "linkage.h"

extern "C" void *memcpy(void *out, const void *in, unsigned size);
extern "C" void *memset(void *out, int value, unsigned size);
extern int sessionHost;

DATA_SECTION PlayerInputFrame playerInputFrames[PlaybackFrames] = {};
DATA_SECTION int playerReadIndex = 0;
DATA_SECTION int playerWriteIndex = 0;
DATA_SECTION SavedWriteFrames savedWriteFrames = {};
DATA_SECTION int playerFramesReady = 0;
DATA_SECTION int playerFrameSteps = 0;
DATA_SECTION int playerReadStalls = 0;
DATA_SECTION int playbackPaused = 0;
DATA_SECTION unsigned inputSequence = 0;
DATA_SECTION unsigned worldSequence = 0;

void recordPlayerInput()
{
    Actor *actor = playerActors[1];
    if (sessionHost || !actor)
        return;
    playerInputFrames[playerWriteIndex].buttons = actor->buttons;
    playerInputFrames[playerWriteIndex].recent = actor->recentButtons;
    playerInputFrames[playerWriteIndex].pressed = actor->pressedButtons;
    playerInputFrames[playerWriteIndex].sticks = actor->stickAxes;
    playerInputFrames[playerWriteIndex].speed = actor->stickSpeed;
    playerInputFrames[playerWriteIndex].heading = stickHeading[0];
    playerInputFrames[playerWriteIndex].repeat = repeatButtons[0];
    if (++playerWriteIndex >= PlaybackFrames)
        playerWriteIndex = 0;
    if (playerWriteIndex % InputBatchSize == 0)
        sendPlayerInput();
}

void receivePlayerInput(PlayerInputBatch batch)
{
    int group, frame;
    if (batch.sequence < inputSequence) {
        // The late frame calculation is discarded. The copy still lands at the write cursor.
        int age = worldSequence - batch.sequence;
        age = (PlaybackFrames - age + recordingFrame) % PlaybackFrames;
        savedWriteFrames.player = playerWriteIndex;
    } else if (batch.sequence > inputSequence) {
        int delta = batch.sequence - inputSequence;
        int batches = delta / InputBatchSize;
        int source = (playerWriteIndex + PlaybackFrames - InputBatchSize) % PlaybackFrames;
        source = (source + InputBatchSize - 1) % PlaybackFrames;
        for (group = 0; group < batches; ++group) {
            memset(&playerInputFrames[playerWriteIndex], 0, sizeof(batch.frames));
            for (frame = 0; frame < InputBatchSize; ++frame) {
                playerInputFrames[playerWriteIndex + frame].buttons = playerInputFrames[source].buttons;
                playerInputFrames[playerWriteIndex + frame].recent = playerInputFrames[source].recent;
                playerInputFrames[playerWriteIndex + frame].repeat = playerInputFrames[source].repeat;
                playerInputFrames[playerWriteIndex + frame].sticks.all = 0x04040404;
            }
            playerFramesReady += InputBatchSize;
            playerWriteIndex += InputBatchSize;
            if (playerWriteIndex >= PlaybackFrames)
                playerWriteIndex = 0;
        }
        playbackPaused = 0;
        remotePlayback = 1;
        inputSequence = batch.sequence;
    }
    memcpy(&playerInputFrames[playerWriteIndex], batch.frames, sizeof(batch.frames));
    playbackPaused = 0;
    remotePlayback = 1;
    if (batch.sequence < inputSequence) {
        playerWriteIndex = savedWriteFrames.player;
    } else {
        playerFramesReady += InputBatchSize;
        playerWriteIndex += InputBatchSize;
        if (playerWriteIndex >= PlaybackFrames)
            playerWriteIndex = 0;
        inputSequence += InputBatchSize;
    }
}

#define CATCH_UP(queued)                                                   \
    if (queued > 60) {                                                     \
        playerReadIndex = (playerReadIndex + InputBatchSize) % PlaybackFrames; \
        playerFramesReady -= InputBatchSize;                                \
    } else if (queued > 8) {                                               \
        playerReadIndex = (playerReadIndex + 1) % PlaybackFrames;            \
        playerFramesReady -= 1;                                            \
    }

void readRemoteInput()
{
    if (getGameMode() == InMission) {
        Actor *actor = playerActors[1];
        if (!actor)
            return;
        actor->buttons = playerInputFrames[playerReadIndex].buttons;
        actor->recentButtons = playerInputFrames[playerReadIndex].recent;
        actor->pressedButtons = playerInputFrames[playerReadIndex].pressed;
        actor->stickAxes = playerInputFrames[playerReadIndex].sticks;
        actor->stickSpeed = playerInputFrames[playerReadIndex].speed;
        stickHeading[actor->playerIndex] = playerInputFrames[playerReadIndex].heading;
        sticks[actor->playerIndex] = playerInputFrames[playerReadIndex].sticks;
        repeatButtons[actor->playerIndex] = playerInputFrames[playerReadIndex].repeat;
        pressedButtons[actor->playerIndex] = actor->pressedButtons;
        if (playerFramesReady) {
            if (playerWriteIndex > playerReadIndex) {
                CATCH_UP(playerWriteIndex - playerReadIndex)
            } else if (playerWriteIndex < playerReadIndex) {
                CATCH_UP(playerWriteIndex + PlaybackFrames - playerReadIndex)
            }
            if (++playerReadIndex >= PlaybackFrames)
                playerReadIndex = 0;
            if (playerReadIndex == playerWriteIndex) {
                if (--playerReadIndex < 0)
                    playerReadIndex = 0;
                ++playerReadStalls;
            }
            --playerFramesReady;
        }
    }
}

void updateClientInput()
{
    if (!playbackPaused && getGameMode() == InMission)
        recordPlayerInput();
}
