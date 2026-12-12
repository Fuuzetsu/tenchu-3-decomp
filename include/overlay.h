#pragma once

#include "draw_packets.h"

void deferFade(const RectPacket *rect);
void submitDeferredFade();
void deferOverlay(const SpritePacket *sprite);
void submitDeferredOverlay();
