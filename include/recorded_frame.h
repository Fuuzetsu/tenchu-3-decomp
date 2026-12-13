#pragma once

#include "effect_playback.h"
#include "enemy_playback.h"

struct RecordedFrame {
    unsigned char itemStart, itemCount, rotatedStart, rotatedCount;
    unsigned char shortStart, shortCount, longStart, longCount;
    union {
        PackedItem items[32];
        RotatedItem rotated[16];
        ShortEffect brief[32];
        LongEffect full[16];
    };
};

extern RecordedFrame effectFrames[PlaybackFrames];
extern int effectWriteFrame, effectReadFrame;
int recordedItemFormat(unsigned short model);
void recordLegacyItem(ModelLighting *item);
void packRecordedFrame();
void drawRecordedItems();
void playRecordedEffects();
void playRecordedEffect(LongEffect *effect);
void tickRecordedTimers();

void packEffectDirection(short *out, Vec4 *direction);
void unpackEffectDirection(Vec4 *out, const short *direction);
unsigned char effectActorId(void *data);
unsigned char effectModelId(ModelLighting *model);
Actor *effectActor(unsigned char id);
extern Vec4 recordedPositions[32];
extern int recordedTimers[32];
extern unsigned char recordedEffectId;
extern unsigned recordedEffectMask;
unsigned char allocateEffectId();
void freeEffectId(unsigned char id);

struct RecordedView {
    float focalLength;
    float startEye[3], endEye[3];
    float startTarget[3], endTarget[3];
    unsigned unknown34;
};

extern RecordedView recordedViews[PlaybackFrames];
void recordCameraStart();
void playCameraStart();
void recordCameraEnd();
void playCameraEnd();
