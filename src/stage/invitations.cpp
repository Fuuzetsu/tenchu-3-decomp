#include "hosted_match.h"
#include "friends.h"

int sameSession(NetworkSessionId first, NetworkSessionId second)
{
    for (int i = 0; i < 8; ++i) {
        if (first.bytes[i] != second.bytes[i])
            return 0;
    }
    return 1;
}

int inviteFriend(int index)
{
    if (!sameSession(hostedMatch.id, friends[index].session))
        return XOnlineFriendsGameInvite(onlinePort, hostedMatch.id, 1, &friends[index]);
    return 0;
}

int cancelInvite(int index)
{
    return XOnlineFriendsRevokeGameInvite(onlinePort, hostedMatch.id, 1, &friends[index]);
}

int acceptGameInvite(int index)
{
    return XOnlineFriendsAnswerGameInvite(onlinePort, &friends[index], 1);
}

int declineGameInvite(int index)
{
    return XOnlineFriendsAnswerGameInvite(onlinePort, &friends[index], 0);
}

int requestFriend(int index)
{
    return XOnlineFriendsRequest(onlinePort, recentPlayers[index].user);
}

int acceptFriend(int index)
{
    return XOnlineFriendsAnswerRequest(onlinePort, &friends[index], 1);
}

int declineFriend(int index)
{
    return XOnlineFriendsAnswerRequest(onlinePort, &friends[index], 0);
}

int blockFriend(int index)
{
    return XOnlineFriendsAnswerRequest(onlinePort, &friends[index], 2);
}

int removeFriend(int index)
{
    return XOnlineFriendsRemove(onlinePort, &friends[index]);
}
