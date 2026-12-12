#include "draw_queue.h"
#include "packet_api.h"

PacketCursor *packetCursor;

PacketCursor *resetPacketBlend(PacketCursor *cursor)
{
    drawQueue.resetBlend();
    return cursor;
}

PacketCursor *packetState(PacketCursor *cursor, unsigned value)
{
    drawQueue.unusedState(value);
    return cursor;
}

PacketCursor *submitRectangle(PacketCursor *cursor, const RectPacket *packet)
{
    drawQueue.rectangle(packet);
    return cursor;
}

PacketCursor *submitSprite(PacketCursor *cursor, const SpritePacket *packet)
{
    drawQueue.sprite(packet);
    return cursor;
}

PacketCursor *submitSolidQuad(PacketCursor *cursor, const SolidPacket *packet)
{
    drawQueue.solidQuad(packet);
    return cursor;
}

PacketCursor *submitTexturedQuad(PacketCursor *cursor, const TexturedPacket *packet)
{
    drawQueue.texturedQuad(packet);
    return cursor;
}

PacketCursor *submitShadedQuad(PacketCursor *cursor, const TexturedPacket *packet)
{
    drawQueue.shadedQuad(packet);
    return cursor;
}

PacketCursor *beginPacketFan(PacketCursor *cursor, const FanPoint *initial)
{
    drawQueue.beginFan();
    return cursor;
}

PacketCursor *submitFanPoint(PacketCursor *cursor, const FanPoint *point)
{
    drawQueue.fanPoint(point);
    return cursor;
}

PacketCursor *setPacketBlend(PacketCursor *cursor, unsigned alpha)
{
    drawQueue.setBlend(alpha);
    return cursor;
}

PacketCursor *setPacketTexture(PacketCursor *cursor, int slot)
{
    drawQueue.selectTexture(slot);
    return cursor;
}

PacketCursor *packetStatePair(PacketCursor *cursor, unsigned first, unsigned second)
{
    drawQueue.unusedPair(first, second);
    return cursor;
}

PacketCursor *clearPacketTexture(PacketCursor *cursor)
{
    drawQueue.clearTexture();
    return cursor;
}

PacketCursor *passPacket(PacketCursor *cursor, unsigned)
{
    return cursor;
}

PacketCursor *passPacket(PacketCursor *cursor)
{
    return cursor;
}

PacketCursor *passPacketAlpha(PacketCursor *cursor, short)
{
    return cursor;
}
