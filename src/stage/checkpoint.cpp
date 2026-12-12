#include "camera_control.h"
#include "linkage.h"
#include "pause.h"
#include "screen.h"
#include "stage.h"

DATA_SECTION int checkpointPending = 0;
DATA_SECTION int checkpointLayer = 0;
DATA_SECTION Vec4 checkpointPosition = {};
DATA_SECTION float checkpointHeading = 0.0f;

void requestCheckpoint()
{
    if (gameFlags & SplitScreen)
        return;
    checkpointPending = 1;
}

void saveCheckpoint()
{
    Actor *player;
    if (gameFlags & SplitScreen)
        return;
    if (controlLocks & 1)
        return;
    if (!checkpointPending)
        return;
    player = playerActors[0];
    if (player) {
        if ((player->stateFlags & 0x200) || (player->stateFlags & 0x20) ||
            (player->stateFlags & 0x400) || (player->stateFlags & 0x800000) ||
            (player->stateFlags & 0x8000))
            return;
        checkpointLayer = player->areaLayer;
        checkpointPosition.x = player->lighting.position.x;
        checkpointPosition.y = player->lighting.position.y;
        checkpointPosition.z = player->lighting.position.z;
        checkpointHeading = player->lighting.rotation.y;
        checkpointPending = 0;
    }
}

void restoreCheckpoint()
{
    Actor *player;
    if (gameFlags & SplitScreen)
        return;
    player = playerActors[0];
    if (player) {
        player->areaLayer = checkpointLayer;
        player->lighting.position.x = checkpointPosition.x;
        player->lighting.position.y = checkpointPosition.y;
        player->lighting.position.z = checkpointPosition.z;
        player->lighting.rotation.y = checkpointHeading;
        copyVector(&player->lighting.origin, &player->lighting.position);
        copyVector(&player->previousPosition, &player->lighting.position);
        copyVector(&player->stagePosition, &player->lighting.position);
        copyVector(&player->position, &player->lighting.position);
        resetCameraController(cameraControllers[0], &player->lighting.position, player->lighting.rotation.y, 0);
    }
}
