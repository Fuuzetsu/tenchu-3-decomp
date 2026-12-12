#include "stage_transition.h"
#include "linkage.h"

// The descriptor points at the mesh slot to replace. The SMP header
// supplies the draw slots, which can be different (stage 7).
DATA_SECTION AreaGeometry stage0Replacement0[1] = {
    {0, 54144, 3923968, 0},
};

DATA_SECTION AreaGeometry stage0Replacement1[1] = {
    {0, 3978112, 3532800, 1},
};

DATA_SECTION AreaGeometry stage0Replacement2[1] = {
    {0, 12934016, 1374208, 4},
};

DATA_SECTION AreaGeometry stage0Replacement3[1] = {
    {0, 7510912, 4329472, 2},
};

DATA_SECTION AreaReplacement stage0AreaChanges[4] = {
    {1, stage0Replacement0},
    {1, stage0Replacement1},
    {1, stage0Replacement2},
    {1, stage0Replacement3},
};

DATA_SECTION HeightReplacement stage0HeightSwap0[1] = {
    {1189888, 411648, 3},
};

DATA_SECTION HeightReplacement stage0HeightSwap1[1] = {
    {1601536, 294912, 3},
};

DATA_SECTION HeightReplacement stage0HeightSwap2[1] = {
    {1896448, 483328, 3},
};

DATA_SECTION HeightChange stage0HeightChanges[4] = {
    {1, stage0HeightSwap0},
    {1, stage0HeightSwap1},
    {1, stage0HeightSwap2},
    {1, stage0HeightSwap2},
};

DATA_SECTION AreaGeometry stage0AlternateReplacement0[1] = {
    {0, 11840384, 1093632, 14},
};

DATA_SECTION AreaReplacement stage0AlternateAreaChanges[1] = {
    {1, stage0AlternateReplacement0},
};

DATA_SECTION AreaGeometry stage1Replacement0[1] = {
    {0, 5522224, 2652160, 14},
};

DATA_SECTION AreaReplacement stage1AreaChanges[1] = {
    {1, stage1Replacement0},
};

DATA_SECTION AreaGeometry stage2Replacement0[3] = {
    {0, 4179344, 1398784, 11},
    {1, 9352592, 288768, 12},
    {2, 11931024, 344064, 13},
};

DATA_SECTION AreaGeometry stage2Replacement1[4] = {
    {0, 1662352, 1468416, 4},
    {1, 7028112, 1470464, 5},
    {2, 10444176, 1486848, 6},
    {3, 13753744, 1476608, 8},
};

DATA_SECTION AreaGeometry stage2Replacement2[4] = {
    {0, 165264, 1497088, 0},
    {1, 5578128, 1449984, 1},
    {2, 9641360, 802816, 2},
    {3, 12275088, 1478656, 3},
};

DATA_SECTION AreaReplacement stage2AreaChanges[3] = {
    {3, stage2Replacement0},
    {4, stage2Replacement1},
    {4, stage2Replacement2},
};

DATA_SECTION AreaGeometry stage3Replacement0[4] = {
    {0, 7635248, 1136640, 7},
    {1, 8771888, 1728512, 8},
    {2, 10500400, 1316864, 9},
    {3, 11817264, 815104, 10},
};

DATA_SECTION AreaGeometry stage3Replacement1[3] = {
    {0, 3338544, 716800, 4},
    {1, 4536624, 3098624, 6},
    {2, 4055344, 481280, 5},
};

DATA_SECTION AreaGeometry stage3Replacement2[3] = {
    {0, 3338544, 716800, 4},
    {1, 100656, 2887680, 0},
    {2, 2988336, 350208, 1},
};

DATA_SECTION AreaReplacement stage3AreaChanges[3] = {
    {4, stage3Replacement0},
    {3, stage3Replacement1},
    {3, stage3Replacement2},
};

DATA_SECTION AreaGeometry stage5Replacement0[1] = {
    {1, 8889024, 1568768, 0},
};

DATA_SECTION AreaReplacement stage5AreaChanges[1] = {
    {1, stage5Replacement0},
};

DATA_SECTION AreaGeometry stage6Replacement0[1] = {
    {0, 7076912, 2367488, 10},
};

DATA_SECTION AreaGeometry stage6Replacement2[4] = {
    {0, 3638320, 3438592, 8},
    {2, 14363696, 2260992, 7},
    {3, 16624688, 323584, 4},
    {4, 16948272, 753664, 10},
};

DATA_SECTION AreaReplacement stage6AreaChanges[4] = {
    {1, stage6Replacement0},
    {1, stage6Replacement0},
    {4, stage6Replacement2},
    {4, stage6Replacement2},
};

DATA_SECTION AreaGeometry stage7Replacement0[1] = {
    {0, 43776, 1421312, 11},
};

DATA_SECTION AreaGeometry stage7Replacement1[1] = {
    {0, 14361344, 1505280, 0},
};

DATA_SECTION AreaReplacement stage7AreaChanges[2] = {
    {1, stage7Replacement0},
    {1, stage7Replacement1},
};

DATA_SECTION AreaGeometry stage8Replacement0[1] = {
    {1, 8915872, 724992, 8},
};

DATA_SECTION AreaReplacement stage8AreaChanges[1] = {
    {1, stage8Replacement0},
};

DATA_SECTION AreaGeometry stage9Replacement0[1] = {
    {0, 6128512, 1677312, 8},
};

DATA_SECTION AreaReplacement stage9AreaChanges[1] = {
    {1, stage9Replacement0},
};

DATA_SECTION AreaGeometry stage17Replacement0[1] = {
    {0, 5646880, 1953792, 3},
};

DATA_SECTION AreaReplacement stage17AreaChanges[1] = {
    {1, stage17Replacement0},
};

DATA_SECTION AreaGeometry stage29Replacement0[1] = {
    {0, 54144, 3923968, 0},
};

DATA_SECTION AreaGeometry stage29Replacement1[1] = {
    {0, 3978112, 3532800, 1},
};

DATA_SECTION AreaReplacement stage29AreaChanges[2] = {
    {1, stage29Replacement0},
    {1, stage29Replacement1},
};

DATA_SECTION Vec4 stage0Arrivals[8] = {
    {2552.5928f, -1435.2217f, -5433.9927f, 3.1415927f},
    {3233.3027f, -1457.9448f, -6343.0063f, 0},
    {8700, -1507.012f, -700, 4.712389f},
    {8100, -1800, -700.00635f, 1.5707964f},
    {9266, -902, -3561, 1.5707964f},
    {10357, -1000, -3236, 0},
    {10326, -1009.6f, -2866, 3.1415927f},
    {9556, -902, -2800, 4.712389f},
};

DATA_SECTION Vec4 stage2Arrivals[3] = {
    {1435, -110, -1299, 1.160445f},
    {3477, -110, -2896, 1.527337f},
    {5606, -110, -352, 1.28215f},
};

DATA_SECTION Vec4 stage9Arrivals[1] = {
    {1510, -1000, -2748, -3.055151f},
};

DATA_SECTION Vec4 stage17Arrivals[1] = {
    {12105, 0, -1866, -3.043354f},
};
