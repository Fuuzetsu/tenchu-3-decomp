#include "stage_traps.h"
#include "actor_events.h"
#include "linkage.h"

struct SpikeRow {
    Vec4 vectors[5]; // Four origins followed by the direction
    float range[4], floorY[4];
};

struct ShortSpikeRow {
    Vec4 vectors[4]; // Three origins followed by the direction
    float range[4], floorY[4];
};

DATA_SECTION SpikeRow verticalRow = {
    {{2430, -1050, -1020, 1}, {2490, -1050, -1020, 1}, {2550, -1050, -1020, 1},
     {2610, -1050, -1020, 1}, {0, 1, 0, 0}},
    {150, 150, 150, 150}, {-640, -640, -640, -640}
};

DATA_SECTION ShortSpikeRow shortRow = {
    {{860, -275, -1825, 1}, {860, -275, -1875, 1}, {860, -275, -1925, 1}, {1, 0, 0, 0}},
    {200, 200, 200, 200}, {-152, -152, -152, -152}
};

DATA_SECTION SpikeRow firstRow = {
    {{1210, -3140, -4736, 1}, {1310, -3140, -4736, 1}, {1410, -3140, -4736, 1},
     {1510, -3140, -4736, 1}, {0, 0, 1, 0}},
    {220, 220, 220, 220}, {-2652, -2652, -2652, -2652}
};

DATA_SECTION SpikeRow secondRow = {
    {{1160, -3365, -4165, 1}, {1260, -3365, -4165, 1}, {1360, -3365, -4165, 1},
     {1460, -3365, -4165, 1}, {0, 0, -1, 0}},
    {220, 220, 220, 220}, {-2652, -2652, -2652, -2652}
};

DATA_SECTION SpikeRow thirdRow = {
    {{1210, -2850, -4165, 1}, {1310, -2850, -4165, 1}, {1410, -2850, -4165, 1},
     {1510, -2850, -4165, 1}, {0, 0, -1, 0}},
    {220, 220, 220, 220}, {-2652, -2652, -2652, -2652}
};

#define ROW_FUNCTION extendSpikeRow
#define ROW verticalRow
#define COUNT 4
#define VERTICAL_ROW
#define TRIGGER INSIDE(2400, 2600, -1120, -920, -950, -600)
#define RESET_DELAY 120
#include "spike_row.inl"
#undef VERTICAL_ROW

#define ROW_FUNCTION extendShortRow
#define ROW shortRow
#define COUNT 3
#define TRIGGER INSIDE(1000, 1250, -1900, -1750, -400, 0)
#define RESET_DELAY 120
#include "spike_row.inl"

// Three rows share the side cannon's trigger box. Each has its own
// counter, and their start and reset delays run in opposite order.
#define SIDE_TRIGGER INSIDE(1000, 1650, -4600, -4250, -3300, -2600)
#define ROW_FUNCTION extendFirstRow
#define ROW firstRow
#define COUNT 4
#define TRIGGER SIDE_TRIGGER
#define RESET_DELAY 40
#include "spike_row.inl"

#define ROW_FUNCTION extendSecondRow
#define ROW secondRow
#define COUNT 4
#define TRIGGER SIDE_TRIGGER
#define RESET_DELAY 20
#define START_DELAY 20
#define SLOT 4
#define PHASE phaseB
#define TIMER timerB
#include "spike_row.inl"

#define ROW_FUNCTION extendThirdRow
#define ROW thirdRow
#define COUNT 4
#define TRIGGER SIDE_TRIGGER
#define RESET_DELAY 0
#define START_DELAY 40
#define SLOT 8
#define PHASE phaseC
#define TIMER timerC
#include "spike_row.inl"
