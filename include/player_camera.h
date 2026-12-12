#pragma once

#include "stage.h"

enum PlayerCameraFlags {
    LockView = 2,
    ManualLook = 4,
    WaitWhiteRelease = 8,
    HoldCameraMode = 16
};

struct PlayerCamera : Task {
    Actor *owner, *subject;
    unsigned short flags;
    short action;
    int mode;
};

extern PlayerCamera *playerCameras[2];
extern unsigned short stageView;

void bindCameraSubject(short player, Actor *subject, int mode, int shot);
void restoreCameraSubject(short player);
void lockPlayerView(short player);
void unlockPlayerView(short player);
unsigned short playerCameraFlags(short player);
void addPlayerCameraFlags(short player, unsigned short flags);
void refreshPlayerCamera(short player);
void updatePlayerView(void *task);
PlayerCamera *createPlayerCamera(Actor *owner);
