#pragma once

#include "friends.h"
#include "lobby_display.h"

enum FriendArt {
    FeedbackHeading = 6, ConfirmFeedbackHeading = 7,
    RemovePrompt = 14, FeedbackPrompt = 15, FeedbackQuestion = 16, BlockPrompt = 17,
    VoiceModeLabel = 26, VoiceMaskLabel = 27,
    FeedbackPositive = 42, FeedbackNegative = 43, FirstFeedback = 44,
    FirstVoiceMode = 51, FirstPresenceChoice = 55, FirstMask = 57
};

extern SpriteLayout friendMenuArt[81];
extern unsigned localMenuButtons;
extern void *friendEnumeration;

int startFriendEnumeration();
void stopFriendEnumeration();

LobbyPanelTask *openFeedback(int *result, int index);
LobbyPanelTask *confirmFeedback(int *answer, int index, int category);
LobbyPanelTask *startFeedback(int index, int category);
LobbyPanelTask *confirmRemoveFriend(int *result, int index);
LobbyPanelTask *confirmBlockFriend(int *result, int index);
void updateFeedback(void *data);
void updateFeedbackConfirmation(void *data);
void updateFeedbackRequest(void *data);
void updateRemoveConfirmation(void *data);
void updateBlockConfirmation(void *data);

struct CalendarTime {
    unsigned short year, month, dayOfWeek, day, hour, minute, second, milliseconds;
};

extern "C" {
void __stdcall GetLocalTime(CalendarTime *time);
int __stdcall XOnlineFriendsEnumerate(unsigned port, void *event, void **handle);
int __stdcall XOnlineFriendsEnumerateFinish(void *handle);
}

extern int advertisingSession, voiceMaskIndex;
LobbyPanelTask *openPresenceMenu(int *result);
LobbyPanelTask *openVoiceMenu(int *result);
void updatePresenceMenu(void *data);
void updateVoiceMenu(void *data);
