#pragma once

#include "draw_packets.h"

struct PendingOverlays {
    RectPacket fade;
    SpritePacket sprite;
    int hasFade;
    int hasSprite;
};

extern PendingOverlays pendingOverlays;

void deferFade(const RectPacket *rect);
void submitDeferredFade();
void deferOverlay(const SpritePacket *sprite);
void submitDeferredOverlay();
