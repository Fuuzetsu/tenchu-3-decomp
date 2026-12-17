#include "session_transport.h"
#include "linkage.h"

DATA_SECTION SessionEndpoint guestEndpoint = {};
DATA_SECTION int guestSocket = 0;
DATA_SECTION int streamBytes = 0;
DATA_SECTION int streamConnected = 0;
DATA_SECTION int guestAccepted = 0;
DATA_SECTION int allowSending = 0;
SessionPacket streamPacket(0);

int receiveDatagram(SessionPacket *packet, SessionEndpoint *from)
{
    if (!datagramSocket.valid())
        return 0;
    return datagramSocket.readFrom(packet, packet->capacity(), from);
}

int receiveStream(SessionPacket *packet, SessionEndpoint *from)
{
    if (!streamSocket.valid())
        return 0;
    int bytes = 0;
    int accepted;
    SessionEndpoint source;
    if (sessionHost) {
        while (1) {
            accepted = streamSocket.accept(&source);
            if (accepted == -1)
                break;
            if (guestAccepted) {
                acceptAdditionalPeer(accepted, source);
            } else {
                guestSocket = accepted;
                guestEndpoint = source;
                guestAccepted = 1;
                streamConnected = 1;
                acceptTimer.restart();
            }
        }
        if (!guestAccepted)
            return 0;
        int status = readStreamPacket(guestSocket);
        if (status < 0) {
            closeSession();
        } else if (!status) {
            *from = guestEndpoint;
            bytes = streamBytes;
            *packet = streamPacket;
            streamBytes = 0;
        }
    } else {
        int status = readStreamPacket(streamSocket.get());
        if (status < 0) {
            closeSession();
        } else if (!status) {
            from->family = 2;
            from->address = hostAddress;
            from->port = htons(1002);
            bytes = streamBytes;
            *packet = streamPacket;
            streamBytes = 0;
        }
    }
    return bytes;
}

int readStreamPacket(int socket)
{
    if (streamBytes < SessionPacket::headerLength()) {
        char *buffer = (char *)&streamPacket + streamBytes;
        int missing = SessionPacket::headerLength() - streamBytes;
        int readBytes = recv(socket, buffer, missing, 0);
        if (readBytes == -1) {
            if (WSAGetLastError() != WouldBlock)
                return StreamFailure;
        } else {
            streamBytes += readBytes;
        }
    }
    if (streamBytes >= SessionPacket::headerLength() && streamBytes < streamPacket.size()) {
        char *buffer = (char *)&streamPacket + streamBytes;
        int missing = streamPacket.size() - streamBytes;
        int readBytes = recv(socket, buffer, missing, 0);
        if (readBytes == -1) {
            if (WSAGetLastError() != WouldBlock)
                return StreamFailure;
        } else {
            streamBytes += readBytes;
        }
    }
    if (streamBytes >= SessionPacket::headerLength() && streamBytes == streamPacket.size())
        return 0;
    return 1;
}

int sendSessionPacket(SessionPacket *packet, SessionAddress *to)
{
    int result = 0;
    if (!allowSending)
        return result;
    if (to) {
        if (datagramSocket.valid())
            result = datagramSocket.writeTo(packet, packet->size(), to);
    } else {
        if (sessionHost) {
            if (streamConnected)
                result = send(guestSocket, (const char *)packet, packet->size(), 0);
        } else {
            if (streamConnected)
                result = streamSocket.write(packet, packet->size());
        }
    }
    if (result < 0)
        allowSending = 0;
    return result;
}
