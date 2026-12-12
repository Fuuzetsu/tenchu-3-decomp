// Current cell at GRID.sample. The stage may adjust the lookup position.
// A--B   +X
// | /|
// C--D   -Z
copyVector(&s.local, &GRID.sample);
if (findHeightMap)
    s.map = findHeightMap(&s.local);
if (s.map) {
    s.valid = 1;
    s.local.x -= s.map->origin.x;
    s.local.z -= s.map->origin.z;
    s.offset = s.map->heightOffset;
    HEIGHTS = (float *)((unsigned char *)s.map + s.offset);
    GRID.grid.x = s.local.x / s.map->spacing;
    GRID.grid.z = -(s.local.z / s.map->spacing);
    GRID.cell.x = truncateFloat(GRID.grid.x);
    GRID.cell.z = truncateFloat(GRID.grid.z);
#ifdef VISIT_ONCE
    if (cellHistory.previousColumn == GRID.cell.x) {
        GRID.row = GRID.steps;
        continue;
    }
    if (GRID.cell.x == cellHistory.lastX && GRID.cell.z == cellHistory.lastZ) {
        s.valid = 0;
    } else
#endif
    if (GRID.cell.x < 0 || GRID.cell.x >= s.map->width) {
        s.valid = 0;
    } else if (GRID.cell.z < 0 || GRID.cell.z >= s.map->depth) {
        s.valid = 0;
    } else {
        floatVector(&GRID.grid, &GRID.cell);
        GRID.index = (s.map->width + 1) * GRID.cell.z;
        GRID.index += GRID.cell.x;
        s.a.x = GRID.grid.x * s.map->spacing;
        s.a.y = HEIGHTS[GRID.index];
        s.a.z = -(GRID.grid.z * s.map->spacing);
        s.a.x += s.map->origin.x;
        s.a.z += s.map->origin.z;
        ++GRID.index;
        s.b.x = s.a.x + s.map->spacing;
        s.b.y = HEIGHTS[GRID.index];
        s.b.z = s.a.z;
        GRID.index = (GRID.cell.z + 1) * (s.map->width + 1);
        GRID.index += GRID.cell.x;
        s.c.x = s.a.x;
        s.c.y = HEIGHTS[GRID.index];
        s.c.z = s.a.z - s.map->spacing;
        ++GRID.index;
        s.d.x = s.b.x;
        s.d.y = HEIGHTS[GRID.index];
        s.d.z = s.c.z;
    }
#ifdef VISIT_ONCE
    cellHistory.lastX = GRID.cell.x;
    cellHistory.lastZ = GRID.cell.z;
#endif
} else {
    s.valid = 0;
}
