#pragma once

struct RewardPool {
    short size, items[5];
};

extern signed char rankPrizes[5][8], unlockMissions[2][20];

// The carry check scans five groups of three items where reward allocation
// uses three groups of five items. Its last two groups overlap the special
// items and the beginning of the master table.
union PrizeTable {
    struct {
        RewardPool pools[3][3];
        short special[2];
        short master[12][3];
    } rewards;
    // The first six pools belong to Rikimaru and Ayame. The second
    // block begins with Tesshu's three and has room for the overread.
    RewardPool carry[2][6];
};

extern PrizeTable prizes;
