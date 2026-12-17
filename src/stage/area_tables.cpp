#include "area_loading.h"
#include "stage_maps.h"
#include "linkage.h"

// Each layout selects a starting run of geometry descriptors and
// a slot list. A slot with flag 0x10 stays empty at startup.
DATA_SECTION AreaGeometry stage0Geometry[] = {
    {0, 54144, 3923968, 0},
    {0, 3978112, 3532800, 1},
    {0, 7510912, 4329472, 2},
    {0, 12934016, 1374208, 4},
};

DATA_SECTION AreaSlotSpec stage0Slots0[] = {
    {0, 4329472, 0x2},
};

DATA_SECTION StageAreaLayout stage0Layouts[] = {
    {1, 0, stage0Geometry, stage0Slots0},
    {1, 0, stage0Geometry, stage0Slots0},
    {1, 2, stage0Geometry, stage0Slots0},
};

DATA_SECTION AreaGeometry stage1Geometry[] = {
    {0, 187184, 1675264, 0},
    {1, 10292016, 1400832, 1},
    {2, 15504176, 1890304, 2},
    {3, 18740016, 647168, 5},
    {4, 19387184, 737280, 7},
    {5, 0, 0, 6},
    {6, 0, 0, 6},
    {4, 19387184, 737280, 7},
    {2, 14070576, 1433600, 8},
    {1, 8174384, 2117632, 9},
    {0, 1862448, 1828864, 10},
    {1, 11692848, 2377728, 11},
    {2, 17394480, 1345536, 12},
    {0, 3691312, 1830912, 13},
    {0, 5522224, 2652160, 14},
    {0, 187184, 1675264, 0},
    {1, 8174384, 2117632, 9},
    {2, 15504176, 1890304, 2},
    {3, 18740016, 647168, 5},
    {4, 19387184, 737280, 7},
};

DATA_SECTION AreaSlotSpec stage1Slots0[] = {
    {0, 6746112, 0x2},
    {1, 1830912, 0x4},
    {2, 4208640, 0x4},
    {3, 6098944, 0x4},
    {4, 737280, 0x1},
};

DATA_SECTION StageAreaLayout stage1Layouts[] = {
    {5, 0, stage1Geometry, stage1Slots0},
    {5, 15, stage1Geometry, stage1Slots0},
    {5, 0, stage1Geometry, stage1Slots0},
};

DATA_SECTION AreaDestination stage1Destinations[] = {
    {2, 8}, {1, 9}, {2, 2}, {0, 0}, {1, 1},
    {3, 5}, {0, 0}, {0, 0}, {0, 0}, {4, 7},
    {0, 10}, {1, 11}, {2, 12}, {0, 13}, {0, 14},
};

DATA_SECTION AreaGeometry stage2Geometry[] = {
    {0, 165264, 1497088, 0},
    {1, 5578128, 1449984, 1},
    {2, 9641360, 802816, 2},
    {3, 12275088, 1478656, 3},
    {0, 1662352, 1468416, 4},
    {1, 7028112, 1470464, 5},
    {2, 10444176, 1486848, 6},
    {0, 0, 0, 0},
    {3, 13753744, 1476608, 8},
    {0, 3130768, 1048576, 9},
    {1, 8498576, 854016, 10},
    {0, 1662352, 1468416, 4},
    {1, 5578128, 1449984, 1},
    {2, 9641360, 802816, 2},
    {3, 12275088, 1478656, 3},
    {0, 4179344, 1398784, 11},
    {1, 9352592, 288768, 12},
    {2, 11931024, 344064, 13},
};

DATA_SECTION AreaSlotSpec stage2Slots0[] = {
    {0, 5933056, 0x2},
    {1, 1497088, 0x4},
    {2, 2967552, 0x4},
    {3, 4454400, 0x4},
};

DATA_SECTION StageAreaLayout stage2Layouts[] = {
    {4, 0, stage2Geometry, stage2Slots0},
    {4, 0, stage2Geometry, stage2Slots0},
    {4, 11, stage2Geometry, stage2Slots0},
};

