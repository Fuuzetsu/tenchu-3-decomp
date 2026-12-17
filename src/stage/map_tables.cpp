#include "stage_maps.h"
#include "linkage.h"

// Layout 2 selects a second set of four entries. The fourth
// allocation in layout 0 also fits that larger alternate map.
DATA_SECTION HeightBlock stage0HeightBlocks[8] = {
    {0, 411648, 411648},
    {411648, 294912, 294912},
    {706560, 483328, 483328},
    {1189888, 411648, 483328},
    {0, 411648, 411648},
    {411648, 294912, 294912},
    {706560, 483328, 483328},
    {1896448, 483328, 483328},
};

DATA_SECTION AreaBlock stage0AreaBlocks[3] = {
    {0, 18048},
    {18048, 18048},
    {36096, 18048},
};

DATA_SECTION HeightBlock stage1HeightBlocks[4] = {
    {0, 483328, 483328},
    {483328, 223232, 223232},
    {706560, 579584, 579584},
    {1286144, 243712, 243712},
};

DATA_SECTION AreaBlock stage1AreaBlocks[4] = {
    {0, 45552},
    {45552, 50768},
    {96320, 50768},
    {147088, 40096},
};

DATA_SECTION HeightBlock stage2HeightBlocks[1] = {
    {0, 452608, 452608},
};

DATA_SECTION AreaBlock stage2AreaBlocks[5] = {
    {0, 39056},
    {39056, 39056},
    {78112, 24048},
    {102160, 24048},
    {126208, 39056},
};

DATA_SECTION HeightBlock stage3HeightBlocks[3] = {
    {0, 548864, 548864},
    {548864, 548864, 548864},
    {1097728, 129024, 129024},
};

DATA_SECTION AreaBlock stage3AreaBlocks[5] = {
    {0, 27568},
    {27568, 3568},
    {31136, 27568},
    {58704, 14384},
    {73088, 27568},
};

DATA_SECTION HeightBlock stage4HeightBlocks[1] = {
    {0, 991232, 991232},
};

DATA_SECTION AreaBlock stage4AreaBlocks[3] = {
    {0, 27952},
    {27952, 31056},
    {59008, 31056},
};

DATA_SECTION HeightBlock stage5HeightBlocks[1] = {
    {0, 1392640, 1392640},
};

DATA_SECTION AreaBlock stage5AreaBlocks[6] = {
    {0, 18208},
    {18208, 18208},
    {36416, 18208},
    {54624, 18208},
    {72832, 18208},
    {91040, 18208},
};

DATA_SECTION HeightBlock stage6HeightBlocks[1] = {
    {0, 1202176, 1202176},
};

DATA_SECTION AreaBlock stage6AreaBlocks[4] = {
    {0, 31312},
    {31312, 15680},
    {46992, 31312},
    {78304, 31312},
};

DATA_SECTION HeightBlock stage7HeightBlocks[1] = {
    {0, 323584, 323584},
};

DATA_SECTION AreaBlock stage7AreaBlocks[12] = {
    {0, 3648},
    {3648, 3648},
    {7296, 3648},
    {10944, 3648},
    {14592, 3648},
    {18240, 3648},
    {21888, 3648},
    {25536, 3648},
    {29184, 3648},
    {32832, 3648},
    {36480, 3648},
    {40128, 3648},
};

DATA_SECTION HeightBlock stage8HeightBlocks[1] = {
    {0, 1773568, 1773568},
};

DATA_SECTION AreaBlock stage8AreaBlocks[2] = {
    {0, 43472},
    {43472, 43472},
};

DATA_SECTION HeightBlock stage9HeightBlocks[2] = {
    {0, 1093632, 1093632},
    {1093632, 256000, 256000},
};

DATA_SECTION AreaBlock stage9AreaBlocks[4] = {
    {0, 24800},
    {24800, 24800},
    {49600, 24800},
    {74400, 24800},
};

DATA_SECTION HeightBlock stage10HeightBlocks[1] = {
    {0, 409600, 409600},
};

DATA_SECTION HeightBlock stage11HeightBlocks[1] = {
    {0, 284672, 284672},
};

DATA_SECTION HeightBlock stage12HeightBlocks[1] = {
    {0, 479232, 479232},
};

