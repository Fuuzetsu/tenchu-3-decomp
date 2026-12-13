#pragma once

#include "enemy_playback.h"
#include "stage.h"

#pragma pack(push, 2)
struct PlayerInputFrame {
    unsigned buttons, recent, pressed;
    StickAxes sticks;
    short speed;
    float heading;
    unsigned repeat;
    short unknown1a;
};
#pragma pack(pop)

extern PlayerInputFrame playerInputFrames[PlaybackFrames];
extern int playerReadIndex, playerFramesReady, playerFrameSteps;

void updateStagePlayer(void *data);
void redrawStagePlayer(void *data);
void updateEventPlayer(void *data);
void resolvePlayerContacts(Actor *actor);
void updatePlayerLockOn(Actor *actor);
int checkBladeClash(Actor *actor);

enum { InputBatchSize = 4 };

struct PlayerInputBatch {
    unsigned sequence;
    PlayerInputFrame frames[InputBatchSize];
};

extern unsigned inputSequence, worldSequence;
extern int playerWriteIndex, savedWriteIndex, playerReadStalls, playbackPaused;
void recordPlayerInput();
int sendPlayerInput();
void receivePlayerInput(PlayerInputBatch batch);
void readRemoteInput();
void updateClientInput();
