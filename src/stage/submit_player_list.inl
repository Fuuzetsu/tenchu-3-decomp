// Keep the list behind the action menu until it returns to selection.
packetCursor = setPacketTexture(packetCursor, current->heading.texture);
packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
packetCursor = submitSprite(packetCursor, &current->heading);
for (int slot = 0; slot < current->count; ++slot) {
    label = &current->sprites[slot];
    packetCursor = setPacketTexture(packetCursor, label->texture);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = submitSprite(packetCursor, label);
}
if (current->phase == 10)
    current->count = 0;
