#include "game_math.h"
#include "input.h"
#include "screen.h"

// The Xbox port retains the pad initialization phases. These two calls
// resolve to the same zero-returning function as several unrelated stubs.
int padRequestState(unsigned player, int slot);
int setMotorMap(unsigned player, int slot, const unsigned char *map);

enum { ProbePad, ConfigureMotors, WaitForMotors, ReadButtons = 100 };

int pollInput(int player)
{
    unsigned i;
    int offset, state;
    heldButtons[player] = 0;
    stickButtons[player] = 0;
    sticks[player].axis[0] = 4;
    sticks[player].axis[1] = 4;

    state = padState(player, 0);
    if (state == 0) {
        if (inputPhase[player])
            resetInput(player);
        gameFlags &= ~(1 << player);
        return 0;
    }
    if (state == 6 || state == 2) {
        switch (inputPhase[player]) {
        case ProbePad:
            padType[player] = padInfo(player, 0, 1, 0);
            i = padType[player];
            if (i == 4 || i == 7) {
                i = padInfo(player, 0, 2, 0);
                if (i > 0) {
                    ++inputPhase[player];
                } else {
                    padType[player] = 0;
                    inputPhase[player] = ReadButtons;
                }
            } else {
                padType[player] = 0;
                inputPhase[player] = ReadButtons;
            }
            break;
        case ConfigureMotors:
            i = padRequestState(player, 0);
            if (i == 2)
                break;
            if (i == 0) {
                motorMap[player][0] = 0;
                motorMap[player][1] = 1;
                motorMap[player][5] = 0xff;
                motorMap[player][4] = 0xff;
                motorMap[player][3] = 0xff;
                motorMap[player][2] = 0xff;
                // The request result is used for both indices.
                setMotorMap(i, 0, motorMap[i]);
                ++inputPhase[player];
            } else {
                inputPhase[player] = ReadButtons;
            }
            break;
        case WaitForMotors:
            i = padRequestState(player, 0);
            if (i == 2)
                break;
            if (i == 0)
                padType[player] = 7;
            else
                padType[player] = 5;
            inputPhase[player] = ReadButtons;
            break;
        case ReadButtons:
            if (padType[player] > 0) {
                int kind = padInfo(player, 0, 1, 0);
                if (kind != 7) {
                    resetInput(player);
                    break;
                }

                if (readPad(player, 0, padData[player])) {
                    heldButtons[player] = ((padData[player][2] << 8) | padData[player][3]) ^ 0xffff;
                    gameFlags |= 1 << player;
                } else {
                    heldButtons[player] = 0;
                }

                if (previousButtons[player] != heldButtons[player])
                    repeatTimer[player] = 0;
                if (!repeatTimer[player]) {
                    repeatButtons[player] = heldButtons[player];
                    repeatTimer[player] = repeatInterval[player];
                } else {
                    repeatButtons[player] = 0;
                    --repeatTimer[player];
                }
                pressedButtons[player] = ~previousButtons[player] & heldButtons[player];
                releasedButtons[player] = ~heldButtons[player] & previousButtons[player];
                previousButtons[player] = heldButtons[player];

                pressHistory[player][pressIndex[player]] = pressedButtons[player];
                if (++pressIndex[player] >= 6)
                    pressIndex[player] = 0;
                recentButtons[player] = pressHistory[player][0];
                for (i = 1; i < 6; ++i)
                    recentButtons[player] |= pressHistory[player][i];

                sticks[player].all = 0x03030303;
                if (((padData[player][1] >> 4) & 15) == 7) {
                    offset = 0;
                    for (i = 4; i <= 7; ++i)
                        sticks[player].axis[i - 4] = (padData[player][i] + 16) >> 5;
                } else {
                    for (i = 4; i <= 7; ++i)
                        sticks[player].axis[i - 4] = 4;
                }

                // The movement thresholds use the larger axis, giving
                // the left stick a square dead zone.
                float x = padData[player][6] - 127.0f;
                float stickY = padData[player][7] - 127.0f;
                float magnitude = (absoluteValue(x)) > (absoluteValue(stickY))
                               ? absoluteValue(x) : absoluteValue(stickY);
                stickHeading[player] = magnitude > 40.0f ? headingXZ(x, stickY) : 6.2831855f;
                stickSpeed[player] = magnitude > 75.0f ? 2 : magnitude > 40.0f ? 1 : 0;

                if (sticks[player].axis[0] < 2 || sticks[player].axis[0] > 6)
                    rightStickMoved[player] = 1;
                else if (sticks[player].axis[1] < 2 || sticks[player].axis[1] > 6)
                    rightStickMoved[player] = 1;
                else
                    rightStickMoved[player] = 0;

                stickButtons[player] = heldButtons[player] & 0xfff0;
                if (sticks[player].axis[2] < 2)
                    stickButtons[player] |= Left;
                else if (sticks[player].axis[2] > 6)
                    stickButtons[player] |= Right;
                if (sticks[player].axis[3] < 2)
                    stickButtons[player] |= Up;
                else if (sticks[player].axis[3] > 6)
                    stickButtons[player] |= Down;
                stickPressed[player] = ~previousStickButtons[player] & stickButtons[player];
                previousStickButtons[player] = stickButtons[player];

                stickHistory[player][stickIndex[player]] = stickPressed[player];
                if (++stickIndex[player] >= 6)
                    stickIndex[player] = 0;
                recentStickButtons[player] = stickHistory[player][0];
                for (i = 1; i < 6; ++i)
                    recentStickButtons[player] |= stickHistory[player][i];

                if (motorUpdate[player]) {
                    motorUpdate[player] = 0;
                    motorCommand[player][0] = motorStrength[player][0] ? 1 : 0;
                    motorCommand[player][1] = motorStrength[player][1] & 0xff;
                    setPadMotors(player, 0, motorCommand[player]);
                } else if (motorFrames[player] > 0) {
                    if (--motorFrames[player] == 0) {
                        motorCommand[player][0] = 0;
                        motorCommand[player][1] = 0;
                        setPadMotors(player, 0, motorCommand[player]);
                    }
                }
            }
        }
    }
    return 1;
}