DATA_SECTION HeightBlock stage13HeightBlocks[1] = {
    {0, 1806336, 1806336},
};

DATA_SECTION HeightBlock stage14HeightBlocks[1] = {
    {0, 804864, 804864},
};

DATA_SECTION HeightBlock stage15HeightBlocks[1] = {
    {0, 309248, 309248},
};

DATA_SECTION HeightBlock stage16HeightBlocks[4] = {
    {0, 411648, 411648},
    {411648, 294912, 294912},
    {706560, 483328, 483328},
    {1896448, 483328, 483328},
};

DATA_SECTION AreaBlock stage16AreaBlocks[3] = {
    {0, 18048},
    {18048, 18048},
    {36096, 18048},
};

DATA_SECTION HeightBlock stage17HeightBlocks[2] = {
    {0, 716800, 716800},
    {716800, 129024, 129024},
};

DATA_SECTION AreaBlock stage17AreaBlocks[3] = {
    {0, 13152},
    {13152, 13152},
    {26304, 13152},
};

DATA_SECTION HeightBlock stage26HeightBlocks[1] = {
    {0, 581632, 581632},
};

DATA_SECTION AreaBlock stage26AreaBlocks[1] = {
    {0, 15648},
};

DATA_SECTION HeightBlock stage29HeightBlocks[1] = {
    {0, 923648, 923648},
};

// The directory exposes two blocks. A third follows in storage.
DATA_SECTION AreaBlock stage29AreaBlocks[3] = {
    {0, 18048},
    {18048, 18048},
    {36096, 18048},
};

DATA_SECTION HeightBlock stage30HeightBlocks[1] = {
    {0, 983040, 983040},
};

DATA_SECTION AreaBlock stage30AreaBlocks[3] = {
    {0, 18048},
    {18048, 18048},
    {36096, 18048},
};

DATA_SECTION const char * stageMapPaths[31] = {
    "\\STG\\STG00.SMP;1", "\\STG\\STG01.SMP;1",
    "\\STG\\STG02.SMP;1", "\\STG\\STG03.SMP;1",
    "\\STG\\STG04.SMP;1", "\\STG\\STG05.SMP;1",
    "\\STG\\STG06.SMP;1", "\\STG\\STG07.SMP;1",
    "\\STG\\STG08.SMP;1", "\\STG\\STG09.SMP;1",
    "\\STG\\STG10.SMP;1", "\\STG\\STG11.SMP;1",
    "\\STG\\STG12.SMP;1", "\\STG\\STG13.SMP;1",
    "\\STG\\STG14.SMP;1", "\\STG\\STG15.SMP;1",
    "\\STG\\STG16.SMP;1", "\\STG\\STG17.SMP;1",
    "\\STG\\STG13.SMP;1", 0,
    "\\STG\\STG10.SMP;1", "\\STG\\STG11.SMP;1",
    "\\STG\\STG12.SMP;1", "\\STG\\STG13.SMP;1",
    "\\STG\\STG14.SMP;1", "\\STG\\STG15.SMP;1",
    "\\STG\\STG26.SMP;1", 0,
    "\\STG\\STG16.SMP;1", 0,
    0,
};

DATA_SECTION const char * heightMapPaths[31] = {
    "\\STG\\BGH\\ST00BGH.K2V;1", "\\STG\\BGH\\ST01BGH.K2V;1",
    "\\STG\\BGH\\ST02BGH.K2V;1", "\\STG\\BGH\\ST03BGH.K2V;1",
    "\\STG\\BGH\\ST04BGH.K2V;1", "\\STG\\BGH\\ST05BGH.K2V;1",
    "\\STG\\BGH\\ST06BGH.K2V;1", "\\STG\\BGH\\ST07BGH.K2V;1",
    "\\STG\\BGH\\ST08BGH.K2V;1", "\\STG\\BGH\\ST09BGH.K2V;1",
    "\\STG\\BGH\\ST10BGH.K2V;1", "\\STG\\BGH\\ST11BGH.K2V;1",
    "\\STG\\BGH\\ST12BGH.K2V;1", "\\STG\\BGH\\ST13BGH.K2V;1",
    "\\STG\\BGH\\ST14BGH.K2V;1", "\\STG\\BGH\\ST15BGH.K2V;1",
    "\\STG\\BGH\\ST00BGH.K2V;1", "\\STG\\BGH\\ST17BGH.K2V;1",
    "\\STG\\BGH\\ST13BGH.K2V;1", 0,
    "\\STG\\BGH\\ST10BGH.K2V;1", "\\STG\\BGH\\ST11BGH.K2V;1",
    "\\STG\\BGH\\ST12BGH.K2V;1", "\\STG\\BGH\\ST13BGH.K2V;1",
    "\\STG\\BGH\\ST14BGH.K2V;1", "\\STG\\BGH\\ST15BGH.K2V;1",
    "\\STG\\BGH\\ST26BGH.K2V;1", 0,
    "\\STG\\BGH\\ST00BGH.K2V;1", "\\STG\\BGH\\ST29BGH.K2V;1",
    "\\STG\\BGH\\ST30BGH.K2V;1",
};

