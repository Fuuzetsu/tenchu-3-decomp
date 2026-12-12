#include "camera_data.h"
#include "block_pool.h"
#include "linkage.h"

DATA_SECTION ShotBank shotBanks[3] = {};
DATA_SECTION EventCameraBank eventCameraBank = {};

void clearShotBanks()
{
    for (int i = 0; i < 3; ++i)
        shotBanks[i].buffer = 0;
}

void parseShotBanks()
{
    for (int i = 0; i < 3; ++i) {
        if (shotBanks[i].buffer) {
            shotBanks[i].header = (ShotHeader *)shotBanks[i].buffer;
            shotBanks[i].sequences = (ShotSequence *)(shotBanks[i].header + 1);
            shotBanks[i].phases = (ShotPhase *)(shotBanks[i].sequences + shotBanks[i].header->sequenceCount);
            shotBanks[i].shots = (CameraShot *)(shotBanks[i].phases + shotBanks[i].header->phaseCount);
            shotBanks[i].paths = (CameraPath *)(shotBanks[i].shots + shotBanks[i].header->shotCount);
            shotBanks[i].orbits = (CameraOrbit *)(shotBanks[i].paths + shotBanks[i].header->pathCount);
        }
    }
}

void releaseShotBanks()
{
    for (int i = 0; i < 3; ++i) {
        if (shotBanks[i].buffer)
            resourcePool.release(&shotBanks[i].buffer);
        shotBanks[i].buffer = 0;
    }
}

void clearEventCameras()
{
    eventCameraBank.buffer = 0;
}

void parseEventCameras()
{
    if (!eventCameraBank.buffer)
        return;
    eventCameraBank.header = (EventCameraHeader *)eventCameraBank.buffer;
    eventCameraBank.sequences = (EventCameraSequence *)(eventCameraBank.header + 1);
    eventCameraBank.keys = (EventCameraKey *)((char *)eventCameraBank.header +
        ((sizeof(EventCameraHeader) + eventCameraBank.header->sequenceCount * sizeof(EventCameraSequence) + 15) & ~15));
}

void releaseEventCameras()
{
    if (eventCameraBank.buffer)
        resourcePool.release(&eventCameraBank.buffer);
    eventCameraBank.buffer = 0;
}

void clearCameraData()
{
    clearEventCameras();
    clearShotBanks();
}

void releaseCameraData()
{
    releaseEventCameras();
    releaseShotBanks();
}
