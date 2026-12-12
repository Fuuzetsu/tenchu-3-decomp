#include "doors.h"
#include "stage.h"

DoorManager *keyDoors;

int unlockAreaDoor()
{
    for (int i = 0; i < keyDoors->count; ++i) {
        if (keyDoors->definitions[keyDoors->doors[i].definition].area == currentArea &&
            keyDoors->doors[i].locked) {
            keyDoors->doors[i].locked = 0;
            return 1;
        }
    }
    return 0;
}

void resetDoorLocks()
{
    for (int i = 0; i < keyDoors->count; ++i) {
        if (keyDoors->doors[i].resettable == 1)
            keyDoors->doors[i].locked = 1;
    }
}
