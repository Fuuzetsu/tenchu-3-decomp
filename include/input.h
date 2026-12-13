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
extern unsigned sharedPressed, sharedButtons;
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

extern float sharedStickHeading;
extern unsigned sharedStickPressed;
extern StickAxes sharedSticks;
extern unsigned sharedRecentButtons;
extern short sharedStickSpeed;
extern short sharedRightStickMoved;
extern unsigned sharedMenuButtons;
extern unsigned sharedReleased;
extern unsigned sharedRecentStickButtons;
extern unsigned sharedStickButtons;
extern unsigned sharedPreviousStickButtons;
extern unsigned sharedRepeatButtons;
extern short sharedKeyTimer[16];
extern unsigned char sharedPadData[32];
void updateSharedInput();

int initInput();
void resetInput(int player);
int pollInput(int player);
int updateInput();
void vibrate(int player, short small, short large, int frames);
void forceVibration(int player, short small, short large, int frames);
void stopVibration(int player);
unsigned repeatKeys(int player);
void resetInputCodes();
unsigned checkInputCodes();

enum InputCode {
    HealFirst = 1, HealSecond = 2, ReviveFirst = 4, ReviveSecond = 8,
    AddStealth = 0x10, FillStealth = 0x20, FirstSkillMenu = 0x40, SecondSkillMenu = 0x80,
    ScoreDisplay = 0x100, ScoreBonus = 0x200, EnableItems = 0x400, Restock = 0x800,
    ItemMenuOption = 0x1000, AllCharacters = 0x2000, AllMissions = 0x4000, AllLayouts = 0x8000,
    ToggleMode = 0x20000, MultiplyFirst = 0x100000, MultiplySecond = 0x200000,
    ReviveActors = 0x400000, SaveOption = 0x800000, UnlockAll = 0x1000000, BoostDamage = 0x2000000,
    FirstSkills = 0x4000000, SecondSkills = 0x8000000, TitleOption = 0x10000000,
    ExtraMission = 0x20000000, RegionalOption = 0x40000000
};
unsigned remapButtons(unsigned buttons, int player);
extern signed char autoRevive[2];

extern int menuRepeatBlocked;
int menuInputBlocked();
int suppressMenuRepeat();
void setMenuRepeatBlock(int value);
