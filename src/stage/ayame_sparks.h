#pragma once

#include "attachment.h"

struct SparkArcs {
    Vec4 point[20][8], velocity[20];
    float width[20][8];
    short life[20], delay[20], phase[20];
};

struct AyameSparks : Task {
    EquipmentAttachment *item;
    ModelLighting *model;
    short joint, cut;
    Vec4 origin;
    short countdown, unknown3e, time;
    SparkArcs arcs;
};

void updateAyameSparks(void *data);
void drawAyameSparks(void *data);
void stepSparkArcs(AyameSparks *effect, SparkArcs *bolt);
void drawSparkArcs(AyameSparks *effect, SparkArcs *bolt);
void drawSparkLines(AyameSparks *effect, SparkArcs *bolt);
void drawSparkPoints(AyameSparks *effect, SparkArcs *bolt);
