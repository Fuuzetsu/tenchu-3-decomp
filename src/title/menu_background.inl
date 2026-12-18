// Both menus use the same four passes and wrap the second layer at 256 texels.
void UPDATE_BACKGROUND(void *data)
{
    Background *back = (Background *)data;
    int slot;
    SpritePacket *packet;
    if (*back->result) {
        destroyTask(back);
        return;
    }
    switch (back->phase) {
    case 0:
        for (slot = 0; slot < 4; ++slot) {
            packet = &back->sprites[slot];
            buildSprite(packet, &BACKGROUND_ART[slot]);
            prepareSprite(packet, 2);
        }
        back->scroll = 0;
        ++back->phase;
        break;
    }
    packet = &back->sprites[1];
    packet->uv[0].u = back->scroll;
    packet->uv[1].u = back->scroll + 0x1010;
    back->scroll -= 1;
    if (back->scroll < 0)
        back->scroll += 0x1000;
    for (slot = 0; slot < 4; ++slot) {
        packet = &back->sprites[slot];
        uploadResultPage(back->menu->legacySlots[packet->texture], 0);
        packetCursor = resetPacketBlend(packetCursor);
        packetCursor = clearPacketTexture(packetCursor);
        packetCursor = setPacketTexture(packetCursor, packet->texture);
        if (slot == 1) {
            packetCursor = passPacket(packetCursor, 0x1ff3);
            packetCursor = setPacketBlend(packetCursor, PacketSubtractSource);
        } else {
            packetCursor = passPacket(packetCursor, 0);
            packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        }
        packetCursor = submitSprite(packetCursor, packet);
        packetCursor = packetState(packetCursor, 0);
    }
}
