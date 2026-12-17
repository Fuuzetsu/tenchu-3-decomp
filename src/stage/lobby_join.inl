    case ConnectToHost: {
        int failed, connected;
#include "lobby_connecting.inl"
        streamSocket.select(0, &connected, &failed);
        if (failed) {
            if (WSAGetLastError() != WouldBlock) {
                SET_NOTICE(0x80155100, 49, -1, -1, -1);
                current->phase = ShowNotice;
                break;
            }
        } else if (connected) {
            streamConnected = 1;
            sendJoinRequest();
            current->pulse = 128;
            current->phase = AwaitReply;
            entryPhase = current->phase;
            break;
        }
        if (current->timer++ > 5400) {
            SET_NOTICE(0x80155100, 49, -1, -1, -1);
            current->phase = ShowNotice;
            closeSessionSockets();
            openSessionSockets();
        }
        break;
    }
    case AwaitReply: {
#include "lobby_connecting.inl"
        if (sessionBusy) {
            sessionBusy = 0;
            current->cursor = 0;
            current->timer = 0;
            current->phase = SessionBusyNotice;
        }
        int message = receiveJoinPacket();
        if (message == JoinAccepted) {
            current->timer = 0;
            current->phase = AcknowledgeJoin;
        } else if (message == JoinDeclined) {
            XNetUnregisterKey(&joinedSession);
            closeSessionSockets();
            openSessionSockets();
            current->ready = 0;
            current->timer = 0;
            current->phase = JoinDeclinedPanel;
        }
        break;
    }
    case JoinCancelledPanel:
        if (drawLobbyDialog(0))
            ADD_PANEL(24);
#include "lobby_join_result.inl"
        break;
    case JoinDeclinedPanel:
        if (drawLobbyDialog(0))
            ADD_PANEL(23);
#include "lobby_join_result.inl"
        break;
    case AcknowledgeJoin:
        queueSessionSignal(2);
        current->phase = AwaitHostSignal;
        break;
    case AwaitHostSignal:
        receiveJoinPacket();
        if (sessionSignals() & 2) {
            clearSessionSignal(2);
            current->phase = PeersConnected;
        }
        if (current->timer++ > 20) {
            queueSessionSignal(2);
            current->timer = 0;
        }
        break;
    case LeaveSearch:
        searchingLobby = 0;
        joiningInvite = 0;
        publicSearch.cancel();
        if (current->action == QuickMatch) {
            current->title = 1;
            current->cursor = 0;
            current->phase = ChooseMatchAction;
        } else {
            if (current->mode == 0)
                current->cursor = 0;
            else
                current->cursor = 2;
            current->phase = EditSearch;
        }
        break;