DATA_SECTION AreaDestination stage2Destinations[] = {
    {0, 0}, {1, 1}, {2, 2}, {3, 3}, {0, 4},
    {1, 5}, {2, 6}, {0, 0}, {3, 8}, {0, 9},
    {1, 10}, {0, 11}, {1, 12}, {2, 13},
};

DATA_SECTION AreaGeometry stage3Geometry[] = {
    {0, 7635248, 1136640, 7},
    {1, 100656, 2887680, 0},
    {2, 2988336, 350208, 1},
    {0, 3338544, 716800, 4},
    {1, 4536624, 3098624, 6},
    {2, 4055344, 481280, 5},
    {1, 8771888, 1728512, 8},
    {2, 10500400, 1316864, 9},
    {3, 11817264, 815104, 10},
    {1, 12632368, 1142784, 11},
    {2, 13775152, 1169408, 12},
    {3, 14944560, 1122304, 13},
    {1, 16066864, 1093632, 14},
    {0, 3338544, 716800, 4},
    {1, 100656, 2887680, 0},
    {2, 2988336, 350208, 1},
};

DATA_SECTION AreaSlotSpec stage3Slots0[] = {
    {0, 5304320, 0x2},
    {1, 1136640, 0x4},
    {2, 4235264, 0x4},
};

DATA_SECTION StageAreaLayout stage3Layouts[] = {
    {3, 0, stage3Geometry, stage3Slots0},
    {3, 13, stage3Geometry, stage3Slots0},
    {3, 13, stage3Geometry, stage3Slots0},
};

DATA_SECTION AreaDestination stage3Destinations[] = {
    {1, 0}, {2, 1}, {0, 0}, {0, 0}, {0, 4},
    {2, 5}, {1, 6}, {0, 7}, {1, 8}, {2, 9},
    {3, 10}, {1, 11}, {2, 12}, {3, 13}, {1, 14},
};

DATA_SECTION AreaGeometry stage4Geometry[] = {
    {2, 8036304, 2021376, 0},
    {0, 90064, 1798144, 1},
    {1, 6307792, 1728512, 2},
    {2, 10057680, 1923072, 3},
    {0, 0, 0, 0},
    {0, 1888208, 1331200, 5},
    {3, 13412304, 1474560, 6},
    {1, 4712400, 1595392, 7},
    {0, 3219408, 1492992, 8},
    {2, 11980752, 1431552, 9},
    {2, 10057680, 1923072, 3},
    {3, 13412304, 1474560, 6},
    {1, 4712400, 1595392, 7},
    {1, 4712400, 1595392, 7},
    {0, 90064, 1798144, 1},
    {1, 6307792, 1728512, 2},
    {2, 8036304, 2021376, 0},
    {2, 8036304, 2021376, 0},
};

DATA_SECTION AreaSlotSpec stage4Slots0[] = {
    {0, 6924288, 0x2},
    {1, 1798144, 0x4},
    {2, 3526656, 0x4},
    {3, 5449728, 0x14},
};

DATA_SECTION AreaSlotSpec stage4Slots2[] = {
    {0, 6924288, 0x2},
    {1, 1798144, 0x4},
    {2, 3526656, 0x14},
    {3, 5449728, 0x14},
};

DATA_SECTION StageAreaLayout stage4Layouts[] = {
    {4, 14, stage4Geometry, stage4Slots0},
    {4, 14, stage4Geometry, stage4Slots0},
    {4, 10, stage4Geometry, stage4Slots2},
};

DATA_SECTION AreaDestination stage4Destinations[] = {
    {2, 0}, {0, 1}, {1, 2}, {2, 3}, {0, 0},
    {0, 5}, {3, 6}, {1, 7}, {0, 8}, {2, 9},
};

