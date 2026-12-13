#pragma once

#include "attachment.h"

struct IzaTrail {
    float fraction[20];
    unsigned char alpha;
    short time, phase;
};

struct IzaArcs {
    Vec4 point[3][8];
    short life[3], delay[3], phase[3];
};

struct IzaLight : Task {
    EquipmentAttachment *item;
    short option;
    Vec4 start, end, span;
    float speed;
    Vec4 center, previous;
    short cut;
    IzaTrail trail;
    IzaArcs arcs;
};

void updateIzaLight(void *data);
void drawIzaLight(void *data);
void stepIzaTrail(IzaLight *effect, IzaTrail *trail);
void stepIzaArcs(IzaLight *effect, IzaArcs *bolt);
void drawIzaTrail(IzaLight *effect, IzaTrail *trail);
void drawIzaArcs(IzaLight *effect, IzaArcs *bolt);
void renderIzaTrail(IzaLight *effect, IzaTrail *trail, int screen);
void renderIzaLines(IzaLight *effect, IzaArcs *bolt);
void renderIzaPoints(IzaLight *effect, IzaArcs *bolt, int screen);
