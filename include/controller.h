#pragma once

#include "game_state.h"

// Platform state consumed by the port's pad packet adapter.
struct ControllerFeedback {
    unsigned status;
    unsigned char header[62];
    unsigned short left, right;
};
struct ControllerPort {
    unsigned short buttons;
    unsigned char analog[8];
    short leftX, leftY, rightX, rightY;
    float normalizedLeftX, normalizedLeftY, normalizedRightX, normalizedRightY;
    unsigned short previous;
    unsigned analogPrevious[8];
    unsigned short pressed;
    unsigned analogPressed[8];
    unsigned packet;
    ControllerFeedback feedback;
    unsigned char unknownB8[0x18];
    void *handle;
    unsigned char unknownD4[8];
};

enum { UnassignedPort = -2 };

extern ControllerPort controllerPorts[4];
void pollControllerPorts(ControllerPort *ports);
extern int playerPort[2];
extern float leftMotor[2], rightMotor[2];
extern int forceControllerCheck, checkBothPads;
extern unsigned short controllerFlags;

int onlineSessionActive();
int isSessionConnected();
int isSessionHost();
int padState(int player, int slot);
int padInfo(int player, int slot, int query, int index);
int setPadMotors(int player, int slot, const unsigned char *power);
int readPad(int player, int slot, unsigned char *data);
int hasTwoControllers();
int bothControllersPresent();
void selectPrimaryController();
