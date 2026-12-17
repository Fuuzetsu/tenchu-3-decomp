#pragma once

#include "mission_event.h"
#include "stage.h"

enum EventPropState { PropHidden, PropActive, PropFinished };

struct EventProp : Task {
    short phase;
    unsigned short state;
    int joint, file, index, effect;
    union { Actor *actor; EventManager *manager; };
    Vec4 placement;
    ModelLighting model;
};

struct EventPropLight : Task {
    short phase;
    unsigned short state;
    int joint, index;
    Actor *actor;
    Vec4 offset;
    float red, green, blue, radius;
};

struct EventPropType {
    TaskCallback callback;
    int file, effect;
};

void releaseEventProp(void *task);
void drawEquippedProp(void *task);
void drawAttachedProp(void *task);
void drawLayeredProp(void *task);
void drawActorProp(void *task);
void drawSceneProp(void *task);
void updatePropLight(void *task);

extern EventPropType *eventPropTypes[31][3];
