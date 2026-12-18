#include "online_lobby.h"
#include "audio.h"
#include "debug_text.h"
#include "fade.h"
#include "friend_menu.h"
#include "game_state.h"
#include "input.h"
#include "leaderboard.h"
#include "linkage.h"
#include "loading.h"
#include "match_search.h"
#include "mission.h"
#include "packet_api.h"
#include "save.h"
#include "save_task.h"
#include "scene_actor.h"
#include "texture_cache.h"

extern "C" {
int sprintf(char *out, const char *format, ...);
int memcmp(const void *a, const void *b, unsigned length);
void *memset(void *to, int value, unsigned length);
void *memcpy(void *to, const void *from, unsigned length);
char *strcpy(char *to, const char *from);
unsigned wcstombs(char *out, const unsigned short *in, unsigned length);
unsigned mbstowcs(unsigned short *out, const char *in, unsigned length);
int abs(int value);
int rand();
}

DATA_SECTION SpriteLayout lobbyBackground[3] = {
    {292, 38, 0xfff000, 224, 225, 224, 224, 143, 0x80808080, 0x40},
    {292, 42, 0xfff020, 0, 228, 224, 220, 143, 0x80606060, 0x40},
    {0, 0, 0xfff030, 0, 0, 640, 448, 142, 0x80808080, 0x40},
};
DATA_SECTION void *logonTask = 0;
DATA_SECTION void *friendsTask = 0;
DATA_SECTION void *readStatsTask = 0;
DATA_SECTION int searchingLobby = 0;
DATA_SECTION int lobbyVoiceStarted = 0;
DATA_SECTION int privateLobby = 0;
DATA_SECTION int outgoingInvite = 0;
DATA_SECTION int unusedLobbyState = 0;
SessionUser lastLobbyUser = SessionUser();
DATA_SECTION MatchKey joinedKey = {};
DATA_SECTION NetworkAddress hostNetworkAddress = {};
DATA_SECTION unsigned lobbyServices[4] = {};
DATA_SECTION LobbyServiceInfo lobbyServiceInfo[4] = {};

enum LobbyAction { QuickMatch, CustomMatch, CreateMatch };
const long long AnyRank = 0x7fffffffffffffffLL;
enum LobbyNotification { InviteAlert = 1, RequestAlert = 2 };

#define SET_NOTICE(reason, panel, a, b, c) \
    current->notice.code = (reason); \
    current->notice.layout = (panel); \
    current->notice.firstPrompt = (a); \
    current->notice.secondPrompt = (b); \
    current->notice.thirdPrompt = (c)

#define ADD_ART(index) buildSprite(&current->sprites[current->count++], &lobbyArt[index])
#define ADD_PANEL(index) buildSprite(&current->sprites[current->count++], &lobbyDialogLayouts[index])
#define ADD_PROMPT(index) buildSprite(&current->sprites[current->count++], &lobbyPrompts[index])
#define BUILD_LABEL(layout) \
    graphic = &current->sprites[current->count++]; \
    buildSprite(graphic, &(layout))

#define MOVE_LABEL(dx, dy) \
    graphic->corners[0].x += (dx) << 4; \
    graphic->corners[1].x += (dx) << 4; \
    graphic->corners[0].y += (dy) << 4; \
    graphic->corners[1].y += (dy) << 4

#define OPTION_LABEL(layout, xpos, row) \
    BUILD_LABEL(layout); \
    graphic->corners[0].x += (xpos) << 4; \
    graphic->corners[1].x += (xpos) << 4; \
    graphic->corners[0].y += ((row) * 24 + 74) << 4; \
    graphic->corners[1].y += ((row) * 24 + 74) << 4

#define PULSE_LABEL() \
    graphic->rgba = (graphic->rgba & 0xffffff) | (unsigned(abs(current->pulse)) << 24); \
    current->pulse -= 2; \
    if (current->pulse < -128) \
        current->pulse = 128

