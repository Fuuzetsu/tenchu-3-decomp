#include "session_transport.h"
#include "linkage.h"

DATA_SECTION int socketsOpen = 0;
DATA_SECTION int sessionDisconnected = 0;

void closeSessionSockets()
{
    if (!socketsOpen)
        return;
    SessionPacket packet(0);
    discoverySocket.setNonblocking(1);
    while (1) {
        if (discoverySocket.read(&packet, packet.capacity()) <= 0)
            break;
    }
    discoverySocket.close();
    datagramSocket.setNonblocking(1);
    while (1) {
        if (datagramSocket.read(&packet, packet.capacity()) <= 0)
            break;
    }
    datagramSocket.close();
    if (guestAccepted)
        closesocket(guestSocket);
    streamSocket.close();
    socketsOpen = 0;
    allowSending = 0;
}

void closeSession()
{
    sessionDisconnected = 1;
    closeSessionSockets();
}

void acceptAdditionalPeer(int socket, SessionEndpoint peer)
{
    rejectPeer(socket, peer);
}

BusyPeer *rejectPeer(int socket, SessionEndpoint peer)
{
    BusyPeer *task = (BusyPeer *)createTask(updateBusyPeer, 30000, sizeof(BusyPeer), "LMain");
    task->phase = 0;
    task->socket = socket;
    task->peer = peer;
    return task;
}

void updateBusyPeer(void *data)
{
    BusyPeer *task = (BusyPeer *)data;
    int result;
    switch (task->phase) {
    case 0: {
        SessionPacket message(SessionBusy);
        result = send(task->socket, (const char *)&message, message.size(), 0);
        task->wait = 0;
        ++task->phase;
        break;
    }
    case 1:
        if (task->wait++ > 600)
            task->phase = 2;
        break;
    case 2:
        closesocket(task->socket);
        task->phase = 1000;
        break;
    case 1000:
        destroyTask(task);
        break;
    }
}
