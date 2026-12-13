#include "linkage.h"
#include "loading.h"

// Each route pans between two locations over 300 units of script time.
// Stage 255 suppresses the origin label and trail.
#define ROUTE(from, x0, y0, x1, y1) { \
    {RouteCommand::SetOrigin, from, x0, y0, 0}, \
    {RouteCommand::Travel, 0, x1, y1, 300}, \
    {RouteCommand::End, 0, 0, 0, 0} \
}

DATA_SECTION RouteCommand loadingRoutesData[30][3] = {
    // Rikimaru
    ROUTE(255, 644, 260, 644, 260), // to stage 3
    ROUTE(3, 644, 260, 816, 346), // to stage 2
    ROUTE(2, 816, 346, 306, 392), // to stage 4
    ROUTE(30, 832, 208, 512, 382), // to stage 0
    ROUTE(0, 512, 382, 486, 156), // to stage 7
    ROUTE(7, 486, 156, 336, 228), // to stage 5
    ROUTE(29, 419.2f, 284.80002f, 230, 284), // to stage 1
    ROUTE(1, 230, 284, 172, 356), // to stage 6
    ROUTE(6, 172, 356, 556, 518), // to stage 8
    ROUTE(255, 556, 518, 556, 518), // to stage 9
    // Ayame
    ROUTE(255, 230, 284, 230, 284), // to stage 1
    ROUTE(1, 230, 284, 644, 260), // to stage 3
    ROUTE(3, 644, 260, 816, 346), // to stage 2
    ROUTE(2, 816, 346, 336, 228), // to stage 5
    ROUTE(30, 832, 208, 512, 382), // to stage 0
    ROUTE(0, 512, 382, 486, 156), // to stage 7
    ROUTE(7, 486, 156, 172, 356), // to stage 6
    ROUTE(6, 172, 356, 306, 392), // to stage 4
    ROUTE(4, 306, 392, 556, 518), // to stage 8
    ROUTE(255, 556, 518, 556, 518), // to stage 9
    // Tesshu
    ROUTE(255, 644, 260, 644, 260), // to stage 3
    ROUTE(3, 644, 260, 816, 346), // to stage 2
    ROUTE(30, 832, 208, 172, 356), // to stage 6
    ROUTE(6, 172, 356, 306, 392), // to stage 4
    ROUTE(4, 306, 392, 336, 228), // to stage 5
    ROUTE(5, 336, 228, 512, 382), // to stage 0
    ROUTE(0, 512, 382, 486, 156), // to stage 7
    ROUTE(7, 230, 284, 230, 284), // to stage 1
    ROUTE(1, 556, 518, 556, 518), // to stage 8
    ROUTE(255, 556, 518, 556, 518), // to stage 9
};

DATA_SECTION RouteCommand *loadingRoutes[3][10] = {
    {
        loadingRoutesData[3], loadingRoutesData[6], loadingRoutesData[1], loadingRoutesData[0],
        loadingRoutesData[2], loadingRoutesData[5], loadingRoutesData[7], loadingRoutesData[4],
        loadingRoutesData[8], loadingRoutesData[9],
    },
    {
        loadingRoutesData[14], loadingRoutesData[10], loadingRoutesData[12], loadingRoutesData[11],
        loadingRoutesData[17], loadingRoutesData[13], loadingRoutesData[16], loadingRoutesData[15],
        loadingRoutesData[18], loadingRoutesData[19],
    },
    {
        loadingRoutesData[25], loadingRoutesData[27], loadingRoutesData[21], loadingRoutesData[20],
        loadingRoutesData[23], loadingRoutesData[24], loadingRoutesData[22], loadingRoutesData[26],
        loadingRoutesData[28], loadingRoutesData[29],
    },
};

DATA_SECTION RouteCommand extraRoutesData[6][3] = {
    // Rikimaru
    ROUTE(5, 336, 228, 419.2f, 284.80002f), // to stage 29
    ROUTE(4, 306, 392, 832, 208), // to stage 30
    // Ayame
    ROUTE(5, 336, 228, 419.2f, 284.80002f), // to stage 29
    ROUTE(29, 419.2f, 284.80002f, 832, 208), // to stage 30
    // Tesshu
    ROUTE(2, 816, 346, 419.2f, 284.80002f), // to stage 29
    ROUTE(29, 419.2f, 284.80002f, 832, 208), // to stage 30
};

DATA_SECTION RouteCommand *extraRoutes[3][2] = {
    {
        extraRoutesData[0], extraRoutesData[1],
    },
    {
        extraRoutesData[2], extraRoutesData[3],
    },
    {
        extraRoutesData[4], extraRoutesData[5],
    },
};
