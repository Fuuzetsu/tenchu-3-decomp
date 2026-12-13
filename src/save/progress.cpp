#include "save.h"
#include "linkage.h"

DATA_SECTION SaveBuffer gameSave = {};
DATA_SECTION GameProgress progress = {};
DATA_SECTION GameProgress retryProgress = {};

#define DEFAULT_CONTROLS {0, 1, 2, 3, 4, 5, 6, 7, -1, -1, -1, -1, -1, -1, -1, -1}
#define EMPTY_ITEM {-1, 0}
#define EIGHT_EMPTY_ITEMS EMPTY_ITEM, EMPTY_ITEM, EMPTY_ITEM, EMPTY_ITEM, \
                          EMPTY_ITEM, EMPTY_ITEM, EMPTY_ITEM, EMPTY_ITEM
#define INITIAL_RECORD(rank, flag) {0, {rank, -1, -1}, 0, 359994, flag, 0, 0}
#define LOCKED INITIAL_RECORD(-1, 0)
#define FIRST INITIAL_RECORD(0, 0)
#define INITIAL_MISSIONS {FIRST, LOCKED, LOCKED, LOCKED, LOCKED, LOCKED, LOCKED, \
                          LOCKED, LOCKED, LOCKED, LOCKED, LOCKED, LOCKED, {}}
#define EXTRA_RECORD(rank) {0, {rank, -1, -1}, 0, 359994, -1, -1, 0}

DATA_SECTION SaveData newGame = {
    10, 1, 100, 100, 0,
    {DEFAULT_CONTROLS, DEFAULT_CONTROLS, DEFAULT_CONTROLS, DEFAULT_CONTROLS},
    {1, 1, 1, 1}, {1, 1, 1, 1},
    0, 1, {},
    {
        {}, 3,
        {
            // Rikimaru and Ayame each start with six item types.
            {{{0, 1}, {3, 2}, {5, 5}, {8, 5}, {13, 6}, {2, 1}, EMPTY_ITEM, EMPTY_ITEM,
              EIGHT_EMPTY_ITEMS, EIGHT_EMPTY_ITEMS, EIGHT_EMPTY_ITEMS}, 0},
            {{{0, 1}, {3, 2}, {5, 5}, {8, 5}, {13, 6}, {30, 1}, EMPTY_ITEM, EMPTY_ITEM,
              EIGHT_EMPTY_ITEMS, EIGHT_EMPTY_ITEMS, EIGHT_EMPTY_ITEMS}, 0},
            // Tesshu can buy supplies before the mission.
            {{{0, 1}, {3, 2}, {4, 0}, {6, 5}, {7, 0}, {9, 2}, {11, 3}, {14, 0},
              EIGHT_EMPTY_ITEMS, EIGHT_EMPTY_ITEMS, EIGHT_EMPTY_ITEMS}, 1000},
        },
        {
            INITIAL_MISSIONS,
            INITIAL_MISSIONS,
            {INITIAL_RECORD(0, 1), INITIAL_RECORD(-1, 1), INITIAL_RECORD(-1, 1),
             INITIAL_RECORD(-1, 1), INITIAL_RECORD(-1, 1), INITIAL_RECORD(-1, 1),
             INITIAL_RECORD(-1, 1), INITIAL_RECORD(-1, 1),
             LOCKED, LOCKED, LOCKED, LOCKED, LOCKED, {}},
        },
        {EXTRA_RECORD(0), EXTRA_RECORD(-1), EXTRA_RECORD(-1), EXTRA_RECORD(-1),
         EXTRA_RECORD(-1), EXTRA_RECORD(-1)},
    },
    0
};

void resetSaveData()
{
    gameSave.data = newGame;
    progress = gameSave.data.progress;
}

void restoreProgress()
{
    progress = gameSave.data.progress;
}

void restoreRetryInventory()
{
    int player, i;
    for (player = 0; player < 3; ++player) {
        for (i = 0; i < 32; ++i) {
            progress.inventory[player].items[i].id = retryProgress.inventory[player].items[i].id;
            progress.inventory[player].items[i].count = retryProgress.inventory[player].items[i].count;
        }
        progress.inventory[player].funds = retryProgress.inventory[player].funds;
    }
}
