#include "friends.h"
#include "linkage.h"

extern "C" char *strcpy(char *dest, const char *src);
extern "C" char *strcat(char *dest, const char *src);
extern "C" int sprintf(char *dest, const char *format, ...);
extern "C" unsigned wcstombs(char *out, const unsigned short *in, unsigned size);

enum FriendLabel {
    OfflineLabel, OnlineLabel, PlayingLabel, JoinableLabel,
    InviteLabel, InvitedLabel, RequestLabel, SentLabel, FriendLabelText,
    RecentRequestLabel, RecentSentLabel, HeadsetLabel, MutedLabel, OffLabel, SpeakersLabel
};

DATA_SECTION const char *friendLabels[] = {
    "Offline", "Online", "Playing ", "Playing ",
    "Wants to play ", "Invited to play", "Wants to be your friend",
    "You asked to be friend", "Friend", "Wants to be your friend",
    "You asked to be friend", "Voice:On  ", "Voice:Mute  ", "Voice: Off  ",
    "Voice through TV  "
};

void friendLabel(int index, char *out)
{
    const unsigned state = friends[index].state;
    const int language = 1;
    const int bytes = 16;
    if (state & RequestReceived)
        strcpy(out, friendLabels[RequestLabel]);
    else if (state & RequestSent)
        strcpy(out, friendLabels[SentLabel]);
    else if ((state & InviteReceived) && !joiningInvite) {
        char title[bytes];
        unsigned short wide[bytes];
        title[0] = 0;
        XOnlineGetTitleName(friends[index].invitedTitle, language, bytes, wide);
        wcstombs(title, wide, bytes);
        if (title[0])
            sprintf(out, "%s%s.", friendLabels[InviteLabel], title);
        else
            sprintf(out, "%s", friendLabels[InviteLabel]);
    } else if (state & FriendJoinable)
        strcpy(out, friendLabels[JoinableLabel]);
    else if (state & FriendPlaying)
        strcpy(out, friendLabels[PlayingLabel]);
    else if (state & FriendOnline)
        strcpy(out, friendLabels[OnlineLabel]);
    else
        strcpy(out, friendLabels[OfflineLabel]);
}

void friendVoiceLabel(int index, char *out)
{
    const unsigned state = friends[index].state;
    const int language = 1;
    const int bytes = 16;
    if ((state & RequestReceived) && (state & RequestSent)) {
        strcpy(out, friendLabels[SentLabel]);
    } else if (state & FriendOnline) {
        out[0] = 0;
        if (friends[index].user.id == peerUser.id &&
            (friends[index].user.flags & 3) == (peerUser.flags & 3) &&
            (state & FriendVoice))
            strcpy(out, friendLabels[HeadsetLabel]);
        else
            strcpy(out, friendLabels[OffLabel]);
        if (state & InviteSent)
            strcat(out, friendLabels[InvitedLabel]);
    } else {
        out[0] = 0;
    }
}

void recentLabel(int index, char *out)
{
    out[0] = 0;
    int match = recentFriendIndex(index);
    if (match != -1) {
        if (friends[match].state & RequestReceived)
            strcpy(out, friendLabels[RequestLabel]);
        else if (friends[match].state & RequestSent)
            strcpy(out, friendLabels[SentLabel]);
        else
            strcpy(out, friendLabels[FriendLabelText]);
    }
}

void recentVoiceLabel(int index, char *out)
{
    out[0] = 0;
    if (onlineTasks.isMuted(onlinePort, recentPlayers[index].user))
        strcpy(out, friendLabels[MutedLabel]);
    if (recentPlayers[index].user.id == peerUser.id &&
        (recentPlayers[index].user.flags & 3) == (peerUser.flags & 3)) {
        if (sessionStatus == 5)
            strcpy(out, friendLabels[HeadsetLabel]);
        else if (sessionStatus == 4)
            strcpy(out, friendLabels[SpeakersLabel]);
    }
}
