#pragma once

#include "draw_packets.h"
#include "effect_render.h"
#include "item_hook.h"
#include "screen.h"

#define BEGIN_HOOK_STRIP(screen)                         \
    effectView(screen, &view);                           \
    apiIdentity(&world);                                 \
    beginEffect(screen);                                 \
    appendEffectWord(EFFECT_ADDRESS(drawTrailStrip));     \
    appendEffectFloat(0.0f);                             \
    appendEffectWord(0);                                 \
    appendEffectWord(WorldTextureFormat);                \
    appendEffectWord(sizeof(TexturedPoint));             \
    appendEffectMatrix(&world)

#define APPEND_HOOK_VERTEX()                                          \
    if (index % 2)                                                    \
        appendTrailVertex(0, &point, 49, 123, &written, 0);           \
    else                                                              \
        appendTrailVertex(0, &point, 73, 123, &written, 0)

PacketCursor *appendCordVertex(PacketCursor *cursor, const Vec4 *point, int u, int v,
                               int *written, unsigned alpha, void *unused);
