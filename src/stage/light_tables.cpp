#include "area_lights.h"
#include "linkage.h"

// There are up to four groups per area. Some unused indices are
// populated, so the count alone determines which groups participate.
extern LightPreset stage0SharedLights[41];

DATA_SECTION AreaLightGroup stage0LightGroups[] = {
    {37, stage0SharedLights + 4}
};

DATA_SECTION AreaLightSet stage0LightSets[] = {
    {1, {0, 255, 255, 255}}
};

DATA_SECTION AreaLightGroup stage16LightGroup = {37, stage0SharedLights + 4};

extern LightPreset stage1Group2[23];
extern LightPreset stage1Group1[3];
extern LightPreset stage1Group3[2];

DATA_SECTION AreaLightGroup stage1LightGroups[] = {
    {23, stage1Group2},
    {3, stage1Group1},
    {2, stage1Group3}
};

DATA_SECTION AreaLightSet stage1LightSets[] = {
    {2, {0, 1, 255, 255}},
    {1, {2, 255, 255, 255}}
};

extern LightPreset stage2Group2[9];
extern LightPreset stage2Group3[7];
extern LightPreset stage2Group4[5];
extern LightPreset stage2Group5[10];
extern LightPreset stage2Group6[13];
extern LightPreset stage2Group7[8];
extern LightPreset stage2Group8[6];
extern LightPreset stage2Group9[14];
extern LightPreset stage2Group10[7];
extern LightPreset stage2Group11[8];

DATA_SECTION AreaLightGroup stage2LightGroups[] = {
    {9, stage2Group2},
    {7, stage2Group3},
    {5, stage2Group4},
    {10, stage2Group5},
    {13, stage2Group6},
    {8, stage2Group7},
    {6, stage2Group8},
    {0, 0},
    {14, stage2Group9},
    {0, 0},
    {7, stage2Group10},
    {8, stage2Group11}
};

DATA_SECTION AreaLightSet stage2LightSets[] = {
    {0, {255, 255, 255, 255}},
    {2, {0, 1, 255, 255}},
    {3, {0, 1, 2, 255}},
    {3, {1, 2, 3, 255}},
    {2, {2, 3, 255, 255}},
    {2, {4, 5, 255, 255}},
    {2, {4, 5, 255, 255}},
    {1, {6, 255, 255, 255}},
    {2, {6, 8, 255, 255}},
    {2, {6, 8, 255, 255}},
    {0, {255, 255, 255, 255}},
    {3, {10, 6, 8, 255}},
    {1, {11, 255, 255, 255}},
    {2, {4, 3, 255, 255}},
    {2, {5, 6, 255, 255}},
    {2, {5, 6, 255, 255}},
    {1, {6, 255, 255, 255}},
    {2, {6, 8, 255, 255}},
    {2, {5, 8, 255, 255}},
    {2, {5, 8, 255, 255}},
    {3, {1, 2, 3, 255}},
    {2, {5, 8, 255, 255}},
    {2, {5, 8, 255, 255}},
    {2, {5, 8, 255, 255}}
};

extern LightPreset stage3Group1[22];
extern LightPreset stage3Group2[5];
extern LightPreset stage3Group3[4];
extern LightPreset stage3Group4[19];
extern LightPreset stage3Group5[3];
extern LightPreset stage3Group6[27];
extern LightPreset stage3Group7[13];
extern LightPreset stage3Group8[16];
extern LightPreset stage3Group9[9];
extern LightPreset stage3Group10[12];
extern LightPreset stage3Group11[10];
extern LightPreset stage3Group12[15];
extern LightPreset stage3Group13[6];

DATA_SECTION AreaLightGroup stage3LightGroups[] = {
    {22, stage3Group1},
    {0, 0},
    {5, stage3Group2},
    {4, stage3Group3},
    {19, stage3Group4},
    {3, stage3Group5},
    {27, stage3Group6},
    {0, 0},
    {13, stage3Group7},
    {16, stage3Group8},
    {9, stage3Group9},
    {12, stage3Group10},
    {10, stage3Group11},
    {15, stage3Group12},
    {6, stage3Group13}
};

