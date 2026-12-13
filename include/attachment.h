#pragma once

#include "stage.h"

struct EquipmentAttachment : ActorAttachment {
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
void redrawPairedAttachment(void *data);
void updateAttackSegment(ActorAttachment *item);
void updateTwinSegment(EquipmentAttachment *item);
extern Vec4 contactLight, trailContactColor, bodyContactColor;

void updateAttachmentTrail(EquipmentAttachment *item);
void drawAttachmentTrail(EquipmentAttachment *item);
void updateShortTrail(EquipmentAttachment *item);
void drawShortTrail(EquipmentAttachment *item);
void updateAttachmentBlood(EquipmentAttachment *item);
void drawAttachmentBlood(EquipmentAttachment *item);
void createTuba(EquipmentAttachment *item);
