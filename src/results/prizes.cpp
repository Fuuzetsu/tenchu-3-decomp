#include "prizes.h"
#include "linkage.h"

// In order, each row grants stock refills, three sets of random draws,
// fixed and random special items, then fixed and random master items.
DATA_SECTION signed char rankPrizes[5][8] = {
    {0, 3, 0, 0, 0, 0, 0, 0},
    {0, 3, 2, 0, 0, 0, 0, 0},
    {0, 3, 3, 2, 0, 0, 0, 0},
    {1, 4, 3, 3, 0, 1, 0, 4},
    {2, 4, 4, 4, 1, 0, 2, 0},
};

DATA_SECTION PrizeTable prizes = {{
    {
        {{5, {5, 3, 8, 13, 11}}, {4, {14, 12, 4, 7}}, {4, {30, 9, 10, 2}}},
        {{5, {5, 3, 8, 13, 11}}, {4, {14, 12, 4, 7}}, {4, {30, 9, 10, 2}}},
        {{2, {6, 3}}, {3, {11, 4, 7}}, {3, {14, 9, 2}}},
    },
    {22, 41},
    { // One row per mission, in Rikimaru, Ayame, Tesshu order.
        {23, 18, 27}, {18, 17, 1}, {20, 23, 58}, {59, 20, 59},
        {24, 58, 25}, {17, 59, 18}, {15, 15, 29}, {58, 21, 26},
        {21, 42, 0}, {42, 24, 0}, {44, 44, 0}, {43, 43, 0},
    },
}};

// Each column names the last required mission for that unlock bit.
// The two campaigns also share several special conditions.
DATA_SECTION signed char unlockMissions[2][20] = {
    {-1, -1, -1, 0, 0, 1, 2, 2, 6, 10, 9, 9, -1, 5, 11, 12, -1, -1, 7, -1},
    {-1, -1, -1, 0, 1, 2, 9, 9, 7, 10, 10, 8, -1, 8, 11, 12, -1, -1, 4, -1},
};
