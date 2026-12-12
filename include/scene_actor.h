#pragma once

#include "stage.h"

void removeScenePlayer(Actor *actor);
int scenePlayerFinished(Actor *actor);
int activateScenePlayer(Actor *actor);
void drawSceneActor(void *task);
void updateSceneActor(void *task);
Actor *createScenePlayer(short player, const Vec4 *position);
void removeJointActor(Actor *actor);
void loadJointActor(void *task);
