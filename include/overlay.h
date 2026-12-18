#pragma once

#include "draw_packets.h"

struct PendingOverlays {
    RectPacket fade;
    SpritePacket indicator;
    int hasFade;
    int hasIndicator;
};

extern PendingOverlays pendingOverlays;

void deferFade(const RectPacket *rect);
void submitDeferredFade();
void deferIndicator(const SpritePacket *sprite);
void submitDeferredIndicator();
