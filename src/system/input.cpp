#include "input.h"
#include "save.h"
#include "settings.h"

int initInput()
{
    int i, j;
    for (i = 0; i < 6; ++i) {
        pressHistory[0][i] = 0;
        pressHistory[1][i] = 0;
        stickHistory[0][i] = 0;
        stickHistory[1][i] = 0;
    }
    for (i = 0; i < 2; ++i) {
        previousButtons[i] = 0;
        pressIndex[i] = 0;
        stickIndex[i] = 0;
        padType[i] = -1;
        inputPhase[i] = 0;
        motorFrames[i] = 0;
        motorStrength[i][1] = 0;
        motorStrength[i][0] = 0;
        motorUpdate[i] = 0;
        for (j = 0; j < 8; ++j)
            motorCommand[i][j] = 0;
        repeatTimer[i] = 0;
        repeatInterval[i] = 15;
        keyInterval[i] = 5;
        if (releaseLanguage == Japanese) {
            confirmButton = ButtonA;
            cancelButton = ButtonB;
        } else {
            confirmButton = ButtonA;
            cancelButton = ButtonB;
        }
        resetInputCodes();
    }
    for (i = 0; i < 6; ++i) {
        sharedPressHistory[i] = 0;
        sharedStickHistory[i] = 0;
    }
    sharedPrevious = 0;
    sharedPressIndex = 0;
    sharedStickIndex = 0;
    inputOption = 0;
    sharedRepeatTimer = 0;
    sharedInterval = 15;
    sharedKeyInterval = 5;
    return 1;
}

void resetInput(int player)
{
    int i;
    inputPhase[player] = 0;
    padType[player] = -1;
    heldButtons[player] = 0;
    previousButtons[player] = 0;
    pressedButtons[player] = 0;
    releasedButtons[player] = 0;
    recentButtons[player] = 0;
    sticks[player].all = 0;
    sticks[player].axis[0] = 0;
    sticks[player].axis[1] = 0;
    sticks[player].axis[2] = 0;
    sticks[player].axis[3] = 0;
    for (i = 0; i < 4; ++i)
        sticks[player].axis[i] = 0;
    for (i = 4; i <= 7; ++i)
        sticks[player].axis[i - 4] = 4;
    motorFrames[player] = 0;
    motorStrength[player][1] = 0;
    motorStrength[player][0] = 0;
    motorUpdate[player] = 0;
    motorCommand[player][1] = 0;
    motorCommand[player][0] = 0;
    stickButtons[player] = 0;
    previousStickButtons[player] = 0;
    recentStickButtons[player] = 0;
    stickPressed[player] = 0;
    stickHeading[player] = 0;
    stickSpeed[player] = 0;
    rightStickMoved[player] = 0;
}

void vibrate(int player, short small, short large, int frames)
{
    if ((player == 0 || player == 1) && gameSave.data.vibration[playerPort[player]]) {
        motorUpdate[player] = 1;
        motorStrength[player][0] = small;
        motorStrength[player][1] = large;
        motorFrames[player] = frames;
    }
}

void forceVibration(int player, short small, short large, int frames)
{
    if (player == 0 || player == 1) {
        motorUpdate[player] = 1;
        motorStrength[player][0] = small;
        motorStrength[player][1] = large;
        motorFrames[player] = frames;
    }
}

void stopVibration(int player)
{
    if (player < 0)
        return;
    motorUpdate[player] = 0;
    motorStrength[player][0] = 0;
    motorStrength[player][1] = 0;
    motorFrames[player] = 0;
    motorCommand[player][0] = 0;
    motorCommand[player][1] = 0;
    setPadMotors(player, 0, motorCommand[player]);
}

unsigned repeatKeys(int player)
{
    unsigned mask = 0;
    unsigned input = heldButtons[player] | stickButtons[player];
    unsigned edges = pressedButtons[player] | stickPressed[player];
    int i;
    for (i = 0; i < 16; ++i) {
        if ((1 << i) & input) {
            if (keyTimer[i][player]) {
                --keyTimer[i][player];
            } else {
                keyTimer[i][player] = keyInterval[player];
                mask |= 1 << i;
            }
            if ((1 << i) & edges) {
                keyTimer[i][player] = keyInterval[player] * 5;
                mask |= 1 << i;
            }
        }
    }
    return mask;
}
