// A steep cell reports the side that stops travel. Tied corners fall
// back to the leading edge for the requested direction.
#ifdef SWEEP_X
#define AXIS x
#define GOAL goalX
#define CELL_STEP terrainStepX
#define SWEEP sweepTerrainX
#define CLIP clipStepX
#define WALL WallX
#else
#define AXIS z
#define GOAL goalZ
#define CELL_STEP terrainStepZ
#define SWEEP sweepTerrainZ
#define CLIP clipStepZ
#define WALL WallZ
#endif

int CELL_STEP(const Vec4 *point, float *edge, float limit, float travel)
{
    struct {
        int bottom;
        float maxY;
        int top;
        float slope, minY;
        int i;
        Vec4 corner[4];
    } s;
    if (!terrainQuad(point, s.corner))
        return 0;
    s.minY = s.maxY = s.corner[0].y;
    s.top = s.bottom = 0;
    for (s.i = 1; s.i < 4; ++s.i) {
        if (s.minY > s.corner[s.i].y) {
            s.minY = s.corner[s.i].y;
            s.top = s.i;
        } else if (s.corner[s.i].y > s.maxY) {
            s.maxY = s.corner[s.i].y;
            s.bottom = s.i;
        }
    }
    if (s.minY > point->y)
        return 0;
    s.slope = (s.minY - s.maxY) / heightMapSpacing;
    if (s.slope > limit)
        return 0;
#ifdef SWEEP_X
    if ((s.bottom == 1 || s.bottom == 3) && (s.top == 0 || s.top == 2)) {
        *edge = s.corner[1].x;
        return 1;
    }
    if ((s.bottom == 0 || s.bottom == 2) && (s.top == 1 || s.top == 3)) {
        *edge = s.corner[0].x;
        return 2;
    }
    if (travel >= 0) {
        *edge = s.corner[0].x;
        return 2;
    }
    *edge = s.corner[1].x;
#else
    if ((s.bottom == 0 || s.bottom == 1) && (s.top == 2 || s.top == 3)) {
        *edge = s.corner[0].z;
        return 1;
    }
    if ((s.bottom == 2 || s.bottom == 3) && (s.top == 0 || s.top == 1)) {
        *edge = s.corner[2].z;
        return 2;
    }
    if (travel >= 0) {
        *edge = s.corner[0].z;
        return 2;
    }
    *edge = s.corner[2].z;
#endif
    return 1;
}

int SWEEP(Vec4 *point, float remaining, float *edge)
{
    int code;
    float GOAL = point->AXIS + remaining;
    float sign = remaining;
    if (sign > 0) {
        while (1) {
            code = CELL_STEP(point, edge, -1.72f, sign);
            if (code) {
                switch (code) {
                case 2:
                    if (GOAL >= *edge)
                        return code;
                }
            }
            if (0.0f >= remaining)
                break;
            point->AXIS += remaining > heightMapSpacing ? heightMapSpacing : remaining;
            remaining -= heightMapSpacing;
        }
    } else if (0.0f > sign) {
        while (1) {
            code = CELL_STEP(point, edge, -1.72f, sign);
            if (code) {
                switch (code) {
                case 1:
                    if (*edge >= GOAL)
                        return code;
                }
            }
            if (remaining >= 0)
                break;
            point->AXIS += -heightMapSpacing > remaining ? -heightMapSpacing : remaining;
            remaining += heightMapSpacing;
        }
    }
    return 0;
}

int CLIP(Actor *actor, const Vec4 *start)
{
    struct {
        float radius;
        Vec4 point;
        float edge;
        int result, hit;
    } s;
    s.result = 0;
    if (actor->movement.AXIS != 0) {
        s.edge = 0;
        s.radius = actor->movement.AXIS >= 0 ? actor->radius : -actor->radius;
        copyVector(&s.point, start);
        s.hit = SWEEP(&s.point, s.radius + actor->movement.AXIS, &s.edge);
        if (s.hit) {
            actor->contactNormal.AXIS = actor->movement.AXIS > 0 ? -1.0f : 1.0f;
            actor->movement.AXIS = s.edge - start->AXIS - s.radius;
            s.result |= WALL;
        }
    }
    return s.result;
}

#undef AXIS
#undef GOAL
#undef CELL_STEP
#undef SWEEP
#undef CLIP
#undef WALL
