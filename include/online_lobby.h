#pragma once

#include "lobby_display.h"
#include "voice_chat.h"

struct LobbyTask : Task {
    unsigned *result;
    int phase, previous, unknown2c, unknown30, unknown34;
    int notice, friendResult, friendMenuOpen, leaving;
    unsigned char unknown48[0x950 - 0x48];
    SpritePacket indicator;
    int unknown990, notification;
    SessionTimer notificationTimer;
    unsigned char unknown9b8[0xa78 - 0x9b8];
    SpritePacket heading, leftPrompt, rightPrompt, sprites[50];
    int title, count;
};

extern int unused478c;
LobbyTask *openLobby(unsigned *result);
void loadLobby(void *data);
void runLobby(void *data);

extern float lobbySpinAngle;
extern int lobbySpinner;
void drawLobbySpinner(int enabled);
