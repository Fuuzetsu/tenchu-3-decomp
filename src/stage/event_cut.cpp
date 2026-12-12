#include "mission_event.h"
#include "packet_api.h"

void prepareSolid(SolidPacket *packet, int count);

void drawEventBlackout(EventManager *manager)
{
    manager->blackout.flags = 0;
    manager->blackout.color.rgba = 0xff000000;
    manager->blackout.position[0].x = 0x6c00;
    manager->blackout.position[1].x = 0x9400;
    manager->blackout.position[2].x = 0x6c00;
    manager->blackout.position[3].x = 0x9400;
    manager->blackout.position[0].y = 0x7880;
    manager->blackout.position[1].y = 0x7880;
    manager->blackout.position[2].y = 0x8780;
    manager->blackout.position[3].y = 0x8780;
    manager->blackout.position[0].z = 0xfffff0;
    manager->blackout.position[1].z = 0xfffff0;
    manager->blackout.position[2].z = 0xfffff0;
    manager->blackout.position[3].z = 0xfffff0;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    prepareSolid(&manager->blackout, 4);
    packetCursor = submitSolidQuad(packetCursor, &manager->blackout);
    packetCursor = packetState(packetCursor, 0);
}

// Cut offsets start after the 32-byte header. The offsets within a
// cut are relative to that cut's own directory.
int eventCutTrack(unsigned char **track, int cut, int index)
{
    int *record = (int *)(eventScene + 32);
    record = &record[cut << 1];
    int displacement = record[0];
    int duration = record[1];
    record = (int *)(eventScene + 32 + displacement);
    displacement = record[index];
    if (!displacement)
        *track = 0;
    else {
        *track = (unsigned char *)record;
        *track += displacement;
    }
    return duration;
}
