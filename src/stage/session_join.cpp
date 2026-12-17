#include "session_join.h"
#include "linkage.h"

extern "C" void *memcpy(void *dest, const void *src, unsigned size);
extern "C" char *strcpy(char *dest, const char *src);

DATA_SECTION NetworkAddress guestNetworkAddress = {};
DATA_SECTION int guestRank = 0;
DATA_SECTION int guestPoints = 0;
DATA_SECTION int sessionQuality = 0;
DATA_SECTION SessionUser peerUser = {};
DATA_SECTION signed char guestControls[8] = {};
DATA_SECTION char guestName[16] = {};
DATA_SECTION int joinCancelled = 0;
DATA_SECTION int sessionBusy = 0;

int receiveJoinPacket()
{
    SessionPacket message(0);
    int len;
    SessionEndpoint source;
    len = receiveDatagram(&message, &source);
    if (len <= 0)
        len = receiveStream(&message, &source);
    if (len != -1 && len > 0) {
        SessionAddress sender(source);
        switch (message.kind()) {
        case JoinRequest:
            receiveJoinRequest(*(JoinMessage *)message.data(), &sender);
            return JoinRequest;
        case CancelJoin:
            receiveCancellation(&sender);
            return CancelJoin;
        case JoinAccepted:
            receiveJoinReply(*(JoinReply *)message.data(), &sender);
            return JoinAccepted;
        case JoinDeclined:
            receiveDecline(&sender);
            return JoinDeclined;
        case SessionSignals:
            receiveSessionSignals(*(unsigned *)message.data());
            return SessionSignals;
        case SessionBusy:
            receiveBusy();
            return SessionBusy;
        }
    }
    return 0;
}

int receiveJoinRequest(JoinMessage message, SessionAddress *sender)
{
    NetworkAddress address;
    int resolved = XNetInAddrToXnAddr(sender->ip(), &address, 0);
    if (resolved == -1)
        return 0;
    memcpy(&guestNetworkAddress, &address, sizeof(address));
    guestAddress = sender->ip().value;
    strcpy(guestName, message.name);
    peerUser = message.user;
    guestRank = message.rank;
    guestPoints = message.points;
    sessionQuality = message.quality;
    for (int i = 0; i < 8; ++i)
        guestControls[i] = message.controls[i];
    return 1;
}

int receiveCancellation(SessionAddress *sender)
{
    joinCancelled = 1;
    return 1;
}

int receiveDecline(SessionAddress *sender)
{
    return 1;
}

void receiveBusy()
{
    sessionBusy = 1;
}
