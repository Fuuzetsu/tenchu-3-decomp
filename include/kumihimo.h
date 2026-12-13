#pragma once

#include "stage.h"

struct Kumihimo : Task {
    Vec4 anchor, step;
    Actor *actor;
    int action;
    short phase, vertical, joint, release;
    int points, timer;
};

Kumihimo *createKumihimo(Actor *actor, short vertical);
void updateVerticalCord(void *data);
void updateAngledCord(void *data);
void redrawCord(void *data);
void drawCord(Kumihimo *cord);

void cordAttack(Actor *actor);
void caughtByCord(Actor *actor);
extern ActorFrameEvent cordSounds[], cordVictimEvents[], cordReleaseEvents[];
