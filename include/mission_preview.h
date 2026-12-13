#pragma once

#include "mission.h"

struct PreviewAudio {
    unsigned short music, narration;
};

struct PreviewTiming {
    short frames, pixels;
};

struct MissionPreview : Task {
    unsigned *result;
    int phase;
    float nearScroll, farScroll;
    short frame, duration, sheets, volume;
    int unknown38[2];
    SpritePacket sprites[5];
};

extern SpriteLayout localizedPreview[5], japanesePreview[5];
extern PreviewAudio previewAudio[3][13];
extern PreviewTiming previewTiming[6][3][13];

MissionPreview *openMissionPreview(unsigned *result, int stage);
void runMissionPreview(void *data);
