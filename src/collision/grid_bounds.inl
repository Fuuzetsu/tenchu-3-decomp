// Only Y is needed to reject a cell before projecting onto a face.
if (s.b.y > s.a.y) {
    GRID.low.y = s.a.y;
    s.high.y = s.b.y;
} else {
    GRID.low.y = s.b.y;
    s.high.y = s.a.y;
}
if (GRID.low.y > s.c.y)
    GRID.low.y = s.c.y;
if (GRID.low.y > s.d.y)
    GRID.low.y = s.d.y;
if (s.c.y > s.high.y)
    s.high.y = s.c.y;
if (s.d.y > s.high.y)
    s.high.y = s.d.y;
