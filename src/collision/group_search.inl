#if SEARCH == COLLECT_NORMALS
#define ORIGIN (&w->origin)
#else
#define ORIGIN (&body->position)
    CollisionWork *w = (CollisionWork *)spriteBuffer;
#endif
    const StageTriangle *triangle;
    int faceIndex, inFlight;
    const unsigned *material = 0;
    int plane;

    w->lineHits = 0;
    w->normalHits = 0;
    w->normal.w = 1.0f;
    w->candidate[1].distance = 0.0f;
    w->candidate[0].distance = 0.0f;
    w->candidate[1].triangle = 0;
    w->candidate[0].triangle = 0;
    triangle = (const StageTriangle *)(group + 1);
    inFlight = 0;
    for (faceIndex = 0; faceIndex < group->count; ++faceIndex) {
#if SEARCH == BOTH_PROJECTIONS || SEARCH == COLLECT_NORMALS
        // A zero flag word stalls this pointer for the rest of the loop.
        if (triangle->a.w == 0.0f)
            continue;
#endif
        material = (const unsigned *)&triangle->a.w;
        if (!(*material & w->mask)) {
            ++triangle;
            continue;
        }
        if (*material & w->exclude) {
            ++triangle;
            continue;
        }
        copyTriangle(&w->triangle, triangle);

        // Reject a line that misses the triangle's bounding sphere.
        traceSubtract(&w->temp, &w->triangle.sphere, ORIGIN);
        traceOffset(&w->temp, ORIGIN, &w->direction, traceDot(&w->direction, &w->temp));
        if (traceDistance(&w->temp, &w->triangle.sphere) > w->triangle.sphere.w) {
            ++triangle;
            continue;
        }
        w->temp.x = traceDot(&w->triangle.normal, &w->direction);
        // Accept an overshoot of one unit in the last place.
        if (w->temp.x <= 1.0f || *(unsigned *)&w->temp.x == 0x3f800001) {
            traceSubtract(&w->start, ORIGIN, &w->triangle.normal);
            plane = trianglePlaneSide(w);
            if (plane == InFrontOfPlane) {
                ++triangle;
                continue;
            }
            if (inFlight) {
                READ_PENDING();
#if SEARCH == BOTH_PROJECTIONS
                saveIntersections(w);
#elif SEARCH == FIRST_LINE
                SAVE_LINE(break);
#else
                SAVE_LINE((void)0);
#if SEARCH == COLLECT_NORMALS
                APPEND_NORMAL();
#endif
#endif
            }
            w->source = triangle;
            w->index = faceIndex;
#if SEARCH == FIRST_LINE
            PROJECT(-800.0f);
#else
            if (strict)
                PROJECT(-1.0f);
            else
                PROJECT(-800.0f);
#endif
            ++inFlight;
        }
        ++triangle;
    }
    if (inFlight) {
        READ_PENDING();
#if SEARCH == BOTH_PROJECTIONS
        saveIntersections(w);
#else
        SAVE_LINE((void)0);
#if SEARCH == COLLECT_NORMALS
        APPEND_NORMAL();
#endif
#endif
    }
#if SEARCH == BOTH_PROJECTIONS
    return w->lineHits + w->normalHits;
#else
    return w->lineHits;
#endif
#undef ORIGIN
