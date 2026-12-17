#pragma once

#include "actor_commands.h"

// Solo stage IDs 29 and 30 use rows 10 and 11.
extern Vec4 storyStarts[12][3], firstPlayerStarts[19], secondPlayerStarts[18];
extern DirectionHistory playerDirections[2];
extern int playerLoadState[2];

void startTesshuStage2(Actor *player);
void updateClientPlayer(void *data);
void redrawClientPlayer(void *data);
