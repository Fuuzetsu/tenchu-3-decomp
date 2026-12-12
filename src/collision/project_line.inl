    int channel;
    BEGIN_TRACE();
    w->best[0].triangle = 0;
    w->best[0].distance = 100000.0f;
    w->best[1].triangle = 0;
    w->best[1].distance = 100000.0f;
    w->mask = mask;
    w->exclude = flags;
    copyVector(&w->delta, delta);
    sweptBounds(body, delta, w);
    normalizedVector(&w->direction, delta);
    w->length = length(delta);
    if (collisionRoot) {
#include "tree.inl"
        TRACE_RESULTS();
    } else {
#include "visit_groups.inl"
        TRACE_RESULTS();
    }
    syncCollisionWork();
    return collisions;
