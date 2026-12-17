#pragma once

#include "actor_contact.h"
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
int useAlternatePlayerMoves(Actor *player);

extern ActorFrame playerFrames[2][PlaybackFrames];
extern int playersPlayed;
void recordPlayerFrames();
void playPlayerFrame(int index);
