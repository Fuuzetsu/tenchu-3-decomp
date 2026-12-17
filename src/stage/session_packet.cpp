#include "session_packet.h"
#include "player_frame.h"

SessionPacket::SessionPacket(unsigned char kind)
{
    type = kind;
    payloadLength = sizeof(payload);
    length = fixedLength();
}

void SessionPacket::setPayloadLength(int size)
{
    payloadLength = size;
    length = fixedLength();
}

unsigned char SessionPacket::kind()
{
    return type;
}

int SessionPacket::capacity()
{
    return sizeof(*this);
}

int SessionPacket::fixedLength()
{
    switch (type) {
    case 1: return 10;
    case 2: return 146;
    case 3: return 34;
    case 4: return 42;
    case 5: return 2;
    case Heartbeat: return 2;
    case WorldFrames: return payloadLength + 2;
    case PlayerInputs: return sizeof(PlayerInputBatch) + 2;
    case SessionSignals: return 6;
    case MenuChoice: return 8;
    case MenuPreview: return 10;
    case MenuConfirmation: return 6;
    case MenuCursor: return 4;
    case SessionStatus: return 30;
    case SessionRecordList: return 2;
    case JoinRequest: return 50;
    case CancelJoin: return 2;
    case JoinAccepted: return 51;
    case JoinDeclined: return 2;
    case SessionBusy: return 2;
    case LobbyUpdate: return 146;
    }
    return 0;
}

int SessionPacket::size()
{
    return fixedLength() + extraLength() + 2;
}

int SessionPacket::extraLength()
{
    switch (type) {
    case 1: return 0;
    case 2: return 0;
    case 3: return 0;
    case 4: return 0;
    case 5: return 0;
    case Heartbeat: return 0;
    case WorldFrames: return 0;
    case PlayerInputs: return 0;
    case SessionSignals: return 0;
    case MenuChoice: return 0;
    case MenuPreview: return 0;
    case MenuConfirmation: return 0;
    case MenuCursor: return 0;
    case SessionStatus: return 0;
    case SessionRecordList: return recordCount * sizeof(SessionRecord) + 2;
    case JoinRequest: return 0;
    case CancelJoin: return 0;
    case JoinAccepted: return 0;
    case JoinDeclined: return 0;
    case SessionBusy: return 0;
    case LobbyUpdate: return 0;
    }
    return 0;
}

int SessionPacket::headerLength()
{
    return 3;
}

void *SessionPacket::data()
{
    return payload;
}
