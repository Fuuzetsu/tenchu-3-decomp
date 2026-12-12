#include "stage_collision.h"
#include "trace_modes.h"

#define LEAF 1
#define LEAF_ITERATOR                                 \
    int collisions = 0;                               \
    CollisionWork *w = (CollisionWork *)spriteBuffer;  \
    unsigned short groupIndex, leafCount;             \
    CollisionGroup *object

#define SEARCH BOTH_PROJECTIONS
#define STRICT strict
int projectLeaf(CollisionBody *body, int strict)
{
    LEAF_ITERATOR;
    int channel;
#include "visit_groups.inl"
    return collisions;
}
#undef STRICT
#undef SEARCH

#define SEARCH NEAREST_LINE
int nearestInLeaf(CollisionBody *body, int strict)
{
    LEAF_ITERATOR;
#include "visit_groups.inl"
    return collisions;
}
#undef SEARCH

#define SEARCH FIRST_LINE
int firstInLeaf(CollisionBody *body)
{
    LEAF_ITERATOR;
#include "visit_groups.inl"
    return collisions;
}
#undef SEARCH

#define SEARCH COLLECT_NORMALS
int collectInLeaf(CollisionBody *body, int strict)
{
    LEAF_ITERATOR;
#include "visit_groups.inl"
    return collisions;
}
#undef SEARCH
