#include "session_transport.h"

enum { Nonblocking = 0x8004667e, SocketLevel = 0xffff, Broadcast = 32 };

int openSessionSockets()
{
    int ok, error;
    ok = discoverySocket.open(0);
    if (!ok)
        return 0;
    SessionAddress search((unsigned short)0, 1001);
    error = discoverySocket.bind(search.get());
    unsigned nonBlock = 1;
    error = discoverySocket.control(Nonblocking, &nonBlock);
    int sendBroadcast = 1;
    error = discoverySocket.option(SocketLevel, Broadcast, &sendBroadcast, sizeof(sendBroadcast));

    ok = datagramSocket.open(2);
    if (!ok)
        return 0;
    SessionAddress state((unsigned short)0, 1000);
    error = datagramSocket.bind(state.get());
    error = datagramSocket.control(Nonblocking, &nonBlock);

    ok = streamSocket.open(1);
    if (!ok)
        return 0;
    SessionAddress session((unsigned short)0, 1002);
    error = streamSocket.bind(session.get());
    error = streamSocket.control(Nonblocking, &nonBlock);
    streamBytes = 0;
    guestAccepted = 0;
    allowSending = 1;
    socketsOpen = 1;
    return socketsOpen;
}

int startSessionNetwork()
{
    SocketStartupData wsa;
    int error = 0;
    error = XNetStartup(0);
    if (error)
        return error;
    error = WSAStartup(0x202, &wsa);
    if (error)
        return error;
    error = XOnlineStartup(0);
    if (error)
        return error;
    return 0;
}