DATA_SECTION AreaLightSet stage3LightSets[] = {
    {0, {0, 255, 255, 255}},
    {1, {8, 255, 255, 255}},
    {1, {8, 255, 255, 255}},
    {1, {8, 255, 255, 255}},
    {2, {8, 9, 255, 255}},
    {2, {8, 9, 255, 255}},
    {3, {8, 9, 10, 255}},
    {1, {9, 255, 255, 255}},
    {1, {9, 255, 255, 255}},
    {1, {10, 255, 255, 255}},
    {2, {13, 14, 255, 255}},
    {2, {10, 11, 255, 255}},
    {1, {11, 255, 255, 255}},
    {2, {11, 12, 255, 255}},
    {2, {11, 12, 255, 255}},
    {2, {11, 12, 255, 255}},
    {2, {11, 12, 255, 255}},
    {2, {12, 13, 255, 255}},
    {2, {12, 13, 255, 255}},
    {1, {13, 255, 255, 255}},
    {4, {0, 2, 3, 4}},
    {2, {0, 4, 255, 255}},
    {3, {4, 5, 6, 255}},
    {1, {4, 6, 255, 255}},
    {2, {5, 6, 255, 255}},
    {3, {0, 2, 3, 255}},
    {3, {0, 2, 3, 255}},
    {3, {4, 5, 6, 255}}
};

extern LightPreset stage4Group1[19];
extern LightPreset stage4Group2[36];
extern LightPreset stage4Group3[29];
extern LightPreset stage4Group4[26];
extern LightPreset stage4Group5[6];
extern LightPreset stage4Group6[19];

DATA_SECTION AreaLightGroup stage4LightGroups[] = {
    {19, stage4Group1},
    {36, stage4Group2},
    {29, stage4Group3},
    {26, stage4Group4},
    {6, stage4Group5},
    {19, stage4Group6}
};

DATA_SECTION AreaLightSet stage4LightSets[] = {
    {0, {255, 255, 255, 255}},
    {2, {0, 5, 255, 255}},
    {2, {0, 5, 255, 255}},
    {2, {0, 5, 255, 255}},
    {2, {5, 1, 255, 255}},
    {3, {5, 1, 2, 255}},
    {2, {5, 1, 255, 255}},
    {2, {1, 2, 255, 255}},
    {2, {1, 2, 255, 255}},
    {2, {1, 2, 255, 255}},
    {2, {2, 3, 255, 255}},
    {3, {2, 3, 4, 255}},
    {2, {3, 4, 255, 255}},
    {2, {1, 2, 255, 255}},
    {3, {5, 1, 2, 255}},
    {2, {1, 2, 255, 255}}
};

extern LightPreset stage5Group2[3];
extern LightPreset stage5SharedLights[45];
extern LightPreset stage5Group5[11];
extern LightPreset stage5Group6[6];
extern LightPreset stage5Group7[12];
extern LightPreset stage5Group8[8];
extern LightPreset stage5Group9[22];
extern LightPreset stage5Group10[32];
extern LightPreset stage5Group11[13];
extern LightPreset stage5Group12[22];

DATA_SECTION AreaLightGroup stage5LightGroups[] = {
    {3, stage5Group2},
    {30, stage5SharedLights},
    {16, stage5SharedLights + 29},
    {11, stage5Group5},
    {6, stage5Group6},
    {12, stage5Group7},
    {8, stage5Group8},
    {22, stage5Group9},
    {32, stage5Group10},
    {13, stage5Group11},
    {22, stage5Group12}
};

DATA_SECTION AreaLightSet stage5LightSets[] = {
    {2, {0, 1, 0, 0}},
    {2, {0, 1, 0, 0}},
    {2, {0, 1, 0, 0}},
    {2, {1, 2, 0, 0}},
    {1, {2, 0, 0, 0}},
    {2, {2, 3, 0, 0}},
    {2, {2, 3, 0, 0}},
    {2, {3, 4, 0, 0}},
    {2, {4, 5, 0, 0}},
    {2, {4, 5, 0, 0}},
    {2, {5, 6, 0, 0}},
    {3, {5, 6, 7, 0}},
    {2, {6, 7, 0, 0}},
    {2, {7, 8, 0, 0}},
    {3, {7, 8, 9, 0}},
    {2, {8, 9, 0, 0}},
    {2, {9, 10, 0, 0}},
    {2, {9, 10, 0, 0}}
};

