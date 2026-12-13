#include "session_packet.h"

#define SEND_TO_PEER(packet)                             \
    if (sessionHost) {                                   \
        SessionAddress address(guestAddress, 1000);       \
        sendSessionPacket(&packet, address.get());        \
    } else {                                             \
        SessionAddress address(hostAddress, 1000);        \
        sendSessionPacket(&packet, address.get());        \
    }

void sendMenuChoice(short value, int confirm, int cancel, int finalChoice)
{
    if (confirm)
        pendingActions |= 1;
    if (cancel)
        pendingActions |= 2;
    if (finalChoice) {
        SessionPacket envelope(MenuChoice);
        ChoiceMessage *choice = (ChoiceMessage *)envelope.data();
        choice->value = value;
        pendingActions |= 0x80000000;
        choice->actions = pendingActions;
        sendSessionPacket(&envelope, 0);
    } else if (sessionFrame % 5 == 0) {
        SessionPacket envelope(MenuChoice);
        ChoiceMessage *choice = (ChoiceMessage *)envelope.data();
        choice->value = value;
        choice->actions = pendingActions;
        SEND_TO_PEER(envelope)
        pendingActions = 0;
        sessionFrame = 0;
    }
}

void sendMenuPreview(short first, short second, unsigned flags)
{
    if (sessionFrame % 5 == 0) {
        SessionPacket packet(MenuPreview);
        PreviewMessage *menu = (PreviewMessage *)packet.data();
        menu->flags = flags;
        menu->first = first;
        menu->second = second;
        SEND_TO_PEER(packet)
    }
}

void sendMenuCursor(short cursor)
{
    if (sessionFrame % 5)
        return;
    SessionPacket envelope(MenuCursor);
    short *choice = (short *)envelope.data();
    *choice = cursor;
    SEND_TO_PEER(envelope)
}
