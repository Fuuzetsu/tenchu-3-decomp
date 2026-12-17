#pragma once

#include "dialog.h"
#include "task.h"

extern DialogBox lobbyDialogs[6];
extern SpriteLayout lobbyDialogLayouts[64], lobbyDigits[20];
void openLobbyDialog(int layout, int slot);
int drawLobbyDialog(int slot);
int buildLobbyNumber(SpritePacket *out, int value, int x, int y);
int buildSmallLobbyNumber(SpritePacket *out, int value, int x, int y, unsigned color);
void drawSessionName(int x, int y, unsigned depth, int size, unsigned color, int host);

enum LobbyPanel { LostLinkPanel = 33, HostDisconnectPanel = 56, GuestDisconnectPanel = 57,
                  InviteTitlePanel = 60 };
extern SpriteLayout lobbyPrompts[41];
extern int holdFade;
extern unsigned localPressedButtons;

struct LobbyNotice {
    unsigned code;
    int layout, firstPrompt, secondPrompt, thirdPrompt;
};
struct LobbyNoticeTask : Task {
    int *result;
    int phase;
    LobbyNotice notice;
    SpritePacket sprites[8];
    int count;
};
struct DisconnectTask : Task {
    int *result;
    int phase, unknown28[3], linkLost;
    unsigned char reserved[0x54];
    SpritePacket sprites[20];
    int count;
};

LobbyNoticeTask *openLobbyNotice(int *result, LobbyNotice notice);
void updateLobbyNotice(void *data);
DisconnectTask *openDisconnectNotice(int *result);
void updateDisconnectNotice(void *data);
