#include "application.h"
#include "dialog.h"
#include "linkage.h"

extern "C" unsigned __stdcall XGetLaunchInfo(unsigned *type, LaunchData *data);

DATA_SECTION unsigned launchType = 0;
DATA_SECTION LaunchData launchData = {};

GameApplication::GameApplication()
{
    interval = 0x80000001;
    multisampling = 0x41021;
    presentFlags = 0x100;
    activePort = &combined;
    black = 0;
    white = 255;
    leftMotor[0] = 0;
    leftMotor[1] = 0;
    rightMotor[0] = 0;
    rightMotor[1] = 0;
    playerPort[0] = playerPort[1] = UnassignedPort;
    setWarning(NoWarning);
    XGetLaunchInfo(&launchType, &launchData);
    queryOnlineState();
}
