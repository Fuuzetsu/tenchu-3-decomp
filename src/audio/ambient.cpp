#include "ambient_sound.h"
#include "character.h"
#include "linkage.h"
#include "mission_event.h"

DATA_SECTION int ambientCount = 0;
DATA_SECTION unsigned ambientCameraFlags = 0;
DATA_SECTION AmbientSound *ambientSounds[16] = {};

// The top bit marks an additional segment sharing an existing channel.
DATA_SECTION RiverSegment stage0Rivers[12] = {
    {1700, -8350, 730, -8350, -1350, 3827, 20, 200, 400},
    {730, -9000, 730, -10500, -1250, 3826, 21, 200, 400},
    {850, -11030, 1300, -11600, -1250, 3827, 22, 200, 400},
    {2550, -4630, 2550, -2150, -1450, 3827, 0x8000 | 22, 200, 400},
    {2580, -1530, 3600, -1530, -1450, 3827, 0x8000 | 21, 200, 400},
    {6226, -1612, 6226, -100, -1550, 3826, 19, 200, 400},
    {6954, -1770, 7362, -1770, -1750, 3826, 0x8000 | 22, 200, 400},
    {10990, -2825, 9720, -2825, -910, 3826, 0x8000 | 22, 200, 400},
    {9437, -3415, 8840, -3793, -907, 3826, 0x8000 | 20, 200, 400},
    {8930, -4550, 9410, -5545, -460, 3826, 0x8000 | 21, 200, 400},
    {9329, -5710, 9272, -6780, 0, 3826, 0x8000 | 19, 200, 400},
    {9640, -6800, 10324, -6836, 0, 3826, 0x8000 | 22, 200, 400}
};
DATA_SECTION RiverSegment stage3Rivers[3] = {
    {7700, -11655, 1300, -11655, -250, 3827, 22, 200, 400},
    {650, -11869, 650, -7100, -300, 3826, 20, 200, 400},
    {1300, -7150, 4000, -7150, -300, 3827, 0x8000 | 22, 200, 400}
};
DATA_SECTION RiverSegment stage1Rivers[1] = {
    {7200, -21780, 7200, -16160, -1190, 3827, 22, 200, 400}
};
DATA_SECTION RiverSegment stage4Rivers[3] = {
    {13587, -11947, 14100, -11777, -2950, 3826, 22, 200, 400},
    {14510, -10955, 14589, -10327, -3057, 3827, 21, 200, 400},
    {13613, -9710, 13885, -10256, -3088, 3827, 20, 200, 400}
};
DATA_SECTION float stage3Hives[6] = {
    3607, -820, -9503,
    7533, -1400, -2379
};
DATA_SECTION float stage6Hives[3] = {
    3370, -4400, -2050
};

void startAmbientSounds()
{
    int i;
    Actor *actor = playerActors[0];
    ambienceDepth = 0;
    ambientCount = 0;
    ambientCameraFlags = 0;
    for (i = 0; i < 16; ++i)
        ambientSounds[i] = 0;
    switch (currentStage) {
    default:
        break;
    case 0:
        if (actor->category == Tesshu)
            startRiverSounds(12, 10800, stage0Rivers);
        else
            startRiverSounds(12, 10, stage0Rivers);
        break;
    case 1:
        startRiverSounds(1, 10, stage1Rivers);
        break;
    case 3:
        if (actor->category != 4)
            startStage3Sound();
        if (actor->category == Tesshu) {
            startRiverSounds(3, 10800, stage3Rivers);
            startHiveSounds(2, 10800, 19, 3829, 110, stage3Hives);
        } else {
            startRiverSounds(3, 10, stage3Rivers);
            startHiveSounds(2, 10, 19, 3829, 110, stage3Hives);
        }
        break;
    case 4:
        startRiverSounds(3, 10, stage4Rivers);
        startWaterfallSounds();
        break;
    case 6:
        startHiveSounds(1, 10, 22, 3829, 110, stage6Hives);
        break;
    case 17:
        startStage17Sound();
        break;
    }
}

void stopAmbientSounds()
{
    for (int i = 0; i < 16; ++i) {
        AmbientSound *sound = ambientSounds[i];
        if (sound) {
            sound->active = 0;
            ambientSounds[i] = 0;
        }
    }
    ambientCount = 0;
    stopStageAmbience();
}

void unregisterAmbient(AmbientSound *sound)
{
    if (ambientCount) {
        for (int i = 0; i < 16; ++i) {
            if (sound == ambientSounds[i]) {
                ambientSounds[i] = 0;
                --ambientCount;
                break;
            }
        }
    }
}

int registerAmbient(AmbientSound *sound)
{
    int i;
    int freeSlot = -1;
    for (i = 0; i < 16; ++i) {
        if (!ambientSounds[i]) {
            ambientSounds[i] = sound;
            ++ambientCount;
            freeSlot = i;
            sound->active = 1;
            sound->phase = 0;
            sound->lastFrame = 0;
            sound->delay = 0;
            setOrigin(&sound->position);
            break;
        }
    }
    return freeSlot;
}
