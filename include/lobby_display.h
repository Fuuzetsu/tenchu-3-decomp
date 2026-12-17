#pragma once

#include "dialog.h"
#include "task.h"
#include "session_packet.h"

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

enum NoticeAction {
    DismissNotice = 10, ConfirmNotice = 11,
    CancelLogin = 110, ResetLogin = 111, RetryLogin = 112,
    SkipMessage = 115, AccountOptions = 200, ReturnToLobby = 300
};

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
// The smaller lobby dialogs and their asynchronous work use the same
// allocation. Each task only reads the fields belonging to its own phase.
struct LobbyPanelTask : Task {
    int *result;
    int phase;
    union { int cursor, category; };
    union { int player, retries; };
    int unknown30;
    union { int broadcast, linkLost; };
    SessionUser user;
    void *handle;
    union { int answer, previousValue; };
    SpritePacket heading, sprites[20];
    int count;
};
typedef LobbyPanelTask DisconnectTask;

LobbyNoticeTask *openLobbyNotice(int *result, LobbyNotice notice);
void updateLobbyNotice(void *data);
DisconnectTask *openDisconnectNotice(int *result);
void updateDisconnectNotice(void *data);