void runLobby(void *data)
{
    using namespace LobbyPhase;
    unsigned short playerName[32];
    int j;
    int hr;
    unsigned controls;
    int entryPhase, sound, offset;
    SpritePacket *graphic;
    int gameCount, i;
    unsigned held;
    LobbyTask *current = (LobbyTask *)data;

    hr = 0;
    entryPhase = current->phase;
    setTextDepth(0xffffff);
    held = menuButtons[0];
    controls = pressedButtons[0];
    if (menuRepeatBlocked) {
        held = 0;
        controls = 0;
    }

    pollLinkStatus();
    if (!linkActive() && signedIn) {
        if (!sessionClosing && !returningToLobby && !holdFade && !resumeLobby) {
            closeSessionSockets();
            leaderboardActive = 0;
            lobbySpinner = 0;
            current->noticeResult = 0;
            openDisconnectNotice(&current->noticeResult);
            current->previous = current->phase;
            current->phase = WaitDisconnect;
        }
    } else if (sessionClosing && linkActive()) {
        sessionClosing = 0;
    }
    if (sessionDisconnected) {
        if (!sessionClosing && !returningToLobby && current->phase < WaitDisconnect && !holdFade && !resumeLobby) {
            leaderboardActive = 0;
            lobbySpinner = 0;
            current->noticeResult = 0;
            openDisconnectNotice(&current->noticeResult);
            current->previous = current->phase;
            current->phase = WaitDisconnect;
        }
        sessionDisconnected = 0;
    }

    // The logon task stays alive while the player is signed in. A pending
    // invitation takes precedence over the friend request indicator.
    if (logonTask && signedIn) {
        hr = XOnlineTaskContinue(logonTask);
        if (hr) {
            if (hr < 0 && !holdFade) {
                switch (hr) {
                case (int)0x80151005:
                    SET_NOTICE(hr, 47, -1, -1, -1);
                    current->phase = ShowNotice;
                    break;
                default:
                    SET_NOTICE(hr, LostLinkPanel, -1, -1, -1);
                    current->phase = ShowNotice;
                    break;
                case (int)0x80151200:
                    SET_NOTICE(hr, 39, -1, -1, -1);
                    current->phase = ShowNotice;
                    break;
                }
            } else if (signedIn) {
                if (XOnlineNotificationIsPending(onlinePort, 1)) {
                    current->unusedNotification = 0;
                    current->notification = InviteAlert;
                    current->notificationTimer.restart();
                } else if (XOnlineNotificationIsPending(onlinePort, 0) &&
                           current->notification != InviteAlert) {
                    current->unusedNotification = 0;
                    current->notification = RequestAlert;
                    current->notificationTimer.restart();
                }
                if (friendsTask) {
                    hr = XOnlineTaskContinue(friendsTask);
                    if (hr < 0) {
                        current->notificationTimer.restart();
                    } else if (friendEnumeration) {
                        hr = XOnlineTaskContinue(friendEnumeration);
                        if (hr < 0) {
                            if (friendEnumeration) {
                                XOnlineTaskClose(friendEnumeration);
                                friendEnumeration = 0;
                            }
                            hr = XOnlineFriendsEnumerate(onlinePort, 0, &friendEnumeration);
                        } else if (hr == 0x1500f1) {
                            friendCount = 0;
                            friendCount = XOnlineFriendsGetLatest(onlinePort, 100, friends);
                        }
                    }
                }
            }
        }
    }

    sendSessionSignals();
    if (current->friendMenuOpen) {
        if (current->friendResult == 10) {
            menuRepeatBlocked = 0;
            current->friendMenuOpen = 0;
        } else if (current->friendResult == 100) {
            if (onlineSessionActive()) {
                menuRepeatBlocked = 0;
                current->friendMenuOpen = 0;
                holdFade = 1;
                sessionExit = 1;
                sessionInterrupted = 1;
                current->phase = AwaitSessionExit;
            } else {
                menuRepeatBlocked = 0;
                current->friendMenuOpen = 0;
                current->noticeResult = 1;
                holdFade = 1;
                current->leaving = 1;
                if (advertisingSession) {
                    current->phase = EndAsHost;
                } else if (searchingLobby) {
                    publicSearch.release();
                    current->phase = ResetSession;
                } else {
                    current->phase = StartSignOut;
                }
            }
        }
    } else if (signedIn && !(gameFlags & 0x1000000) && !holdFade && !jointPlayback &&
               !loadingScreenActive && (controls & Start)) {
        current->friendResult = 0;
        openFriendMenu(&current->friendResult);
        current->friendMenuOpen = 1;
    }
    if (joiningFriend && signedIn && !holdFade) {
        current->action = QuickMatch;
        joiningFriend = 0;
        current->previous = current->phase;
        current->phase = FollowFriend;
    }

    switch (current->phase) {
#include "lobby_accounts.inl"
#include "lobby_menu.inl"
#include "lobby_search.inl"
#include "lobby_join.inl"
#include "lobby_invitations.inl"
#include "lobby_host.inl"
#include "lobby_pair.inl"
#include "lobby_exit.inl"
    }

    if (entryPhase != current->phase) {
        if (current->phase == PickAccount)
            openLobbyDialog(8, 0);
        else if (current->phase == ChooseHost)
            openLobbyDialog(9, 0);
        else
            openLobbyDialog(0, 0);
    }
    if (current->phase >= WaitExitFade && current->phase <= ReleaseLobby)
        return;
    if (getGameMode() == TitleScreen) {
        for (i = 0; i < 3; ++i) {
            graphic = &current->background[i];
            packetCursor = setPacketTexture(packetCursor, graphic->texture);
            packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
            packetCursor = submitSprite(packetCursor, graphic);
        }
    }
    if (current->title != -1) {
        buildSprite(&current->heading, &lobbyArt[current->title]);
        packetCursor = setPacketTexture(packetCursor, current->heading.texture);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        packetCursor = submitSprite(packetCursor, &current->heading);
        packetCursor = setPacketTexture(packetCursor, current->leftPrompt.texture);
        packetCursor = submitSprite(packetCursor, &current->leftPrompt);
    }
    if (!current->friendMenuOpen && !onlineSessionActive() && signedIn &&
        !(gameFlags & 0x1000000) && !holdFade && !jointPlayback) {
        graphic = &current->rightPrompt;
        packetCursor = setPacketTexture(packetCursor, graphic->texture);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        packetCursor = submitSprite(packetCursor, graphic);
    }
    for (i = 0; i < current->count; ++i) {
        graphic = &current->sprites[i];
        packetCursor = setPacketTexture(packetCursor, graphic->texture);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        packetCursor = submitSprite(packetCursor, graphic);
    }
    current->count = 0;
    if (current->notification) {
        graphic = &current->indicator;
        if (current->notification == InviteAlert)
            buildSprite(graphic, &friendMenuArt[FirstPlayerIcon + IncomingInvite]);
        else if (current->notification == RequestAlert)
            buildSprite(graphic, &friendMenuArt[FirstPlayerIcon + IncomingRequest]);
        graphic->corners[0].x += 568 << 4;
        graphic->corners[1].x += 568 << 4;
        graphic->corners[0].y += 49 << 4;
        graphic->corners[1].y += 49 << 4;
        packetCursor = setPacketTexture(packetCursor, current->indicator.texture);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        packetCursor = submitSprite(packetCursor, &current->indicator);
        if (current->notificationTimer.seconds() > 3.0f)
            current->notification = 0;
    }
    drawLobbySpinner(lobbySpinner);
}
