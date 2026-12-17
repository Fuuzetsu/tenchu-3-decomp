#include "session_transport.h"
#include "world_packet.h"

enum SocketError {
    InProgress = 10036, MessageTooLong = 10040, ConnectionReset = 10054,
    SocketShutdown = 10058, TimedOut = 10060
};

int receiveSessionPacket()
{
    SessionPacket message(0);
    int len;
    SessionEndpoint source;
    len = receiveDatagram(&message, &source);
    if (len <= 0) {
        len = receiveStream(&message, &source);
        if (len == -1) {
            int error = WSAGetLastError();
            switch (error) {
            case InProgress: return 0;
            case SocketShutdown: return 0;
            case WouldBlock: return 0;
            case MessageTooLong: return 0;
            case TimedOut: return 0;
            case ConnectionReset: return 0;
            }
        }
    }
    if (len != -1 && len > 0) {
        lastMessageTime = sessionMilliseconds();
        switch (message.kind()) {
        case Heartbeat:
            receiveHeartbeat();
            return Heartbeat;
        case WorldFrames:
            receivePlayerFrames(*(WorldUpdate *)message.data());
            receiveEnemyFrames(*(WorldUpdate *)message.data());
            receiveWorldEvents(*(WorldUpdate *)message.data());
            return WorldFrames;
        case PlayerInputs:
            receivePlayerInput(*(PlayerInputBatch *)message.data());
            return PlayerInputs;
        case SessionSignals:
            receiveSessionSignals(*(unsigned *)message.data());
            return SessionSignals;
        case MenuChoice:
            receiveMenuChoice(*(ChoiceMessage *)message.data());
            return MenuChoice;
        case MenuPreview:
            receiveMenuPreview(*(PreviewMessage *)message.data());
            return MenuPreview;
        case MenuConfirmation:
            receiveMenuConfirmation(*(ConfirmationMessage *)message.data());
            return MenuConfirmation;
        case MenuCursor:
            receiveCursorPacket(*(short *)message.data());
            return MenuCursor;
        case SessionStatus:
            receiveStatus((StatusMessage *)message.data());
            return SessionStatus;
        case SessionRecordList:
            receiveVoice((VoiceMessage *)message.data());
            return SessionRecordList;
        case LobbyUpdate:
            receiveLobbyUpdate(*(LobbyMessage *)message.data());
            return LobbyUpdate;
        }
    }
    return 0;
}