DATA_SECTION AreaGeometry stage5Geometry[] = {
    {1, 8889024, 1568768, 0},
    {2, 13789888, 999424, 1},
    {0, 109248, 2402304, 2},
    {2, 14789312, 532480, 3},
    {1, 10457792, 1560576, 4},
    {3, 17369792, 491520, 5},
    {0, 2511552, 2768896, 6},
    {2, 15321792, 1179648, 7},
    {1, 12018368, 1771520, 8},
    {2, 16501440, 868352, 9},
    {0, 5280448, 3608576, 10},
    {0, 109248, 2402304, 2},
    {1, 8889024, 1568768, 0},
    {2, 13789888, 999424, 1},
    {3, 17369792, 491520, 5},
    {0, 5280448, 3608576, 10},
    {1, 0, 0, 99},
    {2, 16501440, 868352, 9},
    {3, 17369792, 491520, 5},
};

DATA_SECTION AreaSlotSpec stage5Slots0[] = {
    {0, 6211584, 0x12},
    {1, 2768896, 0x4},
    {2, 4540416, 0x4},
    {3, 5720064, 0x4},
};

DATA_SECTION AreaSlotSpec stage5Slots1[] = {
    {0, 6211584, 0x2},
    {1, 2768896, 0x14},
    {2, 4540416, 0x4},
    {3, 5720064, 0x4},
};

DATA_SECTION StageAreaLayout stage5Layouts[] = {
    {4, 11, stage5Geometry, stage5Slots0},
    {4, 15, stage5Geometry, stage5Slots1},
    {4, 15, stage5Geometry, stage5Slots1},
};

DATA_SECTION AreaDestination stage5Destinations[] = {
    {1, 0}, {2, 1}, {0, 2}, {2, 3}, {1, 4},
    {3, 5}, {0, 6}, {2, 7}, {1, 8}, {2, 9},
    {0, 10},
};

DATA_SECTION AreaGeometry stage6Geometry[] = {
    {0, 109616, 1746944, 0},
    {1, 9444400, 1939456, 1},
    {2, 12897328, 1466368, 2},
    {0, 1856560, 1781760, 5},
    {3, 16624688, 323584, 4},
    {0, 0, 0, 0},
    {1, 11383856, 1513472, 6},
    {2, 14363696, 2260992, 7},
    {0, 3638320, 3438592, 8},
    {0, 7076912, 2367488, 10},
    {4, 16948272, 753664, 10},
    {0, 7076912, 2367488, 10},
    {0, 109616, 1746944, 0},
    {1, 9444400, 1939456, 1},
    {2, 12897328, 1466368, 2},
    {3, 16624688, 323584, 4},
    {4, 16948272, 753664, 10},
};

DATA_SECTION AreaSlotSpec stage6Slots0[] = {
    {0, 7059456, 0x12},
    {1, 1781760, 0x4},
    {2, 3721216, 0x4},
    {3, 5982208, 0x4},
    {4, 6305792, 0x4},
};

DATA_SECTION AreaSlotSpec stage6Slots1[] = {
    {0, 7059456, 0x2},
    {1, 1781760, 0x4},
    {2, 3721216, 0x4},
    {3, 5982208, 0x4},
    {4, 6305792, 0x4},
};

DATA_SECTION AreaSlotSpec stage6Slots2[] = {
    {0, 7059456, 0x2},
    {1, 1781760, 0x14},
    {2, 3721216, 0x14},
    {3, 5982208, 0x14},
    {4, 6305792, 0x14},
};

DATA_SECTION StageAreaLayout stage6Layouts[] = {
    {5, 12, stage6Geometry, stage6Slots0},
    {5, 12, stage6Geometry, stage6Slots1},
    {5, 11, stage6Geometry, stage6Slots2},
};

DATA_SECTION AreaDestination stage6Destinations[] = {
    {0, 0}, {1, 1}, {2, 2}, {0, 5}, {3, 4},
    {0, 0}, {1, 6}, {2, 7}, {0, 8}, {0, 10},
    {4, 10},
};

