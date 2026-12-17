#pragma once

#include "attachment.h"

struct AttachmentDust : Task {
    EquipmentAttachment *item;
    unsigned *flags;
    float scale, reach;
    Vec4 tip, previous;
    short slot, active[16];
};

struct WeaponDustCloud : Task {
    Vec4 origin, drift, position[6], velocity[6];
    short tile[6];
    float radius[6];
    unsigned char alpha[6];
    short timer, phase;
    AttachmentDust *source;
    short *active;
    unsigned unknown138;
};

AttachmentDust *createAttachmentSpray(EquipmentAttachment *item, unsigned *flags, float scale);
AttachmentDust *createAttachmentDust(EquipmentAttachment *item, unsigned *flags, float scale);
void updateAttachmentSpray(void *data);
void updateAttachmentDust(void *data);
WeaponDustCloud *createWeaponDustCloud(Vec4 *position, Vec4 *drift, AttachmentDust *source, short *active);
void updateWeaponDustCloud(void *data);
void drawWeaponDustCloud(void *data);
void renderWeaponDustCloud(WeaponDustCloud *cloud);
