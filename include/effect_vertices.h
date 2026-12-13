#pragma once

#include "effect_queue.h"
#include "draw_packets.h"

// Effect producers expand the four corners in order, calling the word
// writers for each attribute. Screen vertices also carry reciprocal W.
#define APPEND_WORLD_VERTEX(p)                       \
    appendEffectPosition((p).x, (p).y, (p).z);       \
    appendEffectWord((p).color);                     \
    appendEffectUV((p).u, (p).v)

#define APPEND_SCREEN_VERTEX(p)                      \
    appendEffectPosition((p).x, (p).y, (p).z);       \
    appendEffectFloat((p).rhw);                      \
    appendEffectWord((p).color);                     \
    appendEffectUV((p).u, (p).v)

#define APPEND_QUAD(vertices, emit)     \
    emit(vertices[0]);                  \
    emit(vertices[1]);                  \
    emit(vertices[2]);                  \
    emit(vertices[3])

#define APPEND_SOLID_VERTEX(p) \
    appendEffectPosition((p).x, (p).y, (p).z); \
    appendEffectWord((p).color)
