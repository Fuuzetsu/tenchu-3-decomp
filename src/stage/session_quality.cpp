#include "session_join.h"
#include "linkage.h"

DATA_SECTION int hostingLobby = 0;
DATA_SECTION InvitedMatch invitedLobby = {};
DATA_SECTION LobbyResult selectedLobby = {};

int connectionQuality(LobbyResult *entry)
{
    unsigned short medianDelay;
    int quality = -1;
    int weight;
    float loss;
    unsigned up, down;

    if (entry) {
        loss = (float)(entry->quality->sent - entry->quality->received) / entry->quality->sent;
        medianDelay = entry->quality->medianDelay;
        up = entry->quality->upstream;
        down = entry->quality->downstream;
    } else if (hostingLobby) {
        loss = (float)(invitedLobby.quality->sent - invitedLobby.quality->received) /
               invitedLobby.quality->sent;
        medianDelay = invitedLobby.quality->medianDelay;
        up = invitedLobby.quality->upstream;
        down = invitedLobby.quality->downstream;
    } else {
        loss = (float)(selectedLobby.quality->sent - selectedLobby.quality->received) /
               selectedLobby.quality->sent;
        medianDelay = selectedLobby.quality->medianDelay;
        up = selectedLobby.quality->upstream;
        down = selectedLobby.quality->downstream;
    }
    weight = (int)(medianDelay * (loss + 1.0f));
    if (up < 16000)
        weight += 250;
    if (down <= 170000 && down >= 100000)
        weight += 120;
    if (down < 100000)
        weight += 250;

    if (weight <= 120)
        quality = 0;
    else if (weight > 120 && weight <= 250)
        quality = 1;
    else if (weight > 250)
        quality = 2;
    else
        quality = 1;
    return quality;
}
