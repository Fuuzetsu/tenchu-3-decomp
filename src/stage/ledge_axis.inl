// Scan to the end of the signed displacement, testing the last cell
// even when the displacement is shorter than the height map spacing.
#ifdef NEGATIVE
#define IN_REACH CELL.AXIS >= s.limit
#define NEIGHBOR_STEP -=
#else
#define IN_REACH s.limit >= CELL.AXIS
#define NEIGHBOR_STEP +=
#endif
#ifdef CHECK_X
#define CELL edge
#define LANDING topPoint
#else
#define CELL s.cell
#define LANDING s.landing
#endif
while (1) {
    s.sides = ledgeCell(position, &CELL, s.height);
    if (s.sides & SIDE) {
        if (IN_REACH && CELL.top > actor->position.y && position->y > CELL.top) {
            copyVector(&s.neighbor, position);
            s.neighbor.AXIS NEIGHBOR_STEP heightMapSpacing;
#ifdef CHECK_X
            s.farSides = ledgeCell(&s.neighbor, &s.across, 20);
            if (s.farSides & 3)
                break;
            s.savedX = FLOAT_COMPONENT(position->x);
            s.top = FLOAT_COMPONENT(CELL.top);
            s.edge.x = FLOAT_COMPONENT(CELL.x);
            s.edge.y = FLOAT_COMPONENT(CELL.top);
            s.edge.z = FLOAT_COMPONENT(position->z);
#else
            if (ledgeCell(&s.neighbor, &s.across, 20) & 12)
                break;
            s.savedZ = FLOAT_COMPONENT(position->z);
            s.top = FLOAT_COMPONENT(CELL.top);
            s.edge.x = FLOAT_COMPONENT(position->x);
            s.edge.y = FLOAT_COMPONENT(CELL.top);
            s.edge.z = FLOAT_COMPONENT(CELL.z);
#endif
            LANDING.x = s.edge.x - sine(HEADING) * (heightMapSpacing + 10);
            LANDING.z = s.edge.z - cosine(HEADING) * (heightMapSpacing + 10);
            LANDING.y = FLOAT_COMPONENT(s.edge.y);
            s.floor = terrainMaterialHeight(&LANDING, &s.surface);
            if (absoluteValue(s.edge.y - s.floor) > 60)
                return NoLedge;
            actor->surface = (signed char)s.surface & 7;
            resetSurfaceView(actor);
            if (ledgeBlocked(actor, &s.edge, HEADING))
                return LedgeObstructed;
#ifdef CHECK_X
            actor->position.x = FLOAT_COMPONENT(s.savedX);
            actor->position.y = FLOAT_COMPONENT(s.top);
            s.grab->position.x = FLOAT_COMPONENT(CELL.x);
            s.grab->position.y = FLOAT_COMPONENT(CELL.top);
            s.grab->position.z = position->z;
#else
            actor->position.z = FLOAT_COMPONENT(s.savedZ);
            actor->position.y = FLOAT_COMPONENT(s.top);
            s.grab->position.x = position->x;
            s.grab->position.y = FLOAT_COMPONENT(CELL.top);
            s.grab->position.z = FLOAT_COMPONENT(CELL.z);
#endif
            s.grab->heading = HEADING;
            s.grab->axisAligned = 1;
            return LedgeFound;
        }
    } else if (s.sides)
        break;
#ifdef NEGATIVE
    if (delta >= 0)
        break;
    position->AXIS += -heightMapSpacing > delta ? -heightMapSpacing : delta;
    delta += heightMapSpacing;
#else
    if (0.0f >= delta)
        break;
    position->AXIS += delta > heightMapSpacing ? heightMapSpacing : delta;
    delta -= heightMapSpacing;
#endif
}
#undef IN_REACH
#undef NEIGHBOR_STEP
#undef CELL
#undef LANDING
