#include "session_transport.h"
#include "linkage.h"

DATA_SECTION int sessionStatus = 0;

// These callbacks fold into the empty body and the menu's integer setter.
void receiveHeartbeat()
{
}

void receiveCursorPacket(short cursor)
{
    remoteSelection = cursor;
}

void receiveStatus(StatusMessage *message)
{
    StatusMessage *record = message;
    if (peerUser.low != record->sender.low || peerUser.high != record->sender.high ||
        (peerUser.flags & 3) != (message->sender.flags & 3))
        return;
    sessionStatus = message->status;
}

void receiveVoice(VoiceMessage *message)
{
    for (unsigned short i = 0; i < message->count; ++i) {
        SessionRecord *record = &message->records[i];
        voiceService.receive(record->user, record->data, sizeof(record->data));
    }
}

void LobbyAttributes::copy(LobbyMessage *message)
{
    for (int i = 0; i < 9; ++i)
        fields[i] = message->fields[i];
}

int receiveLobbyUpdate(LobbyMessage message)
{
    lobbyStats[RemotePlayerStats].copy(&message);
    return 1;
}