DATA_SECTION AreaGeometry stage7Geometry[] = {
    {3, 14361344, 1505280, 0},
    {0, 1465088, 927744, 1},
    {1, 5196544, 784384, 2},
    {2, 8313600, 761856, 3},
    {3, 11588352, 1071104, 4},
    {0, 2392832, 1536000, 5},
    {2, 9075456, 1171456, 6},
    {3, 12659456, 886784, 7},
    {0, 3928832, 1267712, 8},
    {1, 5980928, 1251328, 9},
    {2, 10246912, 1341440, 10},
    {0, 43776, 1421312, 11},
    {1, 7232256, 1081344, 12},
    {3, 13546240, 815104, 13},
    {0, 43776, 1421312, 11},
    {1, 5980928, 1251328, 9},
    {2, 10246912, 1341440, 10},
    {3, 13546240, 815104, 13},
};

DATA_SECTION AreaSlotSpec stage7Slots0[] = {
    {0, 5634048, 0x2},
    {1, 1536000, 0x4},
    {2, 2787328, 0x4},
    {3, 4128768, 0x4},
};

DATA_SECTION StageAreaLayout stage7Layouts[] = {
    {4, 1, stage7Geometry, stage7Slots0},
    {4, 14, stage7Geometry, stage7Slots0},
    {4, 0, stage7Geometry, stage7Slots0},
};

DATA_SECTION AreaDestination stage7Destinations[] = {
    {3, 0}, {0, 1}, {1, 2}, {2, 3}, {3, 4},
    {0, 5}, {2, 6}, {3, 7}, {0, 8}, {1, 9},
    {2, 10}, {0, 11}, {1, 12}, {3, 13},
};

DATA_SECTION AreaGeometry stage8Geometry[] = {
    {0, 86944, 1345536, 0},
    {1, 1432480, 475136, 1},
    {2, 1907616, 2154496, 2},
    {0, 4062112, 1673216, 3},
    {1, 5735328, 978944, 5},
    {2, 6714272, 1388544, 6},
    {0, 8102816, 813056, 7},
    {1, 8915872, 724992, 8},
};

DATA_SECTION AreaSlotSpec stage8Slots0[] = {
    {0, 4806656, 0x2},
    {1, 1673216, 0x4},
    {2, 2652160, 0x4},
};

DATA_SECTION StageAreaLayout stage8Layouts[] = {
    {3, 0, stage8Geometry, stage8Slots0},
    {3, 0, stage8Geometry, stage8Slots0},
    {3, 0, stage8Geometry, stage8Slots0},
};

DATA_SECTION AreaDestination stage8Destinations[] = {
    {0, 0}, {1, 1}, {2, 2}, {0, 3}, {0, 0},
    {1, 5}, {2, 6}, {0, 7}, {1, 8},
};

// The request test accepts index 6, but there are only six records.
// The next address is stage9Layouts. Map 0 does not request index 6.
DATA_SECTION AreaGeometry stage9Geometry[] = {
    {0, 99200, 1904640, 0},
    {1, 2003840, 1284096, 3},
    {2, 3287936, 1165312, 6},
    {0, 4453248, 1675264, 7},
    {0, 6128512, 1677312, 8},
    {1, 7805824, 1978368, 10},
};

DATA_SECTION AreaSlotSpec stage9Slots0[] = {
    {0, 5867520, 0x2},
    {1, 1904640, 0x4},
    {2, 3883008, 0x4},
};

DATA_SECTION StageAreaLayout stage9Layouts[] = {
    {3, 0, stage9Geometry, stage9Slots0},
    {3, 0, stage9Geometry, stage9Slots0},
    {3, 0, stage9Geometry, stage9Slots0},
};

DATA_SECTION AreaDestination stage9Destinations[] = {
    {0, 0}, {1, 3}, {2, 6}, {0, 7}, {0, 8},
};

DATA_SECTION AreaGeometry stage10Geometry[] = {
    {0, 0, 1409024, 0},
};

DATA_SECTION AreaSlotSpec stage10Slots0[] = {
    {0, 1409024, 0x2},
};

