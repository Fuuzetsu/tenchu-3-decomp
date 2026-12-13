#pragma once

#include "stage.h"

struct ModelAttachment : ActorAttachment {
    float intensity;
    Vec4 trail[8][2];
    unsigned char unknown398[0x104];
    unsigned char work[0x370];
    int area;
};

ActorAttachment *replaceAttachment(int id, int mode, ActorAttachment *current);
void retireAttachment(void *data);
void updateModelAttachment(void *data);
void redrawModelAttachment(void *data);
void updatePairedAttachment(void *data);
void updateEmptyAttachment(void *data);
void updateRemoteAttachment(void *data);
void updateRemotePair(void *data);
void updateRemoteEmpty(void *data);
void retireAttachmentPair(ActorAttachment *current);
void redrawPairedAttachment(void *data);
void updateAttackSegment(ActorAttachment *item);
void updateTwinSegment(ModelAttachment *item);
extern Vec4 contactLight, trailContactColor, bodyContactColor;

void updateAttachmentTrail(ModelAttachment *item);
void drawAttachmentTrail(ModelAttachment *item);
void updateShortTrail(ModelAttachment *item);
void drawShortTrail(ModelAttachment *item);
void updateAttachmentBlood(ModelAttachment *item);
void drawAttachmentBlood(ModelAttachment *item);
void createTuba(ModelAttachment *item);
