#pragma once

// Retain the largest displacement on each side of the actor. Opposing
// horizontal pushes are averaged. Vertical pushes are always summed.
#define START_AXIS(axis, low, high)                      \
    if (0.0f > actor->movement.axis) {                   \
        s.low = FLOAT_COMPONENT(actor->movement.axis);   \
        s.high = 0;                                      \
    } else {                                             \
        s.low = 0;                                       \
        s.high = FLOAT_COMPONENT(actor->movement.axis);  \
    }

#define KEEP_EXTREMES(low, high)          \
    if (s.low > s.push)                   \
        s.low = FLOAT_COMPONENT(s.push);  \
    else if (s.push > s.high)             \
        s.high = FLOAT_COMPONENT(s.push)

#define PUSH_LINE(axis, low, high)       \
    s.push = s.normal.axis * s.overlap;  \
    s.end.axis += s.push;                \
    KEEP_EXTREMES(low, high)

#define PUSH_NORMAL(axis, low, high)     \
    s.push = s.normal.axis * s.overlap;  \
    KEEP_EXTREMES(low, high)

#define RESOLVE_AXIS(axis, low, high)                    \
    if (0.0f > s.low && s.high > 0.0f)                   \
        actor->movement.axis = (s.low + s.high) * 0.5f;  \
    else                                                 \
        actor->movement.axis = s.low + s.high
