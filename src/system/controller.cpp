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
int readPad(int player, int slot, unsigned char *data)
{
    unsigned short stickAxis;
    if (playerPort[player] < 0)
        return 32;
#define PACKET data
#include "pack_controller.inl"
    return 32;
}

int hasTwoControllers()
{
    unsigned count = 0;
    for (unsigned i = 0; i < 4; ++i) {
        if (controllerPorts[i].handle)
            ++count;
    }
    if (count >= 2)
        return 1;
    return 0;
}

int bothControllersPresent()
{
    if (playerPort[0] >= 0 && playerPort[1] >= 0 &&
        controllerPorts[playerPort[0]].handle && controllerPorts[playerPort[1]].handle)
        return 1;
    return 0;
}

void selectPrimaryController()
{
    for (unsigned i = 0; i < 4; ++i) {
        if (controllerPorts[i].handle && controllerPorts[i].analog[0] > 0)
            playerPort[0] = i;
    }
}