extern LightPreset stage6Group1[2];
extern LightPreset stage6Group2[18];
extern LightPreset stage6Group3[5];
extern LightPreset stage6Group4[5];
extern LightPreset stage6Group5[24];
extern LightPreset stage6Group6[8];
extern LightPreset stage6Group7[3];
extern LightPreset stage6Group8[23];
extern LightPreset stage6Group9[15];

DATA_SECTION AreaLightGroup stage6LightGroups[] = {
    {2, stage6Group1},
    {18, stage6Group2},
    {5, stage6Group3},
    {5, stage6Group4},
    {0, 0},
    {0, 0},
    {24, stage6Group5},
    {8, stage6Group6},
    {3, stage6Group7},
    {23, stage6Group8},
    {15, stage6Group9}
};

DATA_SECTION AreaLightSet stage6LightSets[] = {
    {1, {0, 255, 255, 255}},
    {1, {0, 255, 255, 255}},
    {1, {1, 255, 255, 255}},
    {3, {1, 2, 10, 255}},
    {2, {1, 3, 255, 255}},
    {1, {6, 255, 255, 255}},
    {1, {6, 255, 255, 255}},
    {1, {6, 255, 255, 255}},
    {2, {6, 7, 255, 255}},
    {2, {6, 7, 255, 255}},
    {1, {7, 255, 255, 255}},
    {2, {7, 8, 255, 255}},
    {2, {2, 10, 255, 255}},
    {2, {3, 10, 255, 255}},
    {1, {6, 255, 255, 255}},
    {2, {3, 1, 255, 255}},
    {2, {7, 8, 0, 0}},
    {1, {9, 0, 0, 0}},
    {1, {3, 0, 0, 0}},
    {1, {3, 0, 0, 0}},
    {2, {7, 8, 0, 0}}
};

extern LightPreset stage7Group1[15];
extern LightPreset stage7Group2[12];
extern LightPreset stage7Group3[14];
extern LightPreset stage7Group4[5];
extern LightPreset stage7Group5[6];
extern LightPreset stage7Group6[20];
extern LightPreset stage7Group7[25];
extern LightPreset stage7Group8[16];
extern LightPreset stage7Group9[21];
extern LightPreset stage7Group10[14];
extern LightPreset stage7Group11[24];
extern LightPreset stage7Group12[22];
extern LightPreset stage7Group13[10];
extern LightPreset stage7Group14[12];

DATA_SECTION AreaLightGroup stage7LightGroups[] = {
    {15, stage7Group1},
    {12, stage7Group2},
    {14, stage7Group3},
    {5, stage7Group4},
    {6, stage7Group5},
    {20, stage7Group6},
    {25, stage7Group7},
    {16, stage7Group8},
    {21, stage7Group9},
    {14, stage7Group10},
    {24, stage7Group11},
    {22, stage7Group12},
    {10, stage7Group13},
    {12, stage7Group14}
};

DATA_SECTION AreaLightSet stage7LightSets[] = {
    {0, {255, 255, 255, 255}},
    {3, {1, 2, 0, 255}},
    {3, {1, 2, 3, 255}},
    {3, {2, 3, 4, 255}},
    {3, {3, 4, 5, 255}},
    {2, {4, 5, 255, 255}},
    {3, {5, 6, 12, 255}},
    {3, {6, 7, 8, 255}},
    {3, {7, 8, 9, 255}},
    {3, {8, 9, 10, 255}},
    {3, {9, 10, 13, 255}},
    {2, {11, 13, 255, 255}},
    {2, {0, 1, 255, 255}},
    {2, {6, 7, 255, 255}},
    {1, {8, 255, 255, 255}},
    {2, {12, 6, 255, 255}},
    {3, {10, 13, 11, 255}},
    {3, {12, 5, 4, 255}},
    {2, {9, 10, 255, 255}},
    {3, {4, 5, 12, 255}},
    {3, {7, 8, 9, 255}},
    {3, {1, 2, 3, 255}}
};