DATA_SECTION StageAreaLayout stage10Layouts[] = {
    {1, 0, stage10Geometry, stage10Slots0},
    {1, 0, stage10Geometry, stage10Slots0},
    {1, 0, stage10Geometry, stage10Slots0},
};

DATA_SECTION AreaGeometry stage11Geometry[] = {
    {0, 0, 1204224, 0},
};

DATA_SECTION AreaSlotSpec stage11Slots0[] = {
    {0, 1409024, 0x2},
};

DATA_SECTION StageAreaLayout stage11Layouts[] = {
    {1, 0, stage11Geometry, stage11Slots0},
    {1, 0, stage11Geometry, stage11Slots0},
    {1, 0, stage11Geometry, stage11Slots0},
};

DATA_SECTION AreaGeometry stage12Geometry[] = {
    {0, 0, 1067008, 0},
};

DATA_SECTION AreaSlotSpec stage12Slots0[] = {
    {0, 1067008, 0x2},
};

DATA_SECTION StageAreaLayout stage12Layouts[] = {
    {1, 0, stage12Geometry, stage12Slots0},
    {1, 0, stage12Geometry, stage12Slots0},
    {1, 0, stage12Geometry, stage12Slots0},
};

DATA_SECTION AreaGeometry stage13Geometry[] = {
    {0, 0, 2183168, 0},
};

DATA_SECTION AreaSlotSpec stage13Slots0[] = {
    {0, 2183168, 0x2},
};

DATA_SECTION StageAreaLayout stage13Layouts[] = {
    {1, 0, stage13Geometry, stage13Slots0},
    {1, 0, stage13Geometry, stage13Slots0},
    {1, 0, stage13Geometry, stage13Slots0},
};

DATA_SECTION AreaGeometry stage14Geometry[] = {
    {0, 0, 2099200, 0},
};

DATA_SECTION AreaSlotSpec stage14Slots0[] = {
    {0, 2099200, 0x2},
};

DATA_SECTION StageAreaLayout stage14Layouts[] = {
    {1, 0, stage14Geometry, stage14Slots0},
    {1, 0, stage14Geometry, stage14Slots0},
    {1, 0, stage14Geometry, stage14Slots0},
};

DATA_SECTION AreaGeometry stage15Geometry[] = {
    {0, 0, 1607680, 0},
};

DATA_SECTION AreaSlotSpec stage15Slots0[] = {
    {0, 1607680, 0x2},
};

DATA_SECTION StageAreaLayout stage15Layouts[] = {
    {1, 0, stage15Geometry, stage15Slots0},
    {1, 0, stage15Geometry, stage15Slots0},
    {1, 0, stage15Geometry, stage15Slots0},
};

DATA_SECTION AreaGeometry stage16Geometry[] = {
    {0, 54144, 3899392, 2},
};

DATA_SECTION StageAreaLayout stage16Layouts[] = {
    {1, 0, stage16Geometry, stage0Slots0},
    {1, 0, stage16Geometry, stage0Slots0},
    {1, 0, stage16Geometry, stage0Slots0},
};

DATA_SECTION AreaGeometry stage17Geometry[] = {
    {0, 39456, 4540416, 0},
    {1, 4579872, 1067008, 2},
    {0, 5646880, 1953792, 3},
};

DATA_SECTION AreaSlotSpec stage17Slots0[] = {
    {0, 5607424, 0x2},
    {1, 4540416, 0x4},
};

DATA_SECTION StageAreaLayout stage17Layouts[] = {
    {2, 0, stage17Geometry, stage17Slots0},
    {2, 0, stage17Geometry, stage17Slots0},
    {2, 0, stage17Geometry, stage17Slots0},
};

DATA_SECTION AreaGeometry stage26Geometry[] = {
    {0, 15648, 1714176, 1},
    {1, 1729824, 4526080, 2},
    {2, 6255904, 1181696, 0},
};

DATA_SECTION AreaSlotSpec stage26Slots0[] = {
    {0, 6240256, 0x2},
    {1, 1714176, 0x4},
    {2, 1181696, 0x1},
};

