#include "player_frame.h"
#include "session_packet.h"

extern "C" void *memcpy(void *out, const void *in, unsigned size);

int sendPlayerInput()
{
    SessionPacket envelope(PlayerInputs);
    int result;
    PlayerInputBatch *batch = (PlayerInputBatch *)envelope.data();
    batch->sequence = inputSequence;
    memcpy(batch->frames, &playerInputFrames[playerReadIndex], sizeof(batch->frames));
    playerReadIndex += InputBatchSize;
    if (playerReadIndex >= PlaybackFrames)
        playerReadIndex = 0;
    if (sessionHost) {
        SessionAddress address(guestAddress, 1000);
        result = sendSessionPacket(&envelope, address.get());
    } else {
        SessionAddress address(hostAddress, 1000);
        result = sendSessionPacket(&envelope, address.get());
    }
    inputSequence += InputBatchSize;
    return 1;
}
