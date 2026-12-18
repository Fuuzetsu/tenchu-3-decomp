// Submit the current frame in insertion order and reuse the slots next frame.
for (int slot = 0; slot < current->count; ++slot) {
    label = &current->sprites[slot];
    packetCursor = setPacketTexture(packetCursor, label->texture);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = submitSprite(packetCursor, label);
}
current->count = 0;
