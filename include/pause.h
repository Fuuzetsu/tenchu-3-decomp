#pragma once

#include "message_window.h"

void openPauseMenu();
void closePauseMenu();
void updatePauseMenu();

void requestCheckpoint();
void saveCheckpoint();
void restoreCheckpoint();
void drawPauseScreen();
int drawPauseObjective(unsigned flags);
