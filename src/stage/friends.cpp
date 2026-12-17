#include "friends.h"
#include "linkage.h"
#include "controller.h"

extern "C" void *memmove(void *dest, const void *source, unsigned size);
extern "C" char *strcpy(char *dest, const char *source);

DATA_SECTION FriendEntry friends[100] = {};
DATA_SECTION RecentPlayer recentPlayers[10] = {};
DATA_SECTION AcceptedInvite acceptedInvite = {};
DATA_SECTION int friendCount = 0;
DATA_SECTION int joiningInvite = 0;
DATA_SECTION int recentCount = 0;

int friendIcon(int index)
{
    unsigned state = friends[index].state;
    if (state & RequestReceived)
        return IncomingRequest;
    if (state & RequestSent)
        return OutgoingRequest;
    if ((state & InviteReceived) && !joiningInvite)
        return IncomingInvite;
    if ((state & InviteSent) && !(state & InviteAnswered))
        return OutgoingInvite;
    if (state & FriendOnline)
        return OnlineFriend;
    return NoPlayerIcon;
}

int friendVoiceIcon(int index)
{
    unsigned state = friends[index].state;
    if (onlineTasks.isMuted(onlinePort, friends[index].user))
        return VoiceMuted;
    if ((state & FriendVoice) && !(friends[index].user.flags & AccountVoiceBlocked))
        return VoiceHeadset;
    return NoPlayerIcon;
}

// The title lookup uses the last entry as a fallback on a miss.
int findInviteSender(SessionUser user)
{
    int i;
    for (i = 0; i < friendCount; ++i) {
        if (user.id == friends[i].user.id && (user.flags & 3) == (friends[i].user.flags & 3))
            return i;
    }
    return i - 1;
}

int hasOutgoingInvite()
{
    for (int i = 0; i < friendCount; ++i) {
        if ((friends[i].state & InviteSent) && !(friends[i].state & 0x20000000))
            return 1;
    }
    return 0;
}

int hasIncomingInvite()
{
    for (int i = 0; i < friendCount; ++i) {
        if (friends[i].state & InviteReceived)
            return 1;
    }
    return 0;
}

int hasFriendRequest()
{
    for (int i = 0; i < friendCount; ++i) {
        if (friends[i].state & RequestReceived)
            return 1;
    }
    return 0;
}

unsigned acceptedInviteFlags()
{
    return acceptedInvite.sender.state & InviteReceived;
}

int recentIcon(int index)
{
    int match = recentFriendIndex(index);
    if (match != -1) {
        int icon = friendIcon(match);
        if (icon == NoPlayerIcon)
            return OnlineFriend;
        return icon;
    }
    return NoPlayerIcon;
}

int recentVoiceIcon(int index)
{
    if (onlineTasks.isMuted(onlinePort, recentPlayers[index].user))
        return VoiceMuted;
    if (recentPlayers[index].user.id == peerUser.id &&
        (recentPlayers[index].user.flags & 3) == (peerUser.flags & 3) &&
        onlineSessionActive()) {
        if (sessionStatus == 4)
            return VoiceSpeakers;
        if (sessionStatus == 5)
            return VoiceHeadset;
        if (sessionStatus == 6)
            return NoPlayerIcon;
        if (sessionStatus == 0)
            return VoiceHeadset;
        if (sessionStatus == 1)
            return VoiceSpeakers;
    }
    return NoPlayerIcon;
}

int recentFriendIndex(int index)
{
    for (int i = 0; i < friendCount; ++i) {
        if (recentPlayers[index].user.id == friends[i].user.id &&
            (recentPlayers[index].user.flags & 3) == (friends[i].user.flags & 3))
            return i;
    }
    return -1;
}

void rememberPeer()
{
    for (int i = 0; i < recentCount; ++i) {
        if (peerUser.id == recentPlayers[i].user.id &&
            (peerUser.flags & 3) == (recentPlayers[i].user.flags & 3)) {
            memmove(&recentPlayers[i], &recentPlayers[i + 1],
                    (recentCount - i - 1) * sizeof(RecentPlayer));
            --recentCount;
            break;
        }
    }
    if (recentCount >= 10u) {
        --recentCount;
        memmove(recentPlayers, &recentPlayers[1], 9 * sizeof(RecentPlayer));
    }
    if (isSessionHost()) {
        recentPlayers[recentCount].user = peerUser;
        strcpy(recentPlayers[recentCount].name, guestName);
    } else {
        recentPlayers[recentCount].user = peerUser;
        strcpy(recentPlayers[recentCount].name, hostName);
    }
    ++recentCount;
}
