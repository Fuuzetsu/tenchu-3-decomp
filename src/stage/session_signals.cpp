#include "session_packet.h"
#include "player_frame.h"
#include "linkage.h"

DATA_SECTION unsigned queuedSignals = 0;
DATA_SECTION unsigned remoteSignals = 0;
DATA_SECTION int peerReady = 0;
DATA_SECTION unsigned sessionFrame = 1;
DATA_SECTION const float recordSendInterval = 0.1f;
DATA_SECTION short remoteSelection = 0;
DATA_SECTION unsigned remoteActions = 0;
DATA_SECTION unsigned pendingActions = 0;

void queueSessionSignal(unsigned flags)
{
    queuedSignals |= flags;
}

unsigned sessionSignals()
{
    return remoteSignals;
}

void clearSessionSignal(unsigned flags)
{
    remoteSignals &= ~flags;
}

void setSessionSignal(unsigned flags)
{
    remoteSignals |= flags;
}

void sendSessionSignals()
{
    if (queuedSignals) {
        SessionPacket packet(SessionSignals);
        unsigned *signals = (unsigned *)packet.data();
        *signals = queuedSignals;
        sendSessionPacket(&packet, 0);
        queuedSignals = 0;
    }
}

void receiveSessionSignals(unsigned flags)
{
    remoteSignals |= flags;
    if (remoteSignals & 1)
        peerReady = 1;
}

void receiveMenuChoice(ChoiceMessage choice)
{
    if (choice.actions & 0x80000000) {
        if (choice.actions & 1) {
            remoteSelection = choice.value;
            setSessionSignal(8);
        } else {
            remoteSelection = choice.value;
            setSessionSignal(16);
        }
        ++playerFramesReady;
    } else {
        remoteSelection = choice.value;
        remoteActions = choice.actions;
        ++playerFramesReady;
    }
}

short remoteMenuChoice()
{
    return remoteSelection;
}

void receiveMenuPreview(PreviewMessage menu)
{
    remoteSelection = menu.first | (menu.second << 8);
}

void sendMenuConfirmation(short first, short second)
{
    SessionPacket envelope(MenuConfirmation);
    ConfirmationMessage *choice = (ConfirmationMessage *)envelope.data();
    choice->first = first;
    choice->second = second;
    sendSessionPacket(&envelope, 0);
}

void receiveMenuConfirmation(ConfirmationMessage choice)
{
    remoteSelection = choice.first | (choice.second << 8);
    setSessionSignal(8);
}

void receiveMenuCursor(short cursor)
{
    remoteSelection = cursor;
}
