#pragma once

#include "stage.h"

struct AttachmentRibbon {
    Vec4 tip[8], inner[8];
    short subdivisions, history;
};

struct AttachmentBlood {
    Vec4 position[20], velocity[20];
    short tile[20];
    float size[20];
    unsigned short alpha[20];
    short timer[20], phase[20];
};

struct EquipmentAttachment : ActorAttachment {
    float intensity;
    Vec4 trail[8][2];
    AttachmentRibbon ribbon;
    AttachmentBlood blood;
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

void updateSolidTrail(EquipmentAttachment *item);
void drawSolidTrail(EquipmentAttachment *item);
void updateCaptureTrail(EquipmentAttachment *item);
void drawCaptureTrail(EquipmentAttachment *item);
void updateAttachmentBlood(EquipmentAttachment *item);
void drawAttachmentBlood(EquipmentAttachment *item);
void createTuba(EquipmentAttachment *item);

void drawSolidRibbon(AttachmentRibbon *ribbon, EquipmentAttachment *item);
void drawCaptureRibbon(AttachmentRibbon *ribbon, EquipmentAttachment *item);
void drawAttachmentDrops(AttachmentBlood *drops, int screen);

struct TubaSparks : Task {
    EquipmentAttachment *item;
    Vec4 tail[50], head[50], velocity[50];
    unsigned char tailAlpha[50], headAlpha[50];
    short timer[50], life, phase[50];
};

void updateTuba(void *data);
void drawTuba(void *data);
void drawTubaLines(TubaSparks *sparks);

void highlightModel(ModelLighting *model);
void extendSegment(Vec4 *out, const Vec4 *end, const Vec4 *start, float factor);
void scaledDifference(Vec4 *out, const Vec4 *end, const Vec4 *start, float factor);
void transformEffectPoint(Vec4 *out, const Vec4 *point, const Vec4 *offset);
void applyBoundsTransform(Vec4 *point);
