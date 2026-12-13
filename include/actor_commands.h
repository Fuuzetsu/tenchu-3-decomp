#pragma once

#include "stage.h"

struct DirectionHistory {
    unsigned matches;
    float **patterns;
    int index, unknown0c;
    float headings[60];
};

extern float *alternateDirections[32], *standardDirections[32];
void initDirections(DirectionHistory *history, float **patterns);
unsigned matchActorInput(ActorInputHistory *history, Actor *actor, int player);
unsigned matchDirections(DirectionHistory *history, Actor *actor, int player);
float actorCameraHeading(Actor *actor);
int tryNinjaMindControl(Actor *actor);
int readDirectionInput(Actor *actor, int player);
