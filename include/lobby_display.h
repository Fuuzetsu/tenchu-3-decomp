#pragma once

#include "dialog.h"

extern DialogBox lobbyDialogs[6];
extern SpriteLayout lobbyDialogLayouts[10], lobbyDigits[20];
void openLobbyDialog(int layout, int slot);
int drawLobbyDialog(int slot);
int buildLobbyNumber(SpritePacket *out, int value, int x, int y);
int buildSmallLobbyNumber(SpritePacket *out, int value, int x, int y, unsigned color);
void drawSessionName(int x, int y, unsigned depth, int size, unsigned color, int host);
