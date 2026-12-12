#include "controller.h"
#include "dialog.h"
#include "linkage.h"
#include "stage.h"
#include "screen.h"

DATA_SECTION int playerPort[2] = {};
DATA_SECTION float leftMotor[2] = {};
DATA_SECTION float rightMotor[2] = {};
DATA_SECTION int forceControllerCheck = 0;
DATA_SECTION int checkBothPads = 0;
DATA_SECTION unsigned short controllerFlags = 0;

extern int onlineEnabled, sessionConnected, sessionHost;

int onlineSessionActive()
{
    return onlineEnabled && sessionConnected;
}

int isSessionConnected()
{
    return sessionConnected;
}

int isSessionHost()
{
    return sessionHost;
}

int padState(int player, int slot)
{
    if (playerPort[player] == UnassignedPort)
        return 0;

    if (!controllerPorts[playerPort[player]].handle) {
        switch (getGameMode()) {
        case 0:
        case 2:
        case 10:
            break;
        default:
            if (!(missionFlags & 1) && gameplaySuspended() && !forceControllerCheck)
                break;
            if ((missionFlags & 1) && !forceControllerCheck)
                break;
            if (controllerFlags & 1)
                break;
            if ((gameFlags & 0x01000000) && !forceControllerCheck)
                break;
            if ((gameFlags & SplitScreen) || checkBothPads) {
                if (onlineSessionActive()) {
                    if (player == 0)
                        setWarning(ControllerWarning);
                } else {
                    setWarning(ControllerWarning);
                }
            } else {
                if (player == 0)
                    setWarning(ControllerWarning);
            }
        }
        return 0;
    }
    return 6;
}

int padInfo(int player, int slot, int query, int index)
{
    return 7;
}

int setPadMotors(int player, int slot, const unsigned char *power)
{
    rightMotor[player] = power[1] / 255.0f;
    leftMotor[player] = rightMotor[player];
    return 1;
}

// The downstream input decoder expects an active-low packet, with the
// right stick first and both Y axes increasing downwards.
#define PAD controllerPorts[playerPort[player]]
#define PRESSURE_BIT(i) ((PAD.analog[i] > 0) << (i))

int readPad(int player, int slot, unsigned char *data)
{
    unsigned short axis;
    if (playerPort[player] < 0)
        return 32;
    data[0] = 0;
    data[1] = 0x70;
    data[2] = (PRESSURE_BIT(0) | PRESSURE_BIT(1) | PRESSURE_BIT(2) | PRESSURE_BIT(3) |
               PRESSURE_BIT(4) | PRESSURE_BIT(5) | PRESSURE_BIT(6) | PRESSURE_BIT(7)) ^ 0xff;
    data[3] = PAD.buttons ^ 0xff;
    axis = PAD.rightX + 32768;
    data[4] = axis * 255 / 65535;
    axis = -(PAD.rightY - 32767);
    data[5] = axis * 255 / 65535;
    axis = PAD.leftX + 32768;
    data[6] = axis * 255 / 65535;
    axis = -(PAD.leftY - 32767);
    data[7] = axis * 255 / 65535;
    data[8] = 0;
    data[9] = 0;
    data[10] = 0;
    data[11] = 0;
    data[12] = 0;
    data[13] = 0;
    data[14] = 0;
    data[15] = 0;
    data[16] = 0;
    data[17] = 0;
    data[18] = 0;
    data[19] = 0;
    return 32;
}