extern LightPreset stage8Group1[11];
extern LightPreset stage8Group2[3];
extern LightPreset stage8Group3[10];
extern LightPreset stage8Group4[6];
extern LightPreset stage8Group5[10];
extern LightPreset stage8Group6[4];
extern LightPreset stage8Group7[7];
extern LightPreset stage8Group8[4];
extern LightPreset stage8Group9[8];

DATA_SECTION AreaLightGroup stage8LightGroups[] = {
    {11, stage8Group1},
    {3, stage8Group2},
    {10, stage8Group3},
    {6, stage8Group4},
    {10, stage8Group5},
    {4, stage8Group6},
    {7, stage8Group7},
    {4, stage8Group8},
    {8, stage8Group9}
};

DATA_SECTION AreaLightSet stage8LightSets[] = {
    {0, {255, 255, 255, 255}},
    {2, {0, 1, 255, 255}},
    {3, {1, 2, 3, 255}},
    {3, {3, 4, 5, 255}},
    {3, {4, 5, 6, 255}},
    {3, {5, 6, 7, 255}},
    {2, {6, 7, 255, 255}},
    {1, {8, 0, 0, 255}},
    {3, {0, 1, 2, 255}},
    {3, {2, 3, 4, 255}},
    {3, {1, 2, 3, 255}},
    {3, {1, 2, 3, 255}}
};

extern LightPreset stage9Group1[11];
extern LightPreset stage9Group2[4];
extern LightPreset stage9Group3[10];
extern LightPreset stage9Group4[5];
extern LightPreset stage9Group5[8];
extern LightPreset stage9Group6[2];
extern LightPreset stage9Group7[6];
extern LightPreset stage9Group8[6];
extern LightPreset stage9Group9[8];

DATA_SECTION AreaLightGroup stage9LightGroups[] = {
    {11, stage9Group1},
    {4, stage9Group2},
    {10, stage9Group3},
    {5, stage9Group4},
    {8, stage9Group5},
    {2, stage9Group6},
    {6, stage9Group7},
    {6, stage9Group8},
    {8, stage9Group9}
};

DATA_SECTION AreaLightSet stage9LightSets[] = {
    {0, {255, 255, 255, 255}},
    {3, {0, 1, 2, 255}},
    {4, {0, 1, 3, 4}},
    {3, {0, 2, 5, 255}},
    {3, {1, 3, 4, 255}},
    {4, {3, 4, 5, 6}},
    {3, {2, 4, 5, 255}},
    {3, {4, 6, 7, 255}},
    {2, {6, 7, 255, 255}},
    {1, {8, 255, 255, 255}}
};

extern LightPreset stage17Group1[12];
extern LightPreset stage17Group2[22];
extern LightPreset stage17Group3[9];
extern LightPreset stage17Group4[22];

DATA_SECTION AreaLightGroup stage17LightGroups[] = {
    {12, stage17Group1},
    {21, stage17Group2},
    {9, stage17Group3},
    {21, stage17Group4}
};

DATA_SECTION AreaLightSet stage17LightSets[] = {
    {3, {0, 1, 2, 255}},
    {1, {3, 255, 255, 255}}
};

extern LightPreset stage29Group1[40];
extern LightPreset stage29Group2[33];

DATA_SECTION AreaLightGroup stage29LightGroups[] = {
    {40, stage29Group1},
    {33, stage29Group2}
};

DATA_SECTION AreaLightSet stage29LightSets[] = {
    {1, {0, 255, 255, 255}},
    {1, {1, 255, 255, 255}}
};

extern LightPreset stage30Group1[13];
extern LightPreset stage30Group2[23];
extern LightPreset stage30Group3[3];

DATA_SECTION AreaLightGroup stage30LightGroups[] = {
    {13, stage30Group1},
    {23, stage30Group2},
    {3, stage30Group3}
};

DATA_SECTION AreaLightSet stage30LightSets[] = {
    {2, {0, 1, 255, 255}},
    {2, {1, 2, 255, 255}},
    {3, {0, 1, 2, 255}}
};
