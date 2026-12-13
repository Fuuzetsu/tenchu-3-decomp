#include "linkage.h"
#include "player_frame.h"
#include "session_packet.h"

DATA_SECTION int cableConnected = 0;
DATA_SECTION int sessionSuspended = 0;
DATA_SECTION int ignoreSessionTimeout = 0;
DATA_SECTION unsigned lastMessageTime = 0;

unsigned readLinkFlags();
unsigned sessionMilliseconds();
int receiveSessionPacket();
void closeSession();

void pollLinkStatus()
{
    if (!linkTimer.isRunning() || linkTimer.seconds() > 0.5f) {
        linkTimer.restart();
        unsigned status = readLinkFlags();
        cableConnected = (status & 1) != 0;
    }
}

int linkActive()
{
    return cableConnected;
}

int sendHeartbeat()
{
    if (heartbeatTimer.seconds() > 0.5f) {
        int result;
        SessionPacket packet(17);
        if (sessionHost) {
            SessionAddress address(guestAddress, 1000);
            result = sendSessionPacket(&packet, address.get());
        } else {
            SessionAddress address(hostAddress, 1000);
            result = sendSessionPacket(&packet, address.get());
        }
        heartbeatTimer.restart();
    }
    return 1;
}

void sendSessionRecords()
{
    int result;
    if (*(unsigned short *)sessionRecords.data() > 0) {
        if (sessionHost) {
            SessionAddress address(guestAddress, 1000);
            result = sendSessionPacket(&sessionRecords, address.get());
        } else {
            SessionAddress address(hostAddress, 1000);
            result = sendSessionPacket(&sessionRecords, address.get());
        }
    }
    *(unsigned short *)sessionRecords.data() = 0;
    recordTimer.restart();
}

int updateMenuSession()
{
    pollLinkStatus();
    if (sessionSuspended)
        return 1;
    if (recordTimer.seconds() > recordSendInterval)
        sendSessionRecords();
    sendSessionSignals();
    if (onlineEnabled) {
        sendHeartbeat();
        if (!ignoreSessionTimeout) {
            unsigned now = sessionMilliseconds();
            unsigned elapsed = now - lastMessageTime;
            if (elapsed > 8000) {
                if (!sessionClosing)
                    closeSession();
                playbackPaused = 0;
                return 1;
            }
        }
        while (1) {
            if (!receiveSessionPacket())
                break;
        }
        ++sessionFrame;
    }
    return 1;
}
