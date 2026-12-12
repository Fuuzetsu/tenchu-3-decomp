#include "stage_collision.h"
#include "trace_modes.h"

// Intersection results are read one triangle later. The pending result
// is drained again at the end of the group.
#define PROJECT(threshold)                                                     \
    intersectTriangle(threshold, &w->start, &w->triangle.a, &w->triangle.b,    \
                      &w->triangle.c, &w->triangle.normal, &w->direction)

#define READ_PENDING()                                   \
    readIntersections(w, &w->linePoint, &w->normalPoint); \
    --inFlight

#define SAVE_LINE(action)                                                      \
    if (w->lineInside && w->lineDistance > 0.0f && w->lineDistance <= w->length && \
        (!w->lineHits || w->lineDistance < w->candidate[0].distance)) {        \
        copyVector(&w->candidate[0].point, &w->linePoint);                     \
        w->candidate[0].distance = w->lineDistance;                            \
        w->candidate[0].index = w->index;                                      \
        w->candidate[0].triangle = w->source;                                  \
        ++w->lineHits;                                                         \
        action;                                                                \
    }

#define APPEND_NORMAL()                                                        \
    if (w->normalInside && w->normalDistance > 0.0f && w->normalDistance <= w->length && \
        w->capacity > w->count) {                                              \
        StageHit *entry = w->list;                                             \
        entry += w->count;                                                     \
        copyVector(&entry->point, &w->normalPoint);                            \
        entry->distance = w->normalDistance;                                   \
        entry->index = w->index;                                               \
        entry->triangle = w->source;                                           \
        ++w->count;                                                            \
    }


#define SEARCH BOTH_PROJECTIONS
int projectGroup(const CollisionGroup *group, const CollisionBody *body, int strict)
{
#include "group_search.inl"
}
#undef SEARCH

#define SEARCH NEAREST_LINE
int nearestInGroup(const CollisionGroup *group, const CollisionBody *body, int strict)
{
#include "group_search.inl"
}
#undef SEARCH

#define SEARCH FIRST_LINE
int firstInGroup(const CollisionGroup *group, const CollisionBody *body)
{
#include "group_search.inl"
}
#undef SEARCH

#define SEARCH COLLECT_NORMALS
int collectInGroup(const CollisionGroup *group, CollisionWork *w, int strict)
{
#include "group_search.inl"
}
#undef SEARCH
