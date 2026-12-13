#pragma once

#include "sprite.h"
#include "task.h"

struct MissionSelection : Task {
    unsigned *choice;
    int unknown24, phase, scroll;
    float frontU, backU;
    short mission, layout, oldMission, oldLayout;
    unsigned char result, reserved41[0x37];
    // The legacy hook reads texture slots beyond the ten old pages.
    // On Xbox these IDs overlap the sprite packets and the hook is empty.
    union {
        struct {
            void *pages[10];
            SpritePacket labels[20];
        };
        void *legacySlots[64];
    };
};

extern SpriteLayout missionLabels[20], missionMovie, missionNumbers[12];
extern SpriteLayout missionNames[3][12], missionRoutes[3][10];
extern SpriteLayout selectedRanks[6], otherRanks[6], selectedTesshuRanks[6], otherTesshuRanks[6];
extern short missionMarkers[31][2];

MissionSelection *openMissionSelection(unsigned *choice);
void loadMissionSelection(void *data);
void updateMissionSelection(void *data);