DATA_SECTION StageAreaLayout stage26Layouts[] = {
    {3, 0, stage26Geometry, stage26Slots0},
    {3, 0, stage26Geometry, stage26Slots0},
    {3, 0, stage26Geometry, stage26Slots0},
};

DATA_SECTION AreaGeometry stage29Geometry[] = {
    {0, 54144, 3923968, 0},
    {0, 3978112, 3532800, 1},
};

DATA_SECTION AreaSlotSpec stage29Slots0[] = {
    {0, 7456768, 0x2},
};

DATA_SECTION StageAreaLayout stage29Layouts[] = {
    {1, 0, stage29Geometry, stage29Slots0},
    {1, 0, stage29Geometry, stage29Slots0},
    {1, 0, stage29Geometry, stage29Slots0},
};

DATA_SECTION AreaGeometry stage30Geometry[] = {
    {0, 54144, 3923968, 0},
    {0, 3978112, 3532800, 1},
    {0, 7510912, 4329472, 2},
    {0, 11840384, 1093632, 3},
};

// Each layout below requests only the first of these three slots.
DATA_SECTION AreaSlotSpec stage30Slots0[] = {
    {0, 7456768, 0x2},
    {1, 0x7df000, 0x4},
    {2, 0x4c9000, 0x4},
};

DATA_SECTION StageAreaLayout stage30Layouts[] = {
    {1, 0, stage30Geometry, stage30Slots0},
    {1, 0, stage30Geometry, stage30Slots0},
    {1, 0, stage30Geometry, stage30Slots0},
};

DATA_SECTION StageAreaLayout * stageAreaLayouts[] = {
    stage0Layouts, stage1Layouts, stage2Layouts, stage3Layouts,
    stage4Layouts, stage5Layouts, stage6Layouts, stage7Layouts,
    stage8Layouts, stage9Layouts, stage10Layouts, stage11Layouts,
    stage12Layouts, stage13Layouts, stage14Layouts, stage15Layouts,
    stage16Layouts, stage17Layouts, stage13Layouts, 0,
    stage10Layouts, stage11Layouts, stage12Layouts, stage13Layouts,
    stage14Layouts, stage15Layouts, stage26Layouts, 0,
    stage16Layouts, stage29Layouts, stage30Layouts,
};

DATA_SECTION AreaRange areaRanges[] = {
    {0, 0}, {0, 14}, {0, 10}, {0, 12}, {0, 9},
    {0, 10}, {0, 9}, {0, 13}, {0, 7}, {0, 6},
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0},
};

DATA_SECTION AreaBlock stage4ExtraArea[] = {
    {14886864, 489472},
};

DATA_SECTION ExtraAreaList extraAreaBlocks[] = {
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {1, stage4ExtraArea}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0},
};

DATA_SECTION const char * areaDirectories[] = {
    "stg_model\\ST00\\", "stg_model\\ST01\\", "stg_model\\ST02\\",
    "stg_model\\ST03\\", "stg_model\\ST04\\", "stg_model\\ST05\\",
    "stg_model\\ST06\\", "stg_model\\ST07\\", "stg_model\\ST08\\",
    "stg_model\\ST09\\", "stg_model\\ST10\\", "stg_model\\ST11\\",
    "stg_model\\ST12\\", "stg_model\\ST13\\", "stg_model\\ST14\\",
    "stg_model\\ST15\\", "stg_model\\\\", "stg_model\\ST17\\",
    "stg_model\\ST13\\", "stg_model\\\\", "stg_model\\ST10\\",
    "stg_model\\ST11\\", "stg_model\\ST12\\", "stg_model\\ST13\\",
    "stg_model\\ST14\\", "stg_model\\ST15\\", "stg_model\\ST26\\",
    "stg_model\\\\", "stg_model\\ST00\\", "stg_model\\ST29\\",
    "stg_model\\ST30\\",
};

// Three additional squared ranges follow the area range table.
DATA_SECTION float areaDistanceSquared[3] = {2890000.0f, 25000000.0f, 9000000.0f};
