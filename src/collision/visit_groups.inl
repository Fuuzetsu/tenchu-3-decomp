// Leaf lists have an unsigned 16-bit count followed by group indices.
// The flat traversal uses the signed count from the BOH header instead.
#if LEAF
    leafCount = *w->leaf;
    ++w->leaf;
    for (groupIndex = 0; groupIndex < leafCount; ++groupIndex) {
        object = BOH_GROUP(*w->leaf);
        ++w->leaf;
        if (!(object->flags & (GroupDisabled | GroupVisited))) {
#else
    for (groupIndex = 0; groupIndex < collisionGroupCount; ++groupIndex) {
        object = BOH_GROUP(groupIndex);
        if (!(object->flags & GroupDisabled)) {
#endif
#if SEARCH == FIRST_LINE && LEAF
            if (groupOnLine(object, &body->position, w, 0)) {
                if (firstInGroup(object, body)) {
                    ++collisions;
                    if (w->candidate[0].triangle)
                        w->best[0] = w->candidate[0];
                    break;
                }
            }
#else
#if SEARCH == NEAREST_LINE || SEARCH == FIRST_LINE
            if (!groupOnLine(object, &body->position, w, 0))
                continue;
#else
            if (!groupInBounds(object, body, &w->min, &w->max))
                continue;
#endif
#if SEARCH == BOTH_PROJECTIONS
            if (!projectGroup(object, body, STRICT))
                continue;
            ++collisions;
            for (channel = 0; channel < 2; ++channel) {
                if (w->best[channel].distance >= w->candidate[channel].distance ||
                    !w->best[channel].triangle) {
                    if (w->candidate[channel].triangle)
                        w->best[channel] = w->candidate[channel];
                }
            }
#elif SEARCH == FIRST_LINE
            if (!firstInGroup(object, body))
                continue;
            ++collisions;
            // The flat path keeps going, even after a hit.
            if (w->candidate[0].triangle)
                w->best[0] = w->candidate[0];
#else
#if SEARCH == NEAREST_LINE
            if (!nearestInGroup(object, body, strict))
                continue;
#else
            if (!collectInGroup(object, w, strict))
                continue;
#endif
            ++collisions;
            if (w->best[0].distance >= w->candidate[0].distance || !w->best[0].triangle) {
                if (w->candidate[0].triangle) {
#if SEARCH == NEAREST_LINE
                    // This variant does not copy the triangle index.
                    copyVector(&w->best[0].point, &w->candidate[0].point);
                    w->best[0].triangle = w->candidate[0].triangle;
                    w->best[0].distance = w->candidate[0].distance;
#else
                    w->best[0] = w->candidate[0];
#endif
                }
            }
#endif
#endif
        }
#if LEAF
        object->flags |= GroupVisited;
#endif
    }
