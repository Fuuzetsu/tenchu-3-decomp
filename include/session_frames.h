#pragma once

#include "player_frame.h"

struct SessionPad {
    unsigned short buttons;
    unsigned char analog[8];
    short leftX, leftY, rightX, rightY;
};
#pragma pack(push, 2)
struct PadPacket {
    unsigned packet;
    SessionPad pad;
};
#pragma pack(pop)

extern PadPacket padPackets[4];
extern SessionPad hostPadFrames[PlaybackFrames];
extern int hostPadRead, hostPadWrite, enemyWriteFrame, lastEnemyFrame;
extern int eventReadFrame, eventWriteFrame;

int packPlayerFrames();
int packEnemyFrames();
int sendWorldFrames();
void advanceRecording();

struct SessionPoint { short x, y; };
struct SessionMarkers {
    int count;
    SessionPoint points[6];
};

extern SessionMarkers sessionMarkers;
extern unsigned sessionSeed;
extern int framesPerEnemy;
void resetSessionFrames();
