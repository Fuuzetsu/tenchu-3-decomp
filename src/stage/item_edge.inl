// Sweep from the trailing side of the item to the leading side of its
// destination. The final sample is clamped to the end of that interval.
#ifdef SWEEP_X
#define AXIS x
#define CROSS z
#define ALONG EdgeX
#define INSIDE InsideEdgeX
#define ACROSS InsideEdgeZ
#else
#define AXIS z
#define CROSS x
#define ALONG EdgeZ
#define INSIDE InsideEdgeZ
#define ACROSS InsideEdgeX
#endif

#ifdef NEGATIVE_TRAVEL
#define FACING_EDGE (s.edgeNormal.AXIS >= 0.0f)
#define WITHIN_STEP (s.edge.AXIS >= s.limit)
#define NEAR_SIDE + item->radius
#define FAR_SIDE - item->radius
#else
#define FACING_EDGE (0.0f >= s.edgeNormal.AXIS)
#define WITHIN_STEP (s.limit >= s.edge.AXIS)
#define NEAR_SIDE - item->radius
#define FAR_SIDE + item->radius
#endif

s.sample.AXIS = item->position.AXIS NEAR_SIDE;
s.limit = item->position.AXIS FAR_SIDE + s.step.AXIS;
while (1) {
    s.edges = terrainEdges(&s.sample, &s.edge, &s.edgeNormal, EdgeX | EdgeZ);
    if (s.edges & INSIDE) {
        if (FACING_EDGE) {
            s.offset = s.edge.AXIS - item->position.AXIS NEAR_SIDE;
            s.step.AXIS = s.offset;
            s.sum.AXIS += s.edgeNormal.AXIS;
            s.hasNormal = 1;
            s.finished = 1;
            s.result |= ItemHitWall;
        } else {
            s.offset = s.edge.AXIS - item->position.AXIS FAR_SIDE;
#ifdef NEGATIVE_TRAVEL
            if (s.step.AXIS > s.offset) {
#else
            if (s.offset > s.step.AXIS) {
#endif
                s.step.AXIS = s.offset;
                s.finished = 1;
            }
        }
        break;
    }
    if (s.edges & ALONG) {
        if (FACING_EDGE) {
            if (WITHIN_STEP) {
                s.offset = s.edge.AXIS - item->position.AXIS NEAR_SIDE;
                s.step.AXIS = s.offset;
                s.sum.AXIS += s.edgeNormal.AXIS;
                s.hasNormal = 1;
                s.result |= ItemHitWall;
            }
            s.finished = 1;
        }
    } else if (s.edges & ACROSS) {
        s.step.AXIS = 0.0f;
#if defined(SWEEP_X) && defined(NEGATIVE_TRAVEL)
        s.finished = 1;
        s.result |= ItemHitWall;
#endif
#ifdef NEGATIVE_TRAVEL
        s.sum.AXIS += 1.0f;
#else
        s.sum.AXIS -= 1.0f;
#endif
        s.sum.CROSS += s.edgeNormal.CROSS;
        s.hasNormal = 1;
#ifndef SWEEP_X
        // The Z sweep reports this corner as a floor contact.
        s.finished = 1;
        s.result |= ItemHitFloor;
#elif !defined(NEGATIVE_TRAVEL)
        s.finished = 1;
        s.result |= ItemHitWall;
#endif
    }
    if (s.finished)
        break;
#ifdef NEGATIVE_TRAVEL
    s.sample.AXIS -= heightMapSpacing;
    if (s.limit > s.sample.AXIS) {
#else
    s.sample.AXIS += heightMapSpacing;
    if (s.sample.AXIS > s.limit) {
#endif
        s.sample.AXIS = s.limit;
        s.finished = 1;
    }
}
#undef FACING_EDGE
#undef WITHIN_STEP
#undef NEAR_SIDE
#undef FAR_SIDE
#undef AXIS
#undef CROSS
#undef ALONG
#undef INSIDE
#undef ACROSS
