#include "linkage.h"
#include "mission_event.h"

// Scene bank IDs follow the clip order. The two alternatives for
// stages 8 and 9 use separate lists.
DATA_SECTION signed char cutRikimaru0[] = {1, 2};
DATA_SECTION signed char cutRikimaru1[] = {1, 2, 3};
DATA_SECTION signed char cutRikimaru2[] = {1, 1, 2};
DATA_SECTION signed char cutRikimaru3[] = {1, 2, 3, 4};
DATA_SECTION signed char cutRikimaru4[] = {1, 2, 3};
DATA_SECTION signed char cutRikimaru5[] = {1, 1, 2};
DATA_SECTION signed char cutRikimaru6[] = {1, 2, 3};
DATA_SECTION signed char cutRikimaru7[] = {1, 2};
DATA_SECTION signed char cutRikimaru16[] = {0, 1, 2, 3, 0};
DATA_SECTION signed char cutRikimaru17[] = {1, 2};
DATA_SECTION signed char cutRikimaru26[] = {0, 1};
DATA_SECTION signed char cutRikimaruRoute8A[] = {1, 3};
DATA_SECTION signed char cutRikimaruRoute8B[] = {2, 3};
DATA_SECTION signed char cutRikimaruRoute9A[] = {0, 1, 2, 3, 5};
DATA_SECTION signed char cutRikimaruRoute9B[] = {0, 1, 2, 4, 6};
DATA_SECTION signed char cutRikimaru29[] = {1, 2, 3};
DATA_SECTION signed char cutRikimaru30[] = {1};
DATA_SECTION signed char cutAyame0[] = {1, 2, 3, 4};
DATA_SECTION signed char cutAyame1[] = {1, 2};
DATA_SECTION signed char cutAyame2[] = {1, 1};
DATA_SECTION signed char cutAyame3[] = {1, 2, 3, 4};
DATA_SECTION signed char cutAyame4[] = {5, 1, 2, 3};
DATA_SECTION signed char cutAyame5[] = {1, 1};
DATA_SECTION signed char cutAyame6[] = {1, 2};
DATA_SECTION signed char cutAyame7[] = {1, 2, 3, 4};
DATA_SECTION signed char cutAyame17[] = {1};
DATA_SECTION signed char cutAyameRoute8A[] = {1, 2};
DATA_SECTION signed char cutAyameRoute8B[] = {1, 3};
DATA_SECTION signed char cutAyameRoute9A[] = {0, 1, 2, 2};
DATA_SECTION signed char cutAyameRoute9B[] = {0, 1, 3};
DATA_SECTION signed char cutAyame29[] = {1, 2, 3};
DATA_SECTION signed char cutAyame30[] = {1, 2};
DATA_SECTION signed char cutTesshu0[] = {1, 2, 3, 4, 4};
DATA_SECTION signed char cutTesshu2[] = {1, 2};
DATA_SECTION signed char cutTesshu3[] = {1, 2};
DATA_SECTION signed char cutTesshu4[] = {1, 2};
DATA_SECTION signed char cutTesshu5[] = {1, 2};
DATA_SECTION signed char cutTesshu6[] = {1, 2};
DATA_SECTION signed char cutTesshu29[] = {1, 2};
DATA_SECTION signed char cutTesshu30[] = {1, 2};

