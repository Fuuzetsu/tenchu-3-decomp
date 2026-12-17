#include "area_loading.h"
#include "light_patch.h"
#include "linkage.h"
#include "stage_maps.h"

// The tables here have no known live references. Several correspond
// to asset numbers or placements embedded in the stage callbacks.
DATA_SECTION int stage9ExtraLists[2][8] = {
    {2, 4, 5, 7, 8, 9, 10, -1}, {2, 7, 8, 9, -1}
};

DATA_SECTION const char *stageHitScenes[9] = {
    "\\STG0\\ST00GHIT.K2V;1", "\\STG1\\ST01ATH.K2V;1",
    "\\STG1\\ST01ATH.K2V;1", "\\STG1\\ST01ATH.K2V;1",
    "\\STG1\\ST01ATH.K2V;1", "\\STG1\\ST01ATH.K2V;1",
    "\\STG1\\ST01ATH.K2V;1", "\\STG1\\ST01ATH.K2V;1",
    "\\STG1\\ST01ATH.K2V;1",
};

DATA_SECTION int stageLightParameters[4] = {0x1180, 0x3e00, -1, 1};

DATA_SECTION StageBox stage0ExtraBoxes[2] = {
    {9490, 9548, 0, -100, -6640, -6896},
    {9846, 9890, 0, -100, -6640, -6896}
};

// Same five raised regions as stage0Regions, stored again before stage1Boxes.
DATA_SECTION RaisedArea stage1RaisedAreas[5] = {
    {2609, 3260, -1787, -9409, -9991},
    {2110, 2685, -1746, -7510, -8075},
    {611, 1089, -1741, -7560, -7960},
    {11370, 11780, -641, -3400, -3750},
    {12004, 12600, -426, -6430, -7212},
};

// createTransom passes this offset directly to initLegacyItem.
DATA_SECTION int stage3TransomOffset = 0x4ce80;
DATA_SECTION unsigned stage3ExtraMasks[4] = {~0u, ~0u, ~0u, ~0u};

DATA_SECTION Vec4 stage4Plane[4] = {
    {-10000, -1149, 18000, 1}, {55000, -1149, 18000, 1},
    {-10000, -1149, -6600, 1}, {55000, -1149, -6600, 1},
};

DATA_SECTION Vec4 stage4Colors[4] = {
    {24, 24, 24, 0}, {24, 24, 24, 0},
    {96, 96, 96, 128}, {72, 48, 24, 0},
};

DATA_SECTION Vec4 stage4Corners[4] = {
    {-9, 0, 1, 1}, {9, 0, 1, 1},
    {-9, 8, 1, 1}, {9, 8, 1, 1},
};

DATA_SECTION int stage8FenceFiles[3] = {425, 426, 427};

// Between stages 17 and 26 is a self-contained layout with no stage
// directory entry. All three variants share the same slot and mesh.
DATA_SECTION AreaSlotSpec unlistedSlot[] = {{0, 0x1f800, 2}};
DATA_SECTION AreaGeometry unlistedGeometry[] = {{0, 0, 0x1f800, 0}};
DATA_SECTION StageAreaLayout unlistedLayouts[3] = {
    {1, 0, unlistedGeometry, unlistedSlot},
    {1, 0, unlistedGeometry, unlistedSlot},
    {1, 0, unlistedGeometry, unlistedSlot}
};
DATA_SECTION HeightBlock unlistedHeight[] = {{0, 0x73800, 0x73800}};
DATA_SECTION int unlistedAreaEnd = -1;

// Both rows retain a fourth offset past the count of three.
DATA_SECTION BindingShift stage30BindingShifts[2] = {
    {3, {0, 0x3be000, 0x35e800, 0x10b000}},
    {3, {0, 0x3be000, 0x35e800, 0x421000}}
};

DATA_SECTION unsigned char stage30MeshPairs[4][2] = {
    {0, 0}, {0, 1}, {0, 2}, {0, 3}
};

// Parallel to stage30Decorations. The loader opens these models by
// number and createHangingProps selects from the three shared models.
DATA_SECTION int stage30DecorationFiles[22] = {
    475, 475, 475, 475, 475, 475, 475, 476,
    475, 475, 475, 475, 475, 475,
    474, 474, 474, 474, 474, 474, 474, 474
};

DATA_SECTION unsigned short extraAmbientSounds[2] = {3555, 3552};
