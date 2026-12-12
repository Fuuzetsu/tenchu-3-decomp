#include "stage_collision.h"
#include "trace_modes.h"
#include "linkage.h"

void minVector(Vec4 *out, const Vec4 *a, const Vec4 *b);
void maxVector(Vec4 *out, const Vec4 *a, const Vec4 *b);
void syncCollisionWork();
DATA_SECTION int collisionDepth = 0;

#define LEAF 0
#define BEGIN_TRACE()                                          \
    int collisions = 0;                                        \
    CollisionWork *w = (CollisionWork *)spriteBuffer;           \
    int groupIndex;                                            \
    CollisionGroup *object;                                    \
    syncCollisionWork();                                       \
    clearGroupFlags()

#define TRACE_RESULTS()                                        \
    if (hit) {                                                 \
        if (collisions)                                        \
            writeIntersections(hit, w);                        \
        else {                                                 \
            hit->count = 0;                                    \
            hit->normalCount = 0;                              \
        }                                                      \
    }

#define TRACE_BOUNDS()                                         \
    addDisplacement(&w->temp, delta, &body->position);          \
    minVector(&w->min, &w->temp, &body->position);             \
    maxVector(&w->max, &w->temp, &body->position)

#define SEARCH BOTH_PROJECTIONS
#define VISIT_LEFT() collisions += projectLeaf(body, STRICT)
#define VISIT_RIGHT() VISIT_LEFT()

#define STRICT 0
int traceStageLine(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags)
{
#include "project_line.inl"
}
#undef STRICT

#define STRICT 1
int checkBodyContacts(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags)
{
#include "project_line.inl"
}
#undef STRICT
#undef SEARCH
#undef VISIT_LEFT
#undef VISIT_RIGHT

#define SEARCH NEAREST_LINE
#define VISIT_LEFT() collisions += nearestInLeaf(body, strict)
#define VISIT_RIGHT() VISIT_LEFT()
int traceBodyFiltered(CollisionBody *body, const Vec4 *delta, CollisionResult *hit,
                      unsigned mask, unsigned flags, int strict)
{
    BEGIN_TRACE();
    w->best[0].triangle = 0;
    w->best[1].triangle = 0;
    w->best[0].distance = 100000.0f;
    w->mask = mask;
    w->exclude = flags;
    copyVector(&w->delta, delta);
    normalizedVector(&w->direction, delta);
    w->length = length(delta);
    TRACE_BOUNDS();
    if (collisionRoot) {
#include "tree.inl"
        if (hit)
            writeIntersections(hit, w);
    } else {
#include "visit_groups.inl"
        if (hit)
            writeIntersections(hit, w);
    }
    syncCollisionWork();
    return collisions;
}
#undef SEARCH
#undef VISIT_LEFT
#undef VISIT_RIGHT

int traceBodyStrict(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags)
{
    return traceBodyFiltered(body, delta, hit, mask, flags, 1);
}

#define SEARCH FIRST_LINE
#define VISIT_LEFT() if (collisions += firstInLeaf(body)) break
#define VISIT_RIGHT() VISIT_LEFT()
int traceFirstInGroups(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags)
{
    BEGIN_TRACE();
    w->best[0].triangle = 0;
    w->best[0].distance = 100000.0f;
    w->best[1].triangle = 0;
    w->best[1].distance = 100000.0f;
    w->mask = mask;
    w->exclude = flags;
    copyVector(&w->delta, delta);
    TRACE_BOUNDS();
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
}
#undef SEARCH
#undef VISIT_LEFT
#undef VISIT_RIGHT

int collectStageHits(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask,
                     unsigned flags, StageHit *list, int capacity, int *count)
{
    return collectStageHitsFiltered(body, delta, hit, mask, flags, list, capacity, count, 0);
}

int collectStageHitsStrict(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask,
                           unsigned flags, StageHit *list, int capacity, int *count)
{
    return collectStageHitsFiltered(body, delta, hit, mask, flags, list, capacity, count, 1);
}

#define SEARCH COLLECT_NORMALS
#define VISIT_LEFT() collisions += collectInLeaf(body, strict)
// Right leaves always use the wider threshold.
#define VISIT_RIGHT() collisions += collectInLeaf(body, 0)
int collectStageHitsFiltered(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask,
                             unsigned flags, StageHit *list, int capacity, int *count, int strict)
{
    BEGIN_TRACE();
    w->best[0].triangle = 0;
    w->best[0].distance = 100000.0f;
    w->best[1].triangle = 0;
    w->list = list;
    w->capacity = capacity;
    w->count = 0;
    sweptBounds(body, delta, w);
    if (collisionRoot) {
        w->mask = mask;
        w->exclude = flags;
        copyVector(&w->origin, &body->position);
        copyVector(&w->delta, delta);
        normalizedVector(&w->direction, &w->delta);
        w->length = length(&w->delta);
#include "tree.inl"
        TRACE_RESULTS();
        *count = w->count;
        if (*count)
            ++collisions;
    } else {
        copyVector(&w->origin, &body->position);
        normalizedVector(&w->direction, delta);
        w->length = length(delta);
        w->mask = mask;
        w->exclude = flags;
#include "visit_groups.inl"
        TRACE_RESULTS();
        *count = w->count;
        if (*count)
            ++collisions;
    }
    syncCollisionWork();
    return collisions;
}