// Stage bank variants to restore between clips. A negative entry
// requests the default bank.
DATA_SECTION signed char bankRikimaru0[] = {0, 0, -1};
DATA_SECTION signed char bankRikimaru1[] = {0, 1, -1};
DATA_SECTION signed char bankRikimaru2[] = {0, 1, -1};
DATA_SECTION signed char bankRikimaru3[] = {0, 0, 1, -1};
DATA_SECTION signed char bankRikimaru4[] = {1, 1, -1};
DATA_SECTION signed char bankRikimaru5[] = {0, 0, -1};
DATA_SECTION signed char bankRikimaru6[] = {1, 1, -1};
DATA_SECTION signed char bankRikimaru7[] = {0, -1};
DATA_SECTION signed char bankRikimaru8[] = {1, -1};
DATA_SECTION signed char bankRikimaru9[] = {1, 1, 1, 1, 1, -1};
DATA_SECTION signed char bankRikimaru16[] = {0, 0, 0, 0, -1};
DATA_SECTION signed char bankRikimaru17[] = {0, 0, -1};
DATA_SECTION signed char bankRikimaru26[] = {0, -1};
DATA_SECTION signed char bankAyame0[] = {1, 1, 2, -1};
DATA_SECTION signed char bankAyame1[] = {1, -1};
DATA_SECTION signed char bankAyame2[] = {1, -1};
DATA_SECTION signed char bankAyame3[] = {1, 0, -1};
DATA_SECTION signed char bankAyame4[] = {0, 0, 1, -1};
DATA_SECTION signed char bankAyame5[] = {0, -1};
DATA_SECTION signed char bankAyame6[] = {1, -1};
DATA_SECTION signed char bankAyame7[] = {0, 0, 0, -1};
DATA_SECTION signed char bankAyame8[] = {1, -1};
DATA_SECTION signed char bankAyame9[] = {1, 1, 1, 1, 1, -1};
DATA_SECTION signed char bankAyame26[] = {0, -1};
DATA_SECTION signed char bankTesshu0[] = {0, 1, 1, -1};
DATA_SECTION signed char bankTesshu2[] = {1, -1};
DATA_SECTION signed char bankTesshu3[] = {0, -1};
DATA_SECTION signed char bankTesshu4[] = {0, -1};
DATA_SECTION signed char bankTesshu5[] = {-1};
DATA_SECTION signed char bankTesshu6[] = {1, -1};

DATA_SECTION signed char *branchSceneSounds[4][2] = {
    {cutRikimaruRoute8A, cutAyameRoute8A},
    {cutRikimaruRoute9A, cutAyameRoute9A},
    {cutRikimaruRoute8B, cutAyameRoute8B},
    {cutRikimaruRoute9B, cutAyameRoute9B},
};

DATA_SECTION signed char *stageSceneSounds[31][3] = {
    {cutRikimaru0, cutAyame0, cutTesshu0},
    {cutRikimaru1, cutAyame1, cutRikimaru1},
    {cutRikimaru2, cutAyame2, cutTesshu2},
    {cutRikimaru3, cutAyame3, cutTesshu3},
    {cutRikimaru4, cutAyame4, cutTesshu4},
    {cutRikimaru5, cutAyame5, cutTesshu5},
    {cutRikimaru6, cutAyame6, cutTesshu6},
    {cutRikimaru7, cutAyame7, cutRikimaru7},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {cutRikimaru16, cutRikimaru16, cutRikimaru16},
    {cutRikimaru17, cutAyame17, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {cutRikimaru26, cutRikimaru26, cutRikimaru26},
    {0, 0, 0},
    {cutRikimaru16, cutRikimaru16, cutRikimaru16},
    {cutRikimaru29, cutAyame29, cutTesshu29},
    {cutRikimaru30, cutAyame30, cutTesshu30},
};

DATA_SECTION signed char *afterEventBanks[15][3] = {
    {bankRikimaru0, bankAyame0, bankTesshu0},
    {bankRikimaru1, bankAyame1, 0},
    {bankRikimaru2, bankAyame2, bankTesshu2},
    {bankRikimaru3, bankAyame3, bankTesshu3},
    {bankRikimaru4, bankAyame4, bankTesshu4},
    {bankRikimaru5, bankAyame5, bankTesshu5},
    {bankRikimaru6, bankAyame6, bankTesshu6},
    {bankRikimaru7, bankAyame7, 0},
    {bankRikimaru8, bankAyame8, 0},
    {bankRikimaru9, bankAyame9, 0},
    {bankRikimaru16, 0, 0},
    {bankRikimaru17, 0, 0},
    {bankRikimaru26, bankAyame26, 0},
    {0, 0, 0},
    {0, 0, 0},
};
