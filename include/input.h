#pragma once

#include "controller.h"

enum Button {
    Up = 1, Down = 2, Left = 4, Right = 8, Start = 16, Back = 32,
    LeftThumb = 64, RightThumb = 128,
    ButtonA = 0x100, ButtonB = 0x200, ButtonX = 0x400, ButtonY = 0x800,
    BlackButton = 0x1000, WhiteButton = 0x2000, LeftTrigger = 0x4000, RightTrigger = 0x8000
};

union StickAxes {
    unsigned all;
    signed char axis[4];
};

extern unsigned inputCodes;
extern unsigned short inputOption;
extern unsigned heldButtons[2];
extern unsigned pressHistory[2][6];
extern short keyInterval[2];
extern unsigned menuButtons[2];
extern unsigned short inputPhase[2];
extern unsigned short sharedPressIndex;
extern unsigned previousButtons[2];
extern unsigned sharedPressHistory[6];
extern unsigned previousStickButtons[2];
extern unsigned char padData[2][32];
extern unsigned recentButtons[2];
extern unsigned pressedButtons[2];
extern short padType[2];
extern unsigned cancelButton;
extern float stickHeading[2];
extern unsigned stickPressed[2];
extern short motorStrength[2][2];
extern unsigned sharedStickHistory[6];
extern unsigned sharedPrevious;
extern unsigned short stickIndex[2];
extern unsigned short pressIndex[2];
extern unsigned short sharedInterval;
extern unsigned stickButtons[2];
extern unsigned short repeatTimer[2];
extern unsigned recentStickButtons[2];
extern unsigned char motorMap[2][8];
extern StickAxes sticks[2];
extern unsigned short repeatInterval[2];
extern unsigned char motorCommand[2][8];
extern unsigned confirmButton;
extern int motorFrames[2];
extern unsigned stickHistory[2][6];
extern short rightStickMoved[2];
extern short motorUpdate[2];
extern short stickSpeed[2];
extern unsigned short sharedStickIndex;
extern short sharedKeyInterval;
extern unsigned releasedButtons[2];
extern unsigned short sharedRepeatTimer;
extern unsigned repeatButtons[2];
extern short keyTimer[16][2];

int initInput();
void resetInput(int player);
int pollInput(int player);
void updateInput();
void vibrate(int player, short small, short large, int frames);
void forceVibration(int player, short small, short large, int frames);
void stopVibration(int player);
unsigned repeatKeys(int player);
void resetInputCodes();
unsigned checkInputCodes();
