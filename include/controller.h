#pragma once

// Platform state consumed by the port's pad packet adapter.
struct ControllerPort {
    unsigned short buttons;
    unsigned char analog[8];
    short leftX, leftY, rightX, rightY;
    unsigned char unknown12[0xbe];
    void *handle;
    unsigned char unknownD4[8];
};

enum { UnassignedPort = -2 };

extern ControllerPort controllerPorts[4];
extern int playerPort[2];
extern float leftMotor[2], rightMotor[2];
extern int forceControllerCheck, checkBothPads;
extern unsigned short controllerFlags;
extern unsigned short gameMode;

int onlineSessionActive();
unsigned short getGameMode();
int padState(int player, int slot);
int padInfo(int player, int slot, int query, int index);
int setPadMotors(int player, int slot, const unsigned char *power);
int readPad(int player, int slot, unsigned char *data);
