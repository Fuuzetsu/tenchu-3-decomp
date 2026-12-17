#include "session_frames.h"
#include "hud_frames.h"
#include "linkage.h"
#include "paired_effect.h"
#include "recorded_frame.h"
#include "scene_actor.h"
#include "session_packet.h"

extern "C" void *memset(void *out, int value, unsigned size);
extern "C" void srand(unsigned seed);

DATA_SECTION SessionMarkers sessionMarkers = {};
DATA_SECTION unsigned sessionSeed = 0;
DATA_SECTION int framesPerEnemy = 0;

// Only the reset writes to these slots in the retail executable.
DATA_SECTION unsigned char unused4788[2] = {};
DATA_SECTION unsigned char unused8e70[2] = {};
DATA_SECTION int unused8634 = 0;
DATA_SECTION int unused8e88 = 0;

void resetSessionFrames()
{
    sessionFrame = 1;
    srand(sessionSeed);
    memset(playerInputFrames, 0, sizeof(playerInputFrames));
    memset(loadoutFrames, 0, sizeof(loadoutFrames));
    memset(alertFrames, 0, sizeof(alertFrames));
    memset(objectiveFrames, 0, sizeof(objectiveFrames));
    memset(&sessionMarkers, 0, sizeof(sessionMarkers));
    playerReadStalls = 0;
    hostPadWrite = 0;
    hostPadRead = 0;
    playerWriteIndex = 0;
    playerReadIndex = 0;
    recordingFrame = 0;
    viewPlaybackFrame = 0;
    playersPlayed = 0;
    playerFrameSteps = 0;
    effectReadFrame = 0;
    effectWriteFrame = 0;
    eventReadFrame = 0;
    eventWriteFrame = 0;
    memset(playerAnimationChanges, 0, sizeof(playerAnimationChanges));
    playerAnimationChanges[0].animation = 0xff;
    playerAnimationChanges[0].source = 0xff;
    playerAnimationChanges[1].animation = 0xff;
    playerAnimationChanges[1].source = 0xff;
    enemyWriteFrame = 0;
    playbackFrame = 0;
    unused4788[0] = 0;
    unused4788[1] = 0;
    unused8e70[0] = 0;
    unused8e70[1] = 0;
    unused8634 = 0;
    unused8e88 = 0;
    if (!stageActors.count)
        framesPerEnemy = 0;
    else
        framesPerEnemy = 60 / stageActors.count;
    lastMessageTime = sessionMilliseconds();
    jointLeader = 0;
    jointPlayback = 0;
    playbackPaused = 0;
    remotePlayback = 0;
    ignoreSessionTimeout = 0;
    playerFramesReady = 0;
    resetJointPlaybackMist();
    worldSequence = 0;
    inputSequence = 0;
    memset(&savedWriteFrames, 0, sizeof(savedWriteFrames));
}