DATA_SECTION AreaBlock * stageAreaBlocks[31] = {
    stage0AreaBlocks, stage1AreaBlocks, stage2AreaBlocks, stage3AreaBlocks,
    stage4AreaBlocks, stage5AreaBlocks, stage6AreaBlocks, stage7AreaBlocks,
    stage8AreaBlocks, stage9AreaBlocks, 0, 0,
    0, 0, 0, 0,
    stage16AreaBlocks, stage17AreaBlocks, 0, 0,
    0, 0, 0, 0,
    0, 0, stage26AreaBlocks, 0,
    stage16AreaBlocks, stage29AreaBlocks, stage30AreaBlocks,
};

DATA_SECTION unsigned char areaMapCounts[31] = {
    3, 4, 5, 5, 3, 6, 4, 12, 2, 4,
    0, 0, 0, 0, 0, 0, 3, 3, 0, 0,
    0, 0, 0, 0, 0, 0, 1, 0, 3, 2,
    3,
};

DATA_SECTION StageHeightSet stageHeightSets[31] = {
    {stage0HeightBlocks, {0, 0, 4, -1}},
    {stage1HeightBlocks, {0, 0, 0, -1}},
    {stage2HeightBlocks, {0, 0, 0, -1}},
    {stage3HeightBlocks, {0, 0, 0, -1}},
    {stage4HeightBlocks, {0, 0, 0, -1}},
    {stage5HeightBlocks, {0, 0, 0, -1}},
    {stage6HeightBlocks, {0, 0, 0, -1}},
    {stage7HeightBlocks, {0, 0, 0, -1}},
    {stage8HeightBlocks, {0, 0, 0, -1}},
    {stage9HeightBlocks, {0, 0, 0, -1}},
    {stage10HeightBlocks, {0, 0, 0, -1}},
    {stage11HeightBlocks, {0, 0, 0, -1}},
    {stage12HeightBlocks, {0, 0, 0, -1}},
    {stage13HeightBlocks, {0, 0, 0, -1}},
    {stage14HeightBlocks, {0, 0, 0, -1}},
    {stage15HeightBlocks, {0, 0, 0, -1}},
    {stage16HeightBlocks, {0, 0, 0, -1}},
    {stage17HeightBlocks, {0, 0, 0, -1}},
    {stage13HeightBlocks, {0, 0, 0, -1}},
    {0, {0, 0, 0, -1}},
    {stage10HeightBlocks, {0, 0, 0, -1}},
    {stage11HeightBlocks, {0, 0, 0, -1}},
    {stage12HeightBlocks, {0, 0, 0, -1}},
    {stage13HeightBlocks, {0, 0, 0, -1}},
    {stage14HeightBlocks, {0, 0, 0, -1}},
    {stage15HeightBlocks, {0, 0, 0, -1}},
    {stage26HeightBlocks, {0, 0, 0, -1}},
    {0, {0, 0, 0, -1}},
    {stage0HeightBlocks, {0, 0, 0, -1}},
    {stage29HeightBlocks, {0, 0, 0, -1}},
    {stage30HeightBlocks, {0, 0, 0, -1}},
};

DATA_SECTION unsigned char heightMapCounts[31] = {
    4, 4, 1, 3, 1, 1, 1, 1, 1, 2,
    1, 1, 1, 1, 1, 1, 4, 2, 1, 0,
    1, 1, 1, 1, 1, 1, 1, 0, 4, 1,
    1,
};
