#pragma once

#include "draw_packets.h"

// The Xbox port queues work immediately but callers still thread the packet
// cursor through each state change and submission.
struct PacketCursor;
extern PacketCursor *packetCursor;
PacketCursor *resetPacketBlend(PacketCursor *cursor);
PacketCursor *packetState(PacketCursor *cursor, unsigned value);
PacketCursor *submitRectangle(PacketCursor *cursor, const RectPacket *packet);
PacketCursor *submitSprite(PacketCursor *cursor, const SpritePacket *packet);
PacketCursor *submitSolidQuad(PacketCursor *cursor, const SolidPacket *packet);
PacketCursor *submitTexturedQuad(PacketCursor *cursor, const TexturedPacket *packet);
PacketCursor *submitShadedQuad(PacketCursor *cursor, const TexturedPacket *packet);
PacketCursor *beginPacketFan(PacketCursor *cursor, const FanPoint *initial);
PacketCursor *submitFanPoint(PacketCursor *cursor, const FanPoint *point);
PacketCursor *setPacketBlend(PacketCursor *cursor, unsigned alpha);
PacketCursor *setPacketTexture(PacketCursor *cursor, int slot);
PacketCursor *packetStatePair(PacketCursor *cursor, unsigned first, unsigned second);
PacketCursor *clearPacketTexture(PacketCursor *cursor);
PacketCursor *passPacket(PacketCursor *cursor, unsigned value);
void finishPackets(PacketCursor *cursor);
void selectPacketLayer(int layer, int enable);
PacketCursor *passPacket(PacketCursor *cursor);
PacketCursor *passPacketAlpha(PacketCursor *cursor, short alpha);
