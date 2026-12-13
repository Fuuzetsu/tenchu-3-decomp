#include "linkage.h"
#include "stage_items.h"

// Each suffix is the character layout followed by the enemy layout.
// Counts and shared-stage selection live in the two list tables below.

DATA_SECTION StagePickup pickupStage0_00[] = {
    {ItemCodeBase + 48, 3480, -1500, -8930},
    {ItemCodeBase + 11, 100, -1510, -7180},
    {ItemCodeBase + 3, 3900, -1731, -9550},
    {ItemCodeBase + 9, 2980, -1505, -2250},
    {ItemCodeBase + 9, 11470, -405, -3215},
    {ItemCodeBase + 48, 2893, -1500, -8334},
};

DATA_SECTION StagePickup pickupStage0_01[] = {
    {ItemCodeBase + 9, 1321, -1508, -9311},
    {ItemCodeBase + 3, 4627, -1810, -2284},
    {ItemCodeBase + 11, 7793, -2228, -1467},
    {ItemCodeBase + 11, 11171, -1008, -506},
    {ItemCodeBase + 3, 12610, -110, -5380},
    {ItemCodeBase + 48, 5297, -1800, -1923},
};

DATA_SECTION StagePickup pickupStage0_02[] = {
    {ItemCodeBase + 9, 3519, -1508, -10782},
    {ItemCodeBase + 48, 2026, -1500, -7356},
    {ItemCodeBase + 3, 5677, -2116, -4106},
    {ItemCodeBase + 11, 8269, -1807, -166},
};

DATA_SECTION StagePickup pickupStage1_00[] = {
    {ItemCodeBase + 3, 5870, -1209, -20606},
    {ItemCodeBase + 3, 7036, -967, -22806},
    {ItemCodeBase + 3, 12348, -1910, -9704},
    {ItemCodeBase + 11, 5180, -1686, -16860},
    {ItemCodeBase + 9, 6713, -1285, -20641},
    {ItemCodeBase + 9, 9806, -2216, -11486},
};

DATA_SECTION StagePickup pickupStage1_01[] = {
    {ItemCodeBase + 3, 62280, -1214, -20024},
    {ItemCodeBase + 11, 8817, -1199, -13716},
    {ItemCodeBase + 3, 13318, -1910, -13406},
    {ItemCodeBase + 9, 12401, -2211, -10931},
};

DATA_SECTION StagePickup pickupStage1_02[] = {
    {ItemCodeBase + 12, 6215, -755, -20171},
    {ItemCodeBase + 3, 4613, -1517, -17924},
    {ItemCodeBase + 11, 6726, -1788, -21362},
    {ItemCodeBase + 9, 10613, -1920, -13120},
};

DATA_SECTION StagePickup pickupStage2_00[] = {
    {ItemCodeBase + 3, 841, -120, -6395},
    {ItemCodeBase + 3, 1163, -826, -2764},
    {ItemCodeBase + 9, 1460, -118, -3937},
    {ItemCodeBase + 11, 1499, -718, -5593},
    {ItemCodeBase + 11, 1767, -8, -3294},
};

DATA_SECTION StagePickup pickupStage2_01[] = {
    {ItemCodeBase + 3, 1411, -120, -3249},
    {ItemCodeBase + 9, 1010, -718, -2879},
    {ItemCodeBase + 11, 1265, -118, -1221},
    {ItemCodeBase + 9, 3416, -116, -2112},
    {ItemCodeBase + 12, 2943, -780, -3301},
};

DATA_SECTION StagePickup pickupStage2_02[] = {
    {ItemCodeBase + 3, 1704, -118, -6218},
    {ItemCodeBase + 11, 2172, -118, -2148},
    {ItemCodeBase + 3, 974, -120, -2625},
};

DATA_SECTION StagePickup pickupStage3_00[] = {
    {ItemCodeBase + 49, 6388, -505, -10164},
    {ItemCodeBase + 3, 4540, -518.5f, -10010},
    {ItemCodeBase + 9, 4832, -505, -9720},
    {ItemCodeBase + 11, 7216, -357, -11437},
    {ItemCodeBase + 48, 5408, -1049, -2478},
    {ItemCodeBase + 48, 5342, -1049, -2490},
    {ItemCodeBase + 3, 16906, -1008.5f, -3846},
    {ItemCodeBase + 3, 15479, -1000, -3081},
};

DATA_SECTION StagePickup pickupStage3_01[] = {
    {ItemCodeBase + 49, 6388, -505, -10164},
    {ItemCodeBase + 9, 6407, -150, -6224},
    {ItemCodeBase + 48, 5408, -1049, -2478},
    {ItemCodeBase + 3, 16500, -500, -4044},
    {ItemCodeBase + 11, 16953, -1468, -4533},
    {ItemCodeBase + 3, 16338, -1500, -3860},
};

DATA_SECTION StagePickup pickupStage3_02[] = {
    {ItemCodeBase + 49, 6388, -505, -10164},
    {ItemCodeBase + 3, 5912, -510, -9201},
    {ItemCodeBase + 11, 1943, -459, -7718},
    {ItemCodeBase + 48, 5558, -250, -6377},
    {ItemCodeBase + 9, 6095, -1069, -3703},
    {ItemCodeBase + 3, 15187, -500, -4616},
    {ItemCodeBase + 11, 16700, -998, -3890},
    {ItemCodeBase + 3, 16360, -1500, -3686},
};

DATA_SECTION StagePickup pickupStage4_00[] = {
    {ItemCodeBase + 30, 7308, -4916, -12219},
    {ItemCodeBase + 9, 7321, -4746, -6374},
    {ItemCodeBase + 12, 3237, -4755, -7759},
    {ItemCodeBase + 11, 5271, -5383, -15043},
    {ItemCodeBase + 3, 3730, -5448.5f, -9790},
    {ItemCodeBase + 3, 11318, -3718.5f, -11007},
    {ItemCodeBase + 30, 12822, -3185, -7911},
    {ItemCodeBase + 9, 5322, -5386, -15120},
};

DATA_SECTION StagePickup pickupStage4_01[] = {
    {ItemCodeBase + 12, 4126, -5362, -5942},
    {ItemCodeBase + 9, 7451, -5355, -5914},
    {ItemCodeBase + 11, 7414, -5350, -5860},
    {ItemCodeBase + 3, 10343, -3697, -11926},
    {ItemCodeBase + 30, 10256, -3712, -9662},
};

DATA_SECTION StagePickup pickupStage4_02[] = {
    {ItemCodeBase + 3, 4917, -5386, -15119},
    {ItemCodeBase + 9, 4007, -5051, -14014},
    {ItemCodeBase + 48, 6986, -5276, -10201},
    {ItemCodeBase + 3, 4968, -5361, -6442},
    {ItemCodeBase + 48, 7088, -5948, -6247},
    {ItemCodeBase + 46, 7088, -5948, -6247},
    {ItemCodeBase + 11, 7749, -6016, -8329},
    {ItemCodeBase + 3, 10326, -3699, -11897},
};

DATA_SECTION StagePickup pickupStage5_00[] = {
    {ItemCodeBase + 52, 5634, -1198, -2577},
    {ItemCodeBase + 3, 3285, -2110.5f, -5118},
    {ItemCodeBase + 3, 6896, -916, -6431},
    {ItemCodeBase + 9, 7219, -1500, -1133},
    {ItemCodeBase + 9, 4530, -2108, -6914},
    {ItemCodeBase + 3, 4016, -1212.5f, -16183},
};

DATA_SECTION StagePickup pickupStage5_01[] = {
    {ItemCodeBase + 52, 5634, -1198, -2577},
    {ItemCodeBase + 3, 2617, -2625, -2184},
    {ItemCodeBase + 9, 8503, -308, -6346},
    {ItemCodeBase + 3, 7978, -911, -10533},
    {ItemCodeBase + 9, 6566, -307, -12999},
    {ItemCodeBase + 3, 206, -1214, -12834},
};

DATA_SECTION StagePickup pickupStage5_02[] = {
    {ItemCodeBase + 52, 5634, -1198, -2577},
    {ItemCodeBase + 9, 3012, -1508, -4308},
    {ItemCodeBase + 3, 7027, -1510, -2118},
    {ItemCodeBase + 9, 7562, -309, -7807},
    {ItemCodeBase + 3, 6643, -309, -15091},
};

DATA_SECTION StagePickup pickupStage6_00[] = {
    {ItemCodeBase + 3, 7320, -1512.5f, -7550},
    {ItemCodeBase + 3, 5800, -1963.5f, -7156},
    {ItemCodeBase + 48, 4606, -5976, -2790},
    {ItemCodeBase + 11, 6494, -3316, -4353},
    {ItemCodeBase + 9, 8358, -2706, -5318},
    {ItemCodeBase + 3, 2096, -2714.5f, -2243},
    {ItemCodeBase + 3, 1862, -4780.5f, -3124},
    {ItemCodeBase + 4, 5775, -1500, -7044},
    {ItemCodeBase + 14, 6234, -3899, -2575},
    {ItemCodeBase + 4, 7652, -2727, -4478},
};

DATA_SECTION StagePickup pickupStage6_01[] = {
    {ItemCodeBase + 3, 9805, -2410, -10704},
    {ItemCodeBase + 3, 2000, -3318, -3257},
    {ItemCodeBase + 48, 7688, -1504, -7681},
    {ItemCodeBase + 4, 7752, -3305, -6329},
    {ItemCodeBase + 48, 6189, -2142, -5756},
    {ItemCodeBase + 4, 3106, -3303, -3590},
};

DATA_SECTION StagePickup pickupStage6_02[] = {
    {ItemCodeBase + 9, 8486, -2555, -8589},
    {ItemCodeBase + 4, 7560, -2707, -7137},
    {ItemCodeBase + 3, 8769, -2110, -8250},
    {ItemCodeBase + 9, 4305, -2109, -6797},
    {ItemCodeBase + 3, 2188, -3317, -1282},
    {ItemCodeBase + 3, 5474, -4527, -1632},
};

DATA_SECTION StagePickup pickupStage7_00[] = {
    {ItemCodeBase + 3, 3410, -1758, -3703},
    {ItemCodeBase + 48, 1300, -2350, -5180},
    {ItemCodeBase + 3, 2728, -1768.5f, -3442},
    {ItemCodeBase + 9, 1815, -1759, -5380},
    {ItemCodeBase + 9, 1893, -4359, -4050},
    {ItemCodeBase + 3, 2720, -4618.5f, -1802},
};

DATA_SECTION StagePickup pickupStage7_01[] = {
    {ItemCodeBase + 3, 3488, -960, -1644},
    {ItemCodeBase + 3, 3189, -1260, -4560},
    {ItemCodeBase + 9, 357, -2958, -4670},
    {ItemCodeBase + 3, 2200, -5240, -2089},
};

DATA_SECTION StagePickup pickupStage7_02[] = {
    {ItemCodeBase + 9, 1312, -8, -1781},
    {ItemCodeBase + 3, 2248, -1765, -2593},
    {ItemCodeBase + 3, 1982, -3760, -4211},
};

DATA_SECTION StagePickup pickupStage8_00[] = {
    {ItemCodeBase + 3, 14147, -910, -8218},
    {ItemCodeBase + 3, 1618, -1968, -7579},
    {ItemCodeBase + 11, 7038, -1904, -1665},
    {ItemCodeBase + 9, 5528, -608, -10210},
    {ItemCodeBase + 48, 3353, -3501, -2926},
};

DATA_SECTION StagePickup pickupStage8_01[] = {
    {ItemCodeBase + 3, 12730, -1615, -12537},
    {ItemCodeBase + 9, 8887, -1308, -5605},
    {ItemCodeBase + 3, 4089, -3315, -4916},
};

DATA_SECTION StagePickup pickupStage8_02[] = {
    {ItemCodeBase + 3, 12682, -911, -8757},
    {ItemCodeBase + 48, 2000, -3273, -6180},
    {ItemCodeBase + 3, 671, -2202, -9422},
};

DATA_SECTION StagePickup pickupStage9_00[] = {
    {ItemCodeBase + 3, 12341, -1508, -9189},
    {ItemCodeBase + 3, 12154, -758.5f, -11502},
    {ItemCodeBase + 11, 10593, -1158, -12560},
    {ItemCodeBase + 3, 4590, -3068.5f, -9321},
    {ItemCodeBase + 9, 10503, -1358, -10299},
};

DATA_SECTION StagePickup pickupStage9_01[] = {
    {ItemCodeBase + 11, 12693, -909, -9607},
    {ItemCodeBase + 9, 10120, -1109, -8928},
    {ItemCodeBase + 3, 8796, -451, -6545},
    {ItemCodeBase + 3, 2382, -3162, -10113},
};

DATA_SECTION StagePickup pickupStage9_02[] = {
    {ItemCodeBase + 3, 13249, -260, -13994},
    {ItemCodeBase + 11, 3112, -3058, -7894},
    {ItemCodeBase + 3, 946, -4150, -7926},
};

DATA_SECTION StagePickup pickupStage29_00[] = {
    {ItemCodeBase + 9, 10660, -1309, -1000},
    {ItemCodeBase + 3, 9550, -1509, -3060},
    {ItemCodeBase + 3, 3100, -1308, -5730},
    {ItemCodeBase + 49, 3016, -1330, -6194},
};

DATA_SECTION StagePickup pickupStage29_01[] = {
    {ItemCodeBase + 3, 9750, -1309, -3050},
    {ItemCodeBase + 11, 2860, -1440, -4520},
    {ItemCodeBase + 9, 2940, -1440, -4450},
    {ItemCodeBase + 49, 3016, -1330, -6194},
};

DATA_SECTION StagePickup pickupStage29_02[] = {
    {ItemCodeBase + 3, 7440, -1908, -4110},
    {ItemCodeBase + 9, 2890, -1434, -4500},
    {ItemCodeBase + 49, 3016, -1330, -6194},
};

DATA_SECTION StagePickup pickupStage30_00[] = {
    {ItemCodeBase + 9, 280, -1009, -760},
    {ItemCodeBase + 3, 3240, -1727, -1550},
    {ItemCodeBase + 3, 5800, -1910, -1600},
    {ItemCodeBase + 11, 3870, -1030, -300},
};

DATA_SECTION StagePickup pickupStage30_01[] = {
    {ItemCodeBase + 3, 3490, -716, -5620},
    {ItemCodeBase + 48, 4260, -1310, -3720},
    {ItemCodeBase + 48, 160, -710, -5400},
    {ItemCodeBase + 11, 3870, -1030, -300},
};

DATA_SECTION StagePickup pickupStage30_02[] = {
    {ItemCodeBase + 3, 2300, -1308, -5600},
    {ItemCodeBase + 48, 1900, -1310, -2900},
    {ItemCodeBase + 9, 2100, -1010, -4050},
};

DATA_SECTION StagePickup pickupStage0_10[] = {
    {ItemCodeBase + 3, 1160, -1510, -10820},
    {ItemCodeBase + 11, 3140, -1510, -8667},
    {ItemCodeBase + 9, 3076, -1510, -8760},
    {ItemCodeBase + 46, 5658, -1802, -3629},
    {ItemCodeBase + 11, 3680, -2158, -2261},
    {ItemCodeBase + 3, 11160, -1010, -124},
    {ItemCodeBase + 48, 12700, -527, -4350},
};

DATA_SECTION StagePickup pickupStage0_11[] = {
    {ItemCodeBase + 3, 3194, -1510, -9370},
    {ItemCodeBase + 11, 4041, -1978, -4017},
    {ItemCodeBase + 3, 12310, -110, -5785},
};

DATA_SECTION StagePickup pickupStage0_12[] = {
    {ItemCodeBase + 3, 1400, -1510, -9346},
    {ItemCodeBase + 3, 4341, -1800, -3139},
    {ItemCodeBase + 11, 4933, -1969, -2522},
    {ItemCodeBase + 48, 12081, -400, -3910},
    {ItemCodeBase + 48, 11091, -100, -6221},
};

DATA_SECTION StagePickup pickupStage1_10[] = {
    {ItemCodeBase + 3, 11383, -1910, -10076},
    {ItemCodeBase + 48, 9751, -1926, -13138},
    {ItemCodeBase + 48, 9800, -1926, -13138},
    {ItemCodeBase + 9, 6351, -1206, -20040},
    {ItemCodeBase + 3, 3997, -1221, -17014},
    {ItemCodeBase + 3, 7306, -1188, -14454},
};

DATA_SECTION StagePickup pickupStage1_11[] = {
    {ItemCodeBase + 3, 5096, -896, -22948},
    {ItemCodeBase + 11, 8244, -1192, -13628},
    {ItemCodeBase + 3, 14729, -2210, -11454},
    {ItemCodeBase + 3, 8929, -1890, -10382},
};

DATA_SECTION StagePickup pickupStage1_12[] = {
    {ItemCodeBase + 3, 4925, -1210, -18550},
    {ItemCodeBase + 9, 3161, -1208, -18350},
    {ItemCodeBase + 48, 3147, -1200, -20500},
    {ItemCodeBase + 48, 7710, -1210, -17878},
    {ItemCodeBase + 48, 8611, -2056, -13382},
    {ItemCodeBase + 3, 11785, -1912, -13085},
    {ItemCodeBase + 11, 12395, -2206, -10958},
};

DATA_SECTION StagePickup pickupStage2_10[] = {
    {ItemCodeBase + 3, 1486, -10, -3450},
    {ItemCodeBase + 11, 462, -718, -5654},
    {ItemCodeBase + 11, 1068, -118, -4167},
    {ItemCodeBase + 9, 3434, -118, -3193},
    {ItemCodeBase + 48, 2372, -160, -1777},
    {ItemCodeBase + 3, 3671, -780, -2860},
    {ItemCodeBase + 3, 3320, -123, -900},
};

DATA_SECTION StagePickup pickupStage2_11[] = {
    {ItemCodeBase + 9, 429, -118, -6476},
    {ItemCodeBase + 11, 2090, -118, -2565},
    {ItemCodeBase + 3, 1506, -120, -2514},
    {ItemCodeBase + 3, 4788, -455, -1617},
};

DATA_SECTION StagePickup pickupStage2_12[] = {
    {ItemCodeBase + 9, 451, -118, -6475},
    {ItemCodeBase + 48, 3089, -110, -4787},
    {ItemCodeBase + 48, 1013, -710, -1789},
    {ItemCodeBase + 11, 4532, -501, -3019},
    {ItemCodeBase + 3, 3132, -263, -2817},
};

DATA_SECTION StagePickup pickupStage3_10[] = {
    {ItemCodeBase + 49, 6388, -505, -10164},
    {ItemCodeBase + 3, 5144, -706, -6844},
    {ItemCodeBase + 3, 15675, -1000, -3680},
    {ItemCodeBase + 11, 9830, -1055, -6648},
    {ItemCodeBase + 9, 3180, -459, -8306},
};

DATA_SECTION StagePickup pickupStage3_11[] = {
    {ItemCodeBase + 49, 6388, -505, -10164},
    {ItemCodeBase + 3, 3802, -510, -8382},
    {ItemCodeBase + 9, 5091, -158, -6814},
    {ItemCodeBase + 3, 10066, -1125, -2728},
    {ItemCodeBase + 14, 16497, -500, -4264},
    {ItemCodeBase + 48, 16417, -990, -3877},
};

DATA_SECTION StagePickup pickupStage3_12[] = {
    {ItemCodeBase + 49, 6388, -505, -10164},
    {ItemCodeBase + 11, 5095, -458, -7291},
    {ItemCodeBase + 48, 6028, -22, -5285},
    {ItemCodeBase + 3, 4931, -260, -6164},
    {ItemCodeBase + 48, 5086, -700, -6839},
    {ItemCodeBase + 9, 10259, -1056, -1253},
    {ItemCodeBase + 48, 15217, -490, -4701},
    {ItemCodeBase + 3, 16445, -490, -3401},
    {ItemCodeBase + 12, 16948, -1464, -4131},
};

DATA_SECTION StagePickup pickupStage4_10[] = {
    {ItemCodeBase + 50, 11300, -3707, -11035},
    {ItemCodeBase + 3, 3779, -4781.5f, -7332},
    {ItemCodeBase + 3, 9616, -3713.5f, -12029},
    {ItemCodeBase + 48, 12240, -3510, -10560},
    {ItemCodeBase + 46, 12296, -3510, -10565},
    {ItemCodeBase + 11, 7624, -4904, -12169},
    {ItemCodeBase + 9, 7141, -5954, -6266},
    {ItemCodeBase + 30, 4312, -5365, -17212},
};

DATA_SECTION StagePickup pickupStage4_11[] = {
    {ItemCodeBase + 50, 11300, -3707, -11035},
    {ItemCodeBase + 9, 3485, -5390, -15053},
    {ItemCodeBase + 3, 3885, -5450, -10091},
    {ItemCodeBase + 3, 9550, -5820, -8200},
    {ItemCodeBase + 11, 10565, -3690, -9699},
};

DATA_SECTION StagePickup pickupStage4_12[] = {
    {ItemCodeBase + 50, 11300, -3707, -11035},
    {ItemCodeBase + 3, 2052, -5743, -17531},
    {ItemCodeBase + 11, 4754, -5382, -15113},
    {ItemCodeBase + 48, 7038, -5252, -10804},
    {ItemCodeBase + 9, 9700, -5820, -8410},
    {ItemCodeBase + 3, 10470, -3680, -10648},
};

DATA_SECTION StagePickup pickupStage5_10[] = {
    {ItemCodeBase + 3, 2720, -2108.5f, -6966},
    {ItemCodeBase + 48, 6341, -600, -14419},
    {ItemCodeBase + 3, 5704, -1208.5f, -2069},
    {ItemCodeBase + 11, 219, -1208, -12788},
    {ItemCodeBase + 11, 8320, -608, -13429},
    {ItemCodeBase + 9, 8390, -608, -13499},
    {ItemCodeBase + 49, 5946, -1127, -4135},
    {ItemCodeBase + 49, 7846, -220, -12533},
    {ItemCodeBase + 49, 9242, -366, -8841},
    {ItemCodeBase + 49, 4853, -1123, -11338},
    {ItemCodeBase + 49, 3140, -1123, -9938},
};

DATA_SECTION StagePickup pickupStage5_11[] = {
    {ItemCodeBase + 3, 4410, -1810, -8244},
    {ItemCodeBase + 9, 2762, -1209, -14160},
    {ItemCodeBase + 3, 7608, -317, -7888},
    {ItemCodeBase + 11, 9330, -307, -6262},
    {ItemCodeBase + 49, 5946, -1127, -4135},
    {ItemCodeBase + 49, 7846, -220, -12533},
    {ItemCodeBase + 49, 9242, -366, -8841},
    {ItemCodeBase + 49, 4853, -1123, -11338},
    {ItemCodeBase + 49, 3140, -1123, -9938},
};

DATA_SECTION StagePickup pickupStage5_12[] = {
    {ItemCodeBase + 3, 3117, -1510, -9262},
    {ItemCodeBase + 48, 3651, -1200, -10448},
    {ItemCodeBase + 11, 4770, -1208, -10398},
    {ItemCodeBase + 48, 3229, -904, -13009},
    {ItemCodeBase + 48, 6558, -300, -13103},
    {ItemCodeBase + 9, 7005, -307, -15152},
    {ItemCodeBase + 14, 8576, -9, -11510},
    {ItemCodeBase + 49, 5946, -1127, -4135},
    {ItemCodeBase + 49, 7846, -220, -12533},
    {ItemCodeBase + 49, 9242, -366, -8841},
    {ItemCodeBase + 49, 4853, -1123, -11338},
    {ItemCodeBase + 49, 3140, -1123, -9938},
};

DATA_SECTION StagePickup pickupStage6_10[] = {
    {ItemCodeBase + 3, 7114, -1510, -8676},
    {ItemCodeBase + 3, 5859, -4849.5f, -4157},
    {ItemCodeBase + 11, 6279, -1529, -7937},
    {ItemCodeBase + 9, 8388, -3311, -5990},
    {ItemCodeBase + 48, 7311, -2107, -8825},
    {ItemCodeBase + 4, 7639, -2727, -4515},
    {ItemCodeBase + 4, 3550, -2701, -5614},
};

DATA_SECTION StagePickup pickupStage6_11[] = {
    {ItemCodeBase + 9, 8012, -3267, -5643},
    {ItemCodeBase + 11, 3787, -3906, -888},
    {ItemCodeBase + 3, 5703, -3312, -884},
    {ItemCodeBase + 4, 7600, -2107, -7552},
    {ItemCodeBase + 4, 3128, -3899, -1732},
};

DATA_SECTION StagePickup pickupStage6_12[] = {
    {ItemCodeBase + 4, 7460, -2107, -9000},
    {ItemCodeBase + 9, 7587, -2708, -7175},
    {ItemCodeBase + 48, 7894, -3305, -6725},
    {ItemCodeBase + 3, 4212, -3371, -5825},
    {ItemCodeBase + 3, 2159, -2715, -2193},
    {ItemCodeBase + 3, 5352, -4499, -3808},
};

DATA_SECTION StagePickup pickupStage7_10[] = {
    {ItemCodeBase + 3, 1930, -4368.5f, -4006},
    {ItemCodeBase + 3, 1978, -668.5f, -2800},
    {ItemCodeBase + 30, 3430, -1763, -3685},
    {ItemCodeBase + 9, 2500, -1759, -5645},
    {ItemCodeBase + 11, 2500, -1759, -6053},
};

DATA_SECTION StagePickup pickupStage7_11[] = {
    {ItemCodeBase + 3, 3220, -4610, -1803},
    {ItemCodeBase + 30, 2178, -1762, -5365},
    {ItemCodeBase + 9, 1046, -1758, -1929},
    {ItemCodeBase + 3, 1885, -960, -3140},
};

DATA_SECTION StagePickup pickupStage7_12[] = {
    {ItemCodeBase + 3, 2785, -5538, -1087},
    {ItemCodeBase + 3, 3430, -1758, -3685},
    {ItemCodeBase + 11, 3058, -1758, -3512},
    {ItemCodeBase + 30, 1553, -1263, -4187},
    {ItemCodeBase + 9, 1086, -158, -1869},
};

DATA_SECTION StagePickup pickupStage8_10[] = {
    {ItemCodeBase + 3, 13264, -1361, -8892},
    {ItemCodeBase + 3, 2730, -2898, -6505},
    {ItemCodeBase + 48, 7743, -1963, -978},
    {ItemCodeBase + 9, 6239, -704, -10578},
    {ItemCodeBase + 11, 7724, -3305, -470},
};

DATA_SECTION StagePickup pickupStage8_11[] = {
    {ItemCodeBase + 9, 15385, -908, -8494},
    {ItemCodeBase + 11, 10999, -1208, -9072},
    {ItemCodeBase + 3, 9352, -1310, -10494},
    {ItemCodeBase + 3, 2054, -3370, -2069},
    {ItemCodeBase + 3, 2470, -2212, -9810},
};

DATA_SECTION StagePickup pickupStage8_12[] = {
    {ItemCodeBase + 48, 13392, -1352, -8898},
    {ItemCodeBase + 3, 8251, -610, -8292},
    {ItemCodeBase + 48, 7755, -1, -8292},
    {ItemCodeBase + 9, 5374, -608, -6778},
    {ItemCodeBase + 48, 7352, -1804, -1846},
    {ItemCodeBase + 11, 7129, -2608, -2476},
    {ItemCodeBase + 48, 3592, -3305, -2841},
    {ItemCodeBase + 3, 1546, -2202, -9800},
};

DATA_SECTION StagePickup pickupStage9_10[] = {
    {ItemCodeBase + 3, 10962, -1360, -11564},
    {ItemCodeBase + 3, 1765, -3460, -7937},
    {ItemCodeBase + 9, 2487, -2259, -9741},
    {ItemCodeBase + 30, 9386, -1562, -12212},
    {ItemCodeBase + 48, 12772, -250, -12534},
    {ItemCodeBase + 48, 4641, -2250, -9458},
};

DATA_SECTION StagePickup pickupStage9_11[] = {
    {ItemCodeBase + 30, 12351, -1518, -9153},
    {ItemCodeBase + 3, 13391, -260, -13243},
    {ItemCodeBase + 3, 6870, -3060, -9105},
    {ItemCodeBase + 9, 5096, -3058, -9408},
    {ItemCodeBase + 3, 2048, -4160, -9774},
};

DATA_SECTION StagePickup pickupStage9_12[] = {
    {ItemCodeBase + 48, 12310, -1, -9568},
    {ItemCodeBase + 11, 12144, -758, -11525},
    {ItemCodeBase + 3, 12789, -250, -12548},
    {ItemCodeBase + 9, 10542, -1158, -12658},
    {ItemCodeBase + 30, 4606, -3063, -9437},
    {ItemCodeBase + 48, 5435, -2250, -9446},
    {ItemCodeBase + 4, 2054, -4160, -9782},
    {ItemCodeBase + 3, 1048, -4060, -5017},
};

DATA_SECTION StagePickup pickupStage29_10[] = {
    {ItemCodeBase + 3, 12700, -1312, -2800},
    {ItemCodeBase + 9, 8700, -1105, -320},
    {ItemCodeBase + 3, 6850, -1215, -2670},
};

DATA_SECTION StagePickup pickupStage29_11[] = {
    {ItemCodeBase + 11, 10550, -1606, -4380},
    {ItemCodeBase + 9, 7950, -1209, -1410},
    {ItemCodeBase + 3, 8700, -1109, -320},
};

DATA_SECTION StagePickup pickupStage29_12[] = {
    {ItemCodeBase + 11, 7360, -1268, -1030},
    {ItemCodeBase + 9, 950, -1112, -3000},
};

DATA_SECTION StagePickup pickupStage30_10[] = {
    {ItemCodeBase + 3, 2400, -1315, -5700},
    {ItemCodeBase + 3, 1030, -1312, -600},
    {ItemCodeBase + 30, 6480, -1717, -800},
};

DATA_SECTION StagePickup pickupStage30_11[] = {
    {ItemCodeBase + 3, 8450, -1661, -8200},
    {ItemCodeBase + 48, 3240, -1731, -1480},
    {ItemCodeBase + 30, 8280, -1918, -4100},
};

DATA_SECTION StagePickup pickupStage30_12[] = {
    {ItemCodeBase + 3, 8300, -1914, -3250},
    {ItemCodeBase + 9, 660, -1009, -610},
    {ItemCodeBase + 11, 600, -1009, -600},
};

DATA_SECTION StagePickup pickupStage0_20[] = {
    {ItemCodeBase + 3, 13560, -482, -4236},
    {ItemCodeBase + 9, 10327, -1065, -4930},
    {ItemCodeBase + 48, 5080, -2262, -4380},
    {ItemCodeBase + 9, 5072, -2111, -4547},
    {ItemCodeBase + 3, 3900, -1510, -9609},
    {ItemCodeBase + 57, 11180, -1000, -120},
    {ItemCodeBase + 57, 11130, -1000, -120},
};

DATA_SECTION StagePickup pickupStage0_21[] = {
    {ItemCodeBase + 3, 12165, -110, -4924},
    {ItemCodeBase + 9, 9944, -408, -4927},
    {ItemCodeBase + 11, 5740, -1808, -3559},
    {ItemCodeBase + 3, 1188, -1510, -9360},
    {ItemCodeBase + 57, 13335, -412, -4248},
    {ItemCodeBase + 57, 13295, -412, -4248},
};

DATA_SECTION StagePickup pickupStage0_22[] = {
    {ItemCodeBase + 48, 11160, -400, -4965},
    {ItemCodeBase + 48, 4412, -1400, -1560},
    {ItemCodeBase + 3, 4899, -1800, -2746},
    {ItemCodeBase + 48, 3377, -1800, -2800},
    {ItemCodeBase + 3, 3249, -1510, -9375},
    {ItemCodeBase + 57, 5720, -1800, -3559},
    {ItemCodeBase + 57, 5760, -1800, -3559},
};

DATA_SECTION StagePickup pickupStage2_20[] = {
    {ItemCodeBase + 3, 5200, -940, -2360},
    {ItemCodeBase + 9, 1469, -118, -3959},
    {ItemCodeBase + 48, 2390, -160, -1739},
    {ItemCodeBase + 46, 2348, -160, -1787},
    {ItemCodeBase + 46, 2744, -710, -1803},
    {ItemCodeBase + 3, 1570, -120, -6250},
    {ItemCodeBase + 3, 3639, -123, -423},
    {ItemCodeBase + 57, 1560, -710, -6520},
    {ItemCodeBase + 57, 1560, -710, -6620},
    {ItemCodeBase + 57, 1250, -110, -1240},
};

DATA_SECTION StagePickup pickupStage2_21[] = {
    {ItemCodeBase + 3, 425, -720, -5548},
    {ItemCodeBase + 3, 1191, -825, -2882},
    {ItemCodeBase + 9, 3430, -116, -2157},
    {ItemCodeBase + 48, 2753, -710, -1804},
    {ItemCodeBase + 57, 840, -110, -6362},
    {ItemCodeBase + 57, 800, -110, -6362},
    {ItemCodeBase + 57, 6440, -133, -970},
    {ItemCodeBase + 57, 6400, -133, -970},
};

DATA_SECTION StagePickup pickupStage2_22[] = {
    {ItemCodeBase + 3, 1537, -720, -6628},
    {ItemCodeBase + 48, 2641, -110, -4080},
    {ItemCodeBase + 46, 1130, -816, -2724},
    {ItemCodeBase + 48, 1639, -710, -1695},
    {ItemCodeBase + 48, 2868, -710, -1554},
    {ItemCodeBase + 9, 2620, -789, -3296},
    {ItemCodeBase + 3, 1778, -744, -2268},
    {ItemCodeBase + 57, 3219, -110, -2924},
    {ItemCodeBase + 57, 3259, -110, -2924},
};

DATA_SECTION StagePickup pickupStage3_20[] = {
    {ItemCodeBase + 49, 15314, -499, -4988},
    {ItemCodeBase + 3, 5071, -1115, -2110},
    {ItemCodeBase + 48, 6180, -500, -10204},
    {ItemCodeBase + 11, 16956, -998, -4260},
    {ItemCodeBase + 9, 5072, -150, -6813},
    {ItemCodeBase + 57, 6360, -1068, -4630},
    {ItemCodeBase + 57, 6360, -1068, -4730},
    {ItemCodeBase + 57, 5460, -1068, -3840},
    {ItemCodeBase + 57, 6150, -1068, -4190},
};

DATA_SECTION StagePickup pickupStage3_21[] = {
    {ItemCodeBase + 49, 15314, -499, -4988},
    {ItemCodeBase + 14, 4551, -510, -10004},
    {ItemCodeBase + 48, 6180, -500, -10204},
    {ItemCodeBase + 11, 5357, -850, -7513},
    {ItemCodeBase + 48, 5420, -1049, -2639},
    {ItemCodeBase + 3, 7734, -1103, -2475},
    {ItemCodeBase + 9, 6376, -1076, -4724},
    {ItemCodeBase + 11, 16524, -498, -4271},
    {ItemCodeBase + 57, 6150, -1068, -4190},
    {ItemCodeBase + 57, 10052, -1047, -2504},
    {ItemCodeBase + 57, 16613, -490, -3725},
};

DATA_SECTION StagePickup pickupStage3_22[] = {
    {ItemCodeBase + 49, 15314, -499, -4988},
    {ItemCodeBase + 48, 3536, -451, -10083},
    {ItemCodeBase + 11, 4832, -508, -9773},
    {ItemCodeBase + 9, 4832, -508, -9803},
    {ItemCodeBase + 48, 7053, -451, -7526},
    {ItemCodeBase + 3, 4757, -250, -6339},
    {ItemCodeBase + 9, 7722, -1100, -2392},
    {ItemCodeBase + 48, 6552, -1073, -2280},
    {ItemCodeBase + 48, 9136, -1048, -5915},
    {ItemCodeBase + 3, 16531, -500, -4100},
    {ItemCodeBase + 11, 16948, -1468, -4174},
    {ItemCodeBase + 57, 15444, -990, -3680},
    {ItemCodeBase + 57, 4924, -250, -6169},
    {ItemCodeBase + 57, 4964, -250, -6169},
    {ItemCodeBase + 57, 6360, -1068, -4630},
};

DATA_SECTION StagePickup pickupStage4_20[] = {
    {ItemCodeBase + 49, 10354, -3683, -11865},
    {ItemCodeBase + 3, 11646, -4016.5f, -9831},
    {ItemCodeBase + 9, 12415, -3250, -10559},
    {ItemCodeBase + 3, 14419, -3186, -8953},
    {ItemCodeBase + 11, 13460, -3644, -8546},
};

DATA_SECTION StagePickup pickupStage4_21[] = {
    {ItemCodeBase + 49, 10354, -3683, -11865},
    {ItemCodeBase + 11, 7164, -4914, -11105},
    {ItemCodeBase + 9, 9575, -3722, -11388},
    {ItemCodeBase + 57, 11329, -3700, -11177},
    {ItemCodeBase + 57, 11279, -3700, -11177},
};

DATA_SECTION StagePickup pickupStage4_22[] = {
    {ItemCodeBase + 49, 10354, -3683, -11865},
    {ItemCodeBase + 3, 10155, -3715, -9960},
    {ItemCodeBase + 48, 11690, -3712, -11408},
    {ItemCodeBase + 48, 12737, -3239, -10245},
    {ItemCodeBase + 48, 13432, -3174, -8273},
    {ItemCodeBase + 9, 10658, -3951, -6514},
    {ItemCodeBase + 57, 11803, -4004, -9679},
    {ItemCodeBase + 57, 11843, -4004, -9679},
};

DATA_SECTION StagePickup pickupStage5_20[] = {
    {ItemCodeBase + 3, 5684, -308.5f, -15065},
    {ItemCodeBase + 9, 210, -1208, -12767},
    {ItemCodeBase + 3, 8980, -610.5f, -11463},
    {ItemCodeBase + 11, 4963, -1204, -11347},
    {ItemCodeBase + 9, 8894, -7, -5688},
};

DATA_SECTION StagePickup pickupStage5_21[] = {
    {ItemCodeBase + 3, 4031, -1214, -16204},
    {ItemCodeBase + 3, 8980, -610.5f, -11463},
    {ItemCodeBase + 11, 7007, -906, -5756},
};

DATA_SECTION StagePickup pickupStage5_22[] = {
    {ItemCodeBase + 48, 3665, -1200, -10227},
    {ItemCodeBase + 11, 3507, -1212, -14278},
    {ItemCodeBase + 9, 3984, -1212, -16230},
    {ItemCodeBase + 48, 3980, -1204, -14991},
    {ItemCodeBase + 48, 5209, -1204, -12249},
    {ItemCodeBase + 3, 7950, -722, -9661},
};

DATA_SECTION StagePickup pickupStage6_20[] = {
    {ItemCodeBase + 3, 1308, -2708.5f, -1777},
    {ItemCodeBase + 3, 5332, -2708.5f, -1984},
    {ItemCodeBase + 11, 7012, -2705, -3824},
    {ItemCodeBase + 9, 2110, -2706, -2168},
    {ItemCodeBase + 57, 5740, -3308, -1030},
    {ItemCodeBase + 57, 5790, -3308, -1030},
};

DATA_SECTION StagePickup pickupStage6_21[] = {
    {ItemCodeBase + 4, 1427, -5146, -2200},
    {ItemCodeBase + 11, 4567, -2709, -3614},
    {ItemCodeBase + 4, 2143, -2713, -2203},
    {ItemCodeBase + 57, 3375, -3300, -1102},
};

DATA_SECTION StagePickup pickupStage6_22[] = {
    {ItemCodeBase + 9, 1885, -5983, -1270},
    {ItemCodeBase + 4, 5251, -4499, -3901},
    {ItemCodeBase + 3, 4941, -4605, -699},
    {ItemCodeBase + 14, 5402, -2703, -2452},
    {ItemCodeBase + 48, 3889, -2703, -1582},
    {ItemCodeBase + 48, 1921, -3308, -2975},
    {ItemCodeBase + 4, 3006, -3304, -1135},
    {ItemCodeBase + 3, 7064, -2712, -3709},
    {ItemCodeBase + 57, 2159, -2705, -2179},
    {ItemCodeBase + 57, 2119, -2705, -2179},
    {ItemCodeBase + 57, 2159, -2705, -2119},
};

DATA_SECTION StagePickup pickupStage29_20[] = {
    {ItemCodeBase + 3, 12700, -1312, -2800},
    {ItemCodeBase + 9, 9550, -1505, -3060},
    {ItemCodeBase + 57, 2620, -1245, -6600},
};

DATA_SECTION StagePickup pickupStage29_21[] = {
    {ItemCodeBase + 3, 12700, -1309, -2800},
    {ItemCodeBase + 11, 10550, -1605, -4450},
    {ItemCodeBase + 57, 6610, -1210, -3320},
    {ItemCodeBase + 3, 500, -1210, -6700},
};

DATA_SECTION StagePickup pickupStage29_22[] = {
    {ItemCodeBase + 3, 8500, -1109, -500},
    {ItemCodeBase + 9, 7810, -1309, -3850},
    {ItemCodeBase + 57, 12740, -1304, -2840},
    {ItemCodeBase + 3, 4690, -1210, -4310},
    {ItemCodeBase + 57, 3140, -1300, -5830},
};

DATA_SECTION StagePickup pickupStage30_20[] = {
    {ItemCodeBase + 57, 7660, -1661, -7460},
    {ItemCodeBase + 57, 7700, -1661, -7460},
    {ItemCodeBase + 3, 6480, -1710, -780},
    {ItemCodeBase + 11, 660, -1009, -710},
};

DATA_SECTION StagePickup pickupStage30_21[] = {
    {ItemCodeBase + 57, 2300, -1306, -5700},
    {ItemCodeBase + 3, 2520, -1215, -6470},
    {ItemCodeBase + 3, 3240, -1732, -1450},
    {ItemCodeBase + 11, 130, -1009, -820},
};

DATA_SECTION StagePickup pickupStage30_22[] = {
    {ItemCodeBase + 57, 1720, -1580, -1138},
    {ItemCodeBase + 3, 5200, -1310, -10700},
    {ItemCodeBase + 3, 2260, -1010, -4060},
    {ItemCodeBase + 9, 4300, -1310, -600},
};

DATA_SECTION StagePickup pickupStage10_00[] = {
    {ItemCodeBase + 9, 2223, -1208, -2888},
    {ItemCodeBase + 11, 472, -1507, -1351},
    {ItemCodeBase + 3, 4043, -967, -2412},
    {ItemCodeBase + 5, 2167, -505, -4686},
    {ItemCodeBase + 9, 952, -1010, -3298},
    {ItemCodeBase + 3, 1736, -308, -1736},
    {ItemCodeBase + 9, 5374, -705, -1600},
    {ItemCodeBase + 11, 54, -1010, -2411},
};

DATA_SECTION StagePickup pickupStage16_00[] = {
    {ItemCodeBase + 3, 12666, -115, -5362},
};

DATA_SECTION StagePickup pickupStage23_00[] = {
    {ItemCodeBase + 51, 1200, -300, -300},
    {ItemCodeBase + 51, 200, -300, -2400},
    {ItemCodeBase + 51, 2300, -300, -2700},
    {ItemCodeBase + 51, 3300, -605, -4100},
    {ItemCodeBase + 51, 4300, -300, -4300},
};

DATA_SECTION StagePickup pickupStage24_00[] = {
    {ItemCodeBase + 3, 2400, -810, -4150},
    {ItemCodeBase + 10, 2390, -502, -4990},
    {ItemCodeBase + 10, 2400, -502, -4890},
    {ItemCodeBase + 10, 2400, -502, -4790},
    {ItemCodeBase + 10, 2390, -502, -4690},
};

DATA_SECTION StagePickup pickupStage28_00[] = {
    {ItemCodeBase + 9, 10830, -1060, -5591},
    {ItemCodeBase + 11, 13925, -410, -7168},
    {ItemCodeBase + 3, 11584, -410, -3203},
};

DATA_SECTION StagePickupList pickupLists[127] = {
    // Layout 0, enemy layout 0. Stages 0 to 30
    {6, pickupStage0_00},
    {6, pickupStage1_00},
    {5, pickupStage2_00},
    {8, pickupStage3_00},
    {8, pickupStage4_00},
    {6, pickupStage5_00},
    {10, pickupStage6_00},
    {6, pickupStage7_00},
    {5, pickupStage8_00},
    {5, pickupStage9_00},
    {8, pickupStage10_00},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, pickupStage16_00},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {5, pickupStage23_00},
    {5, pickupStage24_00},
    {0, 0},
    {0, 0},
    {0, 0},
    {3, pickupStage28_00},
    {4, pickupStage29_00},
    {4, pickupStage30_00},
    // Layout 0, enemy layout 1. Stages 0 to 9, then 29 and 30
    {6, pickupStage0_01},
    {4, pickupStage1_01},
    {5, pickupStage2_01},
    {6, pickupStage3_01},
    {5, pickupStage4_01},
    {6, pickupStage5_01},
    {6, pickupStage6_01},
    {4, pickupStage7_01},
    {3, pickupStage8_01},
    {4, pickupStage9_01},
    {4, pickupStage29_01},
    {4, pickupStage30_01},
    // Layout 0, enemy layout 2. Stages 0 to 9, then 29 and 30
    {4, pickupStage0_02},
    {4, pickupStage1_02},
    {3, pickupStage2_02},
    {8, pickupStage3_02},
    {8, pickupStage4_02},
    {5, pickupStage5_02},
    {6, pickupStage6_02},
    {3, pickupStage7_02},
    {3, pickupStage8_02},
    {3, pickupStage9_02},
    {3, pickupStage29_02},
    {3, pickupStage30_02},
    // Layout 1, enemy layout 0. Stages 0 to 9, then 29 and 30
    {7, pickupStage0_10},
    {6, pickupStage1_10},
    {7, pickupStage2_10},
    {5, pickupStage3_10},
    {8, pickupStage4_10},
    {11, pickupStage5_10},
    {7, pickupStage6_10},
    {5, pickupStage7_10},
    {5, pickupStage8_10},
    {6, pickupStage9_10},
    {3, pickupStage29_10},
    {3, pickupStage30_10},
    // Layout 1, enemy layout 1. Stages 0 to 9, then 29 and 30
    {3, pickupStage0_11},
    {4, pickupStage1_11},
    {4, pickupStage2_11},
    {6, pickupStage3_11},
    {5, pickupStage4_11},
    {9, pickupStage5_11},
    {5, pickupStage6_11},
    {4, pickupStage7_11},
    {5, pickupStage8_11},
    {5, pickupStage9_11},
    {3, pickupStage29_11},
    {3, pickupStage30_11},
    // Layout 1, enemy layout 2. Stages 0 to 9, then 29 and 30
    {5, pickupStage0_12},
    {7, pickupStage1_12},
    {5, pickupStage2_12},
    {9, pickupStage3_12},
    {6, pickupStage4_12},
    {12, pickupStage5_12},
    {6, pickupStage6_12},
    {5, pickupStage7_12},
    {8, pickupStage8_12},
    {8, pickupStage9_12},
    {2, pickupStage29_12},
    {3, pickupStage30_12},
    // Layout 2, enemy layout 0. Stages 0 to 9, then 29 and 30
    {7, pickupStage0_20},
    {0, 0},
    {10, pickupStage2_20},
    {9, pickupStage3_20},
    {5, pickupStage4_20},
    {5, pickupStage5_20},
    {6, pickupStage6_20},
    {0, 0},
    {0, 0},
    {0, 0},
    {3, pickupStage29_20},
    {4, pickupStage30_20},
    // Layout 2, enemy layout 1. Stages 0 to 9, then 29 and 30
    {6, pickupStage0_21},
    {0, 0},
    {8, pickupStage2_21},
    {11, pickupStage3_21},
    {5, pickupStage4_21},
    {3, pickupStage5_21},
    {4, pickupStage6_21},
    {0, 0},
    {0, 0},
    {0, 0},
    {4, pickupStage29_21},
    {4, pickupStage30_21},
    // Layout 2, enemy layout 2. Stages 0 to 9, then 29 and 30
    {7, pickupStage0_22},
    {0, 0},
    {9, pickupStage2_22},
    {15, pickupStage3_22},
    {8, pickupStage4_22},
    {6, pickupStage5_22},
    {11, pickupStage6_22},
    {0, 0},
    {0, 0},
    {0, 0},
    {5, pickupStage29_22},
    {4, pickupStage30_22},
};

DATA_SECTION StageBundle bundleStage0_00[] = {
    {ItemCodeBase + 22, 1, 10770, -1323, -2348},
    {ItemCodeBase + 53, 1, 4485, -1889, -2847},
};

DATA_SECTION StageBundle bundleStage0_01[] = {
    {ItemCodeBase + 22, 1, 9356, -1005, -1574},
    {ItemCodeBase + 53, 1, 5108, -2107, -4542},
    {ItemCodeBase + 12, 1, 10842, -100, -5950},
};

DATA_SECTION StageBundle bundleStage0_02[] = {
    {ItemCodeBase + 22, 1, 9805, -1005, -151},
    {ItemCodeBase + 53, 1, 1215, -1413, -8436},
    {ItemCodeBase + 10, 1, 9196, -452, -4717},
    {ItemCodeBase + 14, 2, 9236, -452, -4717},
};

DATA_SECTION StageBundle bundleStage1_00[] = {
    {ItemCodeBase + 3, 1, 4487, -1505, -18374},
    {ItemCodeBase + 53, 1, 9772, -1917, -13168},
};

DATA_SECTION StageBundle bundleStage1_01[] = {
    {ItemCodeBase + 3, 1, 9766, -1922, -12907},
    {ItemCodeBase + 53, 1, 4742, -875, -22130},
    {ItemCodeBase + 53, 1, 13344, -2202, -8640},
};

DATA_SECTION StageBundle bundleStage1_02[] = {
    {ItemCodeBase + 3, 1, 14722, -2199, -11507},
    {ItemCodeBase + 14, 2, 5522, -1198, -21239},
    {ItemCodeBase + 46, 2, 7166, -956, -22796},
    {ItemCodeBase + 53, 1, 8898, -1198, -13443},
    {ItemCodeBase + 48, 1, 9057, -2209, -10007},
};

DATA_SECTION StageBundle bundleStage2_00[] = {
    {ItemCodeBase + 22, 1, 1809, -115, -5972},
    {ItemCodeBase + 53, 2, 3119, -157, -3200},
};

DATA_SECTION StageBundle bundleStage2_01[] = {
    {ItemCodeBase + 22, 1, 2606, -115, -2380},
    {ItemCodeBase + 53, 1, 1812, -108, -5939},
    {ItemCodeBase + 53, 2, 2667, -708, -2717},
};

DATA_SECTION StageBundle bundleStage2_02[] = {
    {ItemCodeBase + 22, 1, 2180, -360, -3279},
    {ItemCodeBase + 48, 2, 2405, -184, -4322},
    {ItemCodeBase + 53, 3, 980, -108, -1574},
    {ItemCodeBase + 10, 1, 5195.5f, -930, -1873},
    {ItemCodeBase + 46, 2, 2926, -708, -1824},
};

DATA_SECTION StageBundle bundleStage3_00[] = {
    {ItemCodeBase + 22, 1, 15210, -490, -3493},
    {ItemCodeBase + 53, 1, 5145, -696, -6844},
    {ItemCodeBase + 48, 1, 7471, -451, -6839},
    {ItemCodeBase + 48, 1, 16030, -990, -3408},
};

DATA_SECTION StageBundle bundleStage3_01[] = {
    {ItemCodeBase + 22, 1, 15116, -1000, -4802},
    {ItemCodeBase + 5, 4, 879, -460, -11850},
    {ItemCodeBase + 48, 2, 5956, -498, -9187},
    {ItemCodeBase + 41, 1, 6092, -1059, -5131},
    {ItemCodeBase + 48, 1, 15565, -990, -3908},
};

DATA_SECTION StageBundle bundleStage3_02[] = {
    {ItemCodeBase + 22, 1, 7727, -1093, -2472},
    {ItemCodeBase + 5, 4, 5500, -1061, -3863},
    {ItemCodeBase + 48, 2, 16322, -457, -2877},
};

DATA_SECTION StageBundle bundleStage4_00[] = {
    {ItemCodeBase + 22, 1, 9561, -3707, -12006},
    {ItemCodeBase + 3, 2, 9188, -5785, -6473},
    {ItemCodeBase + 46, 2, 8895, -6098, -8373},
    {ItemCodeBase + 5, 3, 7142, -5654, -8892},
    {ItemCodeBase + 5, 2, 8843, -5651, -9657},
    {ItemCodeBase + 5, 2, 9746, -5819, -8394},
    {ItemCodeBase + 5, 2, 4963, -5364, -6456},
};

DATA_SECTION StageBundle bundleStage4_01[] = {
    {ItemCodeBase + 22, 1, 3546, -5356, -13088},
    {ItemCodeBase + 30, 1, 1335, -5372, -17051},
    {ItemCodeBase + 14, 3, 4000, -5358, -5942},
    {ItemCodeBase + 10, 1, 7097, -5657, -9079},
    {ItemCodeBase + 46, 2, 7991, -5784, -6288},
    {ItemCodeBase + 3, 2, 7327, -4906, -12189},
    {ItemCodeBase + 48, 2, 14155, -3181, -10146},
    {ItemCodeBase + 5, 2, 5757, -5064, -13409},
    {ItemCodeBase + 5, 2, 6300, -5600, -10188},
    {ItemCodeBase + 48, 1, 4920, -5050, -8396},
    {ItemCodeBase + 5, 2, 9725, -5804, -8235},
    {ItemCodeBase + 5, 2, 8113, -5659, -10208},
};

DATA_SECTION StageBundle bundleStage4_02[] = {
    {ItemCodeBase + 22, 1, 2406, -5954, -16057},
    {ItemCodeBase + 53, 1, 5097, -5048, -8052},
    {ItemCodeBase + 14, 2, 7316, -4906, -12210},
    {ItemCodeBase + 30, 1, 12908, -3171, -8763},
    {ItemCodeBase + 12, 1, 14471, -3174, -8941},
};

DATA_SECTION StageBundle bundleStage5_00[] = {
    {ItemCodeBase + 3, 1, 8991, -301, -7894},
    {ItemCodeBase + 53, 1, 8386, -900, -12584},
};

DATA_SECTION StageBundle bundleStage5_01[] = {
    {ItemCodeBase + 46, 2, 8674, -299, -14491},
    {ItemCodeBase + 14, 3, 2944, -1798, -4799},
    {ItemCodeBase + 53, 1, 8574, 3, -11465},
    {ItemCodeBase + 12, 2, 3513, -1202, -14290},
};

DATA_SECTION StageBundle bundleStage5_02[] = {
    {ItemCodeBase + 30, 1, 198, -1200, -12842},
    {ItemCodeBase + 53, 1, 8490, -298, -6354},
    {ItemCodeBase + 48, 2, 8792, -599, -13619},
    {ItemCodeBase + 46, 1, 3977, -1202, -16207},
    {ItemCodeBase + 3, 1, 186, -600, -14514},
};

DATA_SECTION StageBundle bundleStage6_00[] = {
    {ItemCodeBase + 3, 1, 5404, -4500, -4613},
    {ItemCodeBase + 36, 1, 5683, -3313, -1197},
    {ItemCodeBase + 5, 5, 4467, -2702, -3560},
    {ItemCodeBase + 53, 1, 5626, -3309, -1162},
};

DATA_SECTION StageBundle bundleStage6_01[] = {
    {ItemCodeBase + 46, 2, 8011, -3332, -5511},
    {ItemCodeBase + 36, 1, 5683, -3313, -1197},
    {ItemCodeBase + 48, 2, 8805, -2098, -8259},
    {ItemCodeBase + 53, 1, 4205, -3361, -5790},
    {ItemCodeBase + 7, 1, 5626, -3309, -1162},
    {ItemCodeBase + 2, 1, 2096, -2703, -2204},
};

DATA_SECTION StageBundle bundleStage6_02[] = {
    {ItemCodeBase + 4, 2, 4496, -2702, -3566},
    {ItemCodeBase + 36, 1, 5683, -3313, -1197},
    {ItemCodeBase + 46, 2, 7071, -2700, -4420},
    {ItemCodeBase + 53, 1, 5885, -1956, -7119},
    {ItemCodeBase + 5, 5, 4768, -3511, -1522},
    {ItemCodeBase + 14, 2, 4874, -4497, -4410},
};

DATA_SECTION StageBundle bundleStage7_00[] = {
    {ItemCodeBase + 3, 1, 3498, -950, -788},
    {ItemCodeBase + 45, 1, 874, -3750, -3184},
    {ItemCodeBase + 53, 1, 1187, -1750, -4185},
};

DATA_SECTION StageBundle bundleStage7_01[] = {
    {ItemCodeBase + 30, 1, 3436, -1750, -3713},
    {ItemCodeBase + 45, 1, 874, -3750, -3184},
    {ItemCodeBase + 53, 1, 815, -2201, -2405},
};

DATA_SECTION StageBundle bundleStage7_02[] = {
    {ItemCodeBase + 3, 1, 1316, -2650, -4434},
    {ItemCodeBase + 45, 1, 874, -3750, -3184},
    {ItemCodeBase + 53, 1, 1993, -648, -2689},
    {ItemCodeBase + 48, 2, 2566, -1248, -4420},
    {ItemCodeBase + 53, 1, 3213, -1248, -4539},
    {ItemCodeBase + 2, 1, 949, -3748, -2925},
};

DATA_SECTION StageBundle bundleStage8_00[] = {
    {ItemCodeBase + 3, 1, 6093, -600, -10618},
    {ItemCodeBase + 5, 5, 9345, -1300, -10503},
};

DATA_SECTION StageBundle bundleStage8_01[] = {
    {ItemCodeBase + 14, 2, 4065, -3500, -1080},
    {ItemCodeBase + 5, 5, 14073, -1598, -8211},
    {ItemCodeBase + 48, 2, 7575, -3001, -2837},
    {ItemCodeBase + 53, 1, 645, -2200, -9464},
};

DATA_SECTION StageBundle bundleStage8_02[] = {
    {ItemCodeBase + 3, 1, 7729, -2461, -2494},
    {ItemCodeBase + 53, 1, 14229, -1598, -8259},
    {ItemCodeBase + 48, 2, 8776, -1327, -6088},
    {ItemCodeBase + 10, 1, 7056, -175, -10664},
    {ItemCodeBase + 5, 3, 7582, -3156, -1781},
};

DATA_SECTION StageBundle bundleStage9_00[] = {
    {ItemCodeBase + 3, 1, 9002, -1750, -8835},
    {ItemCodeBase + 53, 1, 1680, -3450, -6950},
};

DATA_SECTION StageBundle bundleStage9_01[] = {
    {ItemCodeBase + 3, 1, 6883, -3050, -9295},
    {ItemCodeBase + 48, 2, 11335, -548, -13060},
    {ItemCodeBase + 41, 1, 11216, -1347, -10636},
};

DATA_SECTION StageBundle bundleStage9_02[] = {
    {ItemCodeBase + 3, 1, 10593, -1150, -12624},
    {ItemCodeBase + 30, 1, 9153, -1450, -6674},
    {ItemCodeBase + 41, 1, 6852, -3050, -9150},
    {ItemCodeBase + 46, 2, 4750, -2248, -11295},
    {ItemCodeBase + 53, 1, 3142, -3150, -9497},
};

DATA_SECTION StageBundle bundleStage29_00[] = {
    {ItemCodeBase + 53, 2, 1020, -1110, -3010},
    {ItemCodeBase + 2, 1, 4000, -605, -5780},
};

DATA_SECTION StageBundle bundleStage29_01[] = {
    {ItemCodeBase + 10, 1, 6830, -1500, -3100},
    {ItemCodeBase + 3, 1, 1300, -1110, -4300},
};

DATA_SECTION StageBundle bundleStage29_02[] = {
    {ItemCodeBase + 12, 1, 3500, -1305, -6300},
    {ItemCodeBase + 7, 1, 11760, -1600, -4390},
    {ItemCodeBase + 48, 2, 1560, -1563, -4540},
};

DATA_SECTION StageBundle bundleStage30_00[] = {
    {ItemCodeBase + 7, 2, 8500, -2250, -7550},
    {ItemCodeBase + 22, 1, 9700, -1200, -9300},
};

DATA_SECTION StageBundle bundleStage30_01[] = {
    {ItemCodeBase + 18, 1, 6500, -1707, -803},
    {ItemCodeBase + 7, 2, 9360, -1200, -9850},
};

DATA_SECTION StageBundle bundleStage30_02[] = {
    {ItemCodeBase + 53, 4, 150, -1009, -1000},
    {ItemCodeBase + 30, 1, 5900, -1899, -1800},
    {ItemCodeBase + 3, 1, 8050, -2861, -7700},
};

DATA_SECTION StageBundle bundleStage0_10[] = {
    {ItemCodeBase + 22, 1, 4935, -1962, -2502},
    {ItemCodeBase + 5, 3, 3297, -1500, -7252},
    {ItemCodeBase + 5, 2, 4586, -1800, -3515},
    {ItemCodeBase + 5, 2, 1263, -1500, -7783},
    {ItemCodeBase + 5, 3, 12558, -100, -6146},
    {ItemCodeBase + 5, 2, 13780, -400, -6977},
};

DATA_SECTION StageBundle bundleStage0_11[] = {
    {ItemCodeBase + 22, 1, 4603, -1405, -1560},
    {ItemCodeBase + 53, 1, 187, -1498, -11276},
    {ItemCodeBase + 46, 2, 5583, -1798, -2425},
    {ItemCodeBase + 48, 2, 12648, -398, -4179},
    {ItemCodeBase + 5, 2, 3079, -1500, -7251},
    {ItemCodeBase + 5, 2, 4936, -1962, -2510},
    {ItemCodeBase + 5, 2, 12932, -100, -6150},
};

DATA_SECTION StageBundle bundleStage0_12[] = {
    {ItemCodeBase + 22, 1, 10981, -1323, -692},
    {ItemCodeBase + 5, 3, 3122, -1500, -7264},
    {ItemCodeBase + 46, 2, 7752, -2220, -704},
    {ItemCodeBase + 10, 1, 9432, -896, -2737},
};

DATA_SECTION StageBundle bundleStage1_10[] = {
    {ItemCodeBase + 22, 1, 13470, -2202, -8642},
    {ItemCodeBase + 53, 1, 11600, -1931, -12228},
    {ItemCodeBase + 5, 3, 7211, -1207, -17867},
    {ItemCodeBase + 46, 2, 14703, -2198, -11450},
};

DATA_SECTION StageBundle bundleStage1_11[] = {
    {ItemCodeBase + 22, 1, 7319.2f, -908, -23386.7f},
    {ItemCodeBase + 5, 4, 5238, -1642, -17526},
    {ItemCodeBase + 53, 1, 9567, -1901, -14443},
    {ItemCodeBase + 12, 1, 13330, -1898, -13517},
};

DATA_SECTION StageBundle bundleStage1_12[] = {
    {ItemCodeBase + 22, 1, 9752, -2219, -11469},
    {ItemCodeBase + 53, 1, 9295, -1200, -14939},
    {ItemCodeBase + 5, 3, 8928, -1878, -10378},
};

DATA_SECTION StageBundle bundleStage2_10[] = {
    {ItemCodeBase + 22, 1, 981, -115, -1396},
    {ItemCodeBase + 12, 2, 1772, -169, -6302},
};

DATA_SECTION StageBundle bundleStage2_11[] = {
    {ItemCodeBase + 22, 1, 1170, -815, -2683},
    {ItemCodeBase + 53, 1, 3134, -155, -2963},
    {ItemCodeBase + 5, 3, 1305, -108, -2353},
    {ItemCodeBase + 7, 1, 1775, -732, -2271},
};

DATA_SECTION StageBundle bundleStage2_12[] = {
    {ItemCodeBase + 22, 1, 1778, -734, -2269},
    {ItemCodeBase + 5, 3, 2168, -108, -2165},
    {ItemCodeBase + 12, 1, 1495, -108, -2534},
    {ItemCodeBase + 5, 2, 2905, -110, -1521},
    {ItemCodeBase + 5, 2, 1585, -791, -1267},
    {ItemCodeBase + 3, 1, 1585, -791, -1267},
};

DATA_SECTION StageBundle bundleStage3_10[] = {
    {ItemCodeBase + 22, 1, 4761, -368, -6164},
    {ItemCodeBase + 3, 1, 15479, -990, -3081},
    {ItemCodeBase + 5, 4, 3320, -451, -11383},
    {ItemCodeBase + 48, 1, 4324, -451, -9329},
    {ItemCodeBase + 48, 1, 6808, -1049, -6523},
};

DATA_SECTION StageBundle bundleStage3_11[] = {
    {ItemCodeBase + 22, 1, 6678, -1112, -2092},
    {ItemCodeBase + 5, 4, 5374, -1343, -7263},
    {ItemCodeBase + 48, 2, 4540, -498, -9925},
    {ItemCodeBase + 41, 1, 6382, -1066, -4234},
    {ItemCodeBase + 48, 1, 6048, -22, -5326},
};

DATA_SECTION StageBundle bundleStage3_12[] = {
    {ItemCodeBase + 22, 1, 15555, -990, -3661},
    {ItemCodeBase + 5, 4, 4131, -498, -10244},
    {ItemCodeBase + 41, 1, 6101, -1066, -5081},
};

DATA_SECTION StageBundle bundleStage4_10[] = {
    {ItemCodeBase + 14, 2, 9660, -5812, -8387},
    {ItemCodeBase + 5, 3, 5613, -5651, -10199},
    {ItemCodeBase + 5, 2, 3928, -5350, -6542},
    {ItemCodeBase + 5, 2, 7168, -5652, -8909},
    {ItemCodeBase + 5, 2, 8852, -5651, -9635},
};

DATA_SECTION StageBundle bundleStage4_11[] = {
    {ItemCodeBase + 3, 1, 9044, -5785, -6469},
    {ItemCodeBase + 12, 2, 6462, -5345, -6128},
    {ItemCodeBase + 53, 1, 7535, -4900, -11092},
    {ItemCodeBase + 46, 2, 15085, -2845, -8722},
    {ItemCodeBase + 5, 1, 5769, -5265, -11152},
    {ItemCodeBase + 5, 2, 4173, -5425, -9631},
    {ItemCodeBase + 5, 2, 5219, -5050, -9616},
    {ItemCodeBase + 5, 2, 9605, -5811, -8423},
    {ItemCodeBase + 5, 2, 8874, -5647, -10160},
    {ItemCodeBase + 5, 3, 8837, -5652, -9653},
};

DATA_SECTION StageBundle bundleStage4_12[] = {
    {ItemCodeBase + 46, 2, 9552, -3707, -11802},
    {ItemCodeBase + 5, 2, 4429, -5437, -10112},
    {ItemCodeBase + 5, 2, 6450, -5650, -9264},
    {ItemCodeBase + 11, 1, 4880, -5030, -7437},
    {ItemCodeBase + 53, 1, 5553, -5358, -6471},
    {ItemCodeBase + 46, 2, 8825, -5652, -9606},
    {ItemCodeBase + 30, 1, 7620, -4899, -11935},
    {ItemCodeBase + 5, 2, 14178, -3156, -9489},
    {ItemCodeBase + 5, 2, 8020, -5790, -6216},
};

DATA_SECTION StageBundle bundleStage5_10[] = {
    {ItemCodeBase + 22, 1, 2255, -900, -13260},
    {ItemCodeBase + 48, 1, 6446, -900, -5715},
    {ItemCodeBase + 48, 2, 3500, -1204, -14308},
};

DATA_SECTION StageBundle bundleStage5_11[] = {
    {ItemCodeBase + 22, 1, 7692, -160, -13538},
    {ItemCodeBase + 46, 2, 4010, -1202, -16186},
    {ItemCodeBase + 9, 2, 8383, -297, -14203},
};

DATA_SECTION StageBundle bundleStage5_12[] = {
    {ItemCodeBase + 22, 1, 8284, -900, -12441},
    {ItemCodeBase + 5, 2, 98, -1204, -12293},
    {ItemCodeBase + 46, 2, 4027, -1202, -16196},
    {ItemCodeBase + 5, 2, 8823, -300, -11865},
    {ItemCodeBase + 10, 1, 7988, -899, -10551},
    {ItemCodeBase + 5, 2, 7786, -300, -7151},
};

DATA_SECTION StageBundle bundleStage6_10[] = {
    {ItemCodeBase + 3, 1, 6499, -3309, -4316},
    {ItemCodeBase + 39, 1, 2083, -2705, -2199},
    {ItemCodeBase + 46, 2, 5084, -3327, -5565},
    {ItemCodeBase + 5, 5, 4503, -3302, -3009},
};

DATA_SECTION StageBundle bundleStage6_11[] = {
    {ItemCodeBase + 3, 1, 2063, -2705, -2228},
    {ItemCodeBase + 39, 1, 2083, -2705, -2199},
    {ItemCodeBase + 46, 2, 7338, -2549, -8580},
    {ItemCodeBase + 30, 1, 8964, -2705, -6156},
    {ItemCodeBase + 48, 1, 5930, -1956, -7340},
    {ItemCodeBase + 2, 2, 3026, -2098, -5534},
    {ItemCodeBase + 5, 3, 4946, -3873, -3297},
};

DATA_SECTION StageBundle bundleStage6_12[] = {
    {ItemCodeBase + 3, 1, 5575, -3308, -1306},
    {ItemCodeBase + 39, 1, 2083, -2705, -2199},
    {ItemCodeBase + 48, 2, 5562, -1958, -7443},
    {ItemCodeBase + 5, 4, 6500, -2700, -4374},
    {ItemCodeBase + 14, 2, 6343, -3300, -3832},
    {ItemCodeBase + 53, 1, 3909, -3312, -1537},
};

DATA_SECTION StageBundle bundleStage7_10[] = {
    {ItemCodeBase + 3, 1, 2145, -4400, -1921},
    {ItemCodeBase + 45, 1, 874, -3750, -3184},
    {ItemCodeBase + 48, 2, 1826, -950, -3110},
};

DATA_SECTION StageBundle bundleStage7_11[] = {
    {ItemCodeBase + 46, 2, 2123, -1600, -6037},
    {ItemCodeBase + 45, 1, 874, -3750, -3184},
    {ItemCodeBase + 53, 1, 1156, -3748, -2934},
    {ItemCodeBase + 53, 1, 1096, -3748, -2934},
    {ItemCodeBase + 14, 2, 1885, -1748, -2896},
};

DATA_SECTION StageBundle bundleStage7_12[] = {
    {ItemCodeBase + 3, 1, 824, -2205, -2435},
    {ItemCodeBase + 45, 1, 874, -3750, -3184},
    {ItemCodeBase + 46, 2, 2202, -1748, -4445},
    {ItemCodeBase + 48, 2, 1879, -353, -4590},
};

DATA_SECTION StageBundle bundleStage8_10[] = {
    {ItemCodeBase + 3, 1, 8539, -1110, -5843},
    {ItemCodeBase + 48, 2, 1516, -2055, -10610},
};

DATA_SECTION StageBundle bundleStage8_11[] = {
    {ItemCodeBase + 14, 2, 7719, -3305, -474},
    {ItemCodeBase + 48, 2, 7026, -1899, -1941},
    {ItemCodeBase + 5, 3, 669, -2200, -8794},
};

DATA_SECTION StageBundle bundleStage8_12[] = {
    {ItemCodeBase + 46, 2, 426, -1998, -6416},
    {ItemCodeBase + 5, 2, 9905, -905, -8889},
    {ItemCodeBase + 5, 3, 7010, -600, -7076},
    {ItemCodeBase + 5, 2, 6606, -3305, -1054},
    {ItemCodeBase + 14, 2, 1705, -1960, -7565},
};

DATA_SECTION StageBundle bundleStage9_10[] = {
    {ItemCodeBase + 4, 2, 12128, -750, -11545},
    {ItemCodeBase + 53, 1, 12730, -900, -9600},
};

DATA_SECTION StageBundle bundleStage9_11[] = {
    {ItemCodeBase + 46, 2, 9310, -1350, -9616},
    {ItemCodeBase + 53, 1, 12119, -748, -11510},
    {ItemCodeBase + 48, 2, 9206, -548, -12863},
    {ItemCodeBase + 4, 1, 1192, -4148, -7333},
};

DATA_SECTION StageBundle bundleStage9_12[] = {
    {ItemCodeBase + 3, 1, 10445, -1650, -9419},
    {ItemCodeBase + 53, 1, 9339, -1049, -8916},
};

DATA_SECTION StageBundle bundleStage29_10[] = {
    {ItemCodeBase + 12, 1, 11760, -1600, -4400},
    {ItemCodeBase + 53, 2, 1020, -1110, -3010},
};

DATA_SECTION StageBundle bundleStage29_11[] = {
    {ItemCodeBase + 3, 1, 4000, -605, -5780},
    {ItemCodeBase + 53, 2, 2500, -1210, -6720},
};

DATA_SECTION StageBundle bundleStage29_12[] = {
    {ItemCodeBase + 12, 1, 12680, -1304, -2500},
    {ItemCodeBase + 8, 3, 3100, -1300, -5830},
    {ItemCodeBase + 3, 1, 8700, -499, -2500},
};

DATA_SECTION StageBundle bundleStage30_10[] = {
    {ItemCodeBase + 12, 1, 2200, -1010, -4050},
    {ItemCodeBase + 53, 1, 3250, -1724, -1550},
    {ItemCodeBase + 22, 1, 8100, -2860, -7500},
};

DATA_SECTION StageBundle bundleStage30_11[] = {
    {ItemCodeBase + 12, 1, 650, -1009, -3170},
    {ItemCodeBase + 53, 2, 5820, -1900, -1620},
    {ItemCodeBase + 3, 1, 2400, -1303, -6200},
};

DATA_SECTION StageBundle bundleStage30_12[] = {
    {ItemCodeBase + 12, 1, 9402, -1510, -9500},
    {ItemCodeBase + 53, 2, 5030, -1203, -5930},
    {ItemCodeBase + 8, 5, 4040, -1400, -2660},
};

DATA_SECTION StageBundle bundleStage0_20[] = {
    {ItemCodeBase + 53, 1, 9400, -460, -4850},
};

DATA_SECTION StageBundle bundleStage0_21[] = {
    {ItemCodeBase + 53, 1, 9850, -1321, -2219},
    {ItemCodeBase + 48, 2, 2984, -1503, -2275},
};

DATA_SECTION StageBundle bundleStage0_22[] = {
    {ItemCodeBase + 53, 1, 9400, -460, -4850},
    {ItemCodeBase + 9, 1, 9446, 2, -7419},
    {ItemCodeBase + 14, 2, 5716, -2109, -4111},
};

DATA_SECTION StageBundle bundleStage2_20[] = {
    {ItemCodeBase + 53, 1, 1665, -110, -6225},
};

DATA_SECTION StageBundle bundleStage2_21[] = {
    {ItemCodeBase + 48, 2, 2878, -108, -4321},
    {ItemCodeBase + 14, 2, 1254, -108, -1232},
    {ItemCodeBase + 46, 2, 1874, -794, -2268},
    {ItemCodeBase + 53, 2, 5855, -488, -1846},
};

DATA_SECTION StageBundle bundleStage2_22[] = {
    {ItemCodeBase + 53, 1, 832, -108, -6385},
    {ItemCodeBase + 53, 1, 1508, -108, -2523},
};

DATA_SECTION StageBundle bundleStage3_20[] = {
    {ItemCodeBase + 6, 5, 4880, -451, -7350},
};

DATA_SECTION StageBundle bundleStage3_21[] = {
    {ItemCodeBase + 6, 5, 5452, -1066, -3822},
};

DATA_SECTION StageBundle bundleStage3_22[] = {
    {ItemCodeBase + 6, 3, 1037, -460, -11779},
    {ItemCodeBase + 48, 2, 6136, -500, -9422},
};

DATA_SECTION StageBundle bundleStage4_20[] = {
    {ItemCodeBase + 53, 1, 13250, -3027, -10983},
};

DATA_SECTION StageBundle bundleStage4_21[] = {
    {ItemCodeBase + 53, 2, 13797, -3178, -8330},
};

DATA_SECTION StageBundle bundleStage4_22[] = {
    {ItemCodeBase + 46, 2, 14442, -3174, -8945},
    {ItemCodeBase + 7, 1, 11335, -3698, -10906},
};

DATA_SECTION StageBundle bundleStage5_20[] = {
    {ItemCodeBase + 53, 1, 2302, -904, -13246},
};

DATA_SECTION StageBundle bundleStage5_21[] = {
    {ItemCodeBase + 53, 1, 4803, -1200, -8731},
    {ItemCodeBase + 14, 2, 2432, -902, -12671},
    {ItemCodeBase + 46, 2, 8261, -898, -12381},
};

DATA_SECTION StageBundle bundleStage5_22[] = {
    {ItemCodeBase + 9, 1, 2694, -1204, -14188},
    {ItemCodeBase + 11, 1, 2694, -1204, -14188},
    {ItemCodeBase + 46, 2, 8456, -900, -12631},
};

// The stage table retains this pointer with a count of zero.
DATA_SECTION StageBundle bundleStage6_20[] = {
    {ItemCodeBase + 53, 1, 5762, -3309, -1221},
};

DATA_SECTION StageBundle bundleStage6_21[] = {
    {ItemCodeBase + 53, 2, 5762, -3303, -1221},
    {ItemCodeBase + 14, 2, 3260, -4596, -2229},
    {ItemCodeBase + 7, 1, 5722, -3303, -1221},
};

DATA_SECTION StageBundle bundleStage6_22[] = {
    {ItemCodeBase + 7, 1, 5762, -3309, -1221},
};

DATA_SECTION StageBundle bundleStage29_20[] = {
    {ItemCodeBase + 3, 1, 3800, -610, -5800},
    {ItemCodeBase + 53, 2, 6580, -1210, -2900},
    {ItemCodeBase + 53, 2, 745, -1200, -6742},
};

DATA_SECTION StageBundle bundleStage29_21[] = {
    {ItemCodeBase + 53, 1, 8500, -1104, -500},
    {ItemCodeBase + 53, 1, 3100, -1300, -5700},
};

DATA_SECTION StageBundle bundleStage29_22[] = {
    {ItemCodeBase + 53, 1, 520, -1210, -6700},
};

DATA_SECTION StageBundle bundleStage30_20[] = {
    {ItemCodeBase + 48, 2, 2560, -1611, -1370},
    {ItemCodeBase + 6, 5, 9400, -1200, -9800},
};

DATA_SECTION StageBundle bundleStage30_21[] = {
    {ItemCodeBase + 48, 2, 5860, -1901, -1680},
    {ItemCodeBase + 6, 5, 9850, -1203, -6640},
};

DATA_SECTION StageBundle bundleStage30_22[] = {
    {ItemCodeBase + 53, 2, 2300, -1303, -6280},
    {ItemCodeBase + 6, 5, 8900, -2860, -8700},
};

DATA_SECTION StageBundle bundleStage13_00[] = {
    {ItemCodeBase + 53, 1, 2153, -1010, -770},
    {ItemCodeBase + 15, 1, 1828, -310, -1730},
    {ItemCodeBase + 53, 1, 109, -305, -3551},
    {ItemCodeBase + 30, 1, 1480, -662, -2496},
    {ItemCodeBase + 53, 1, 1253, -310, -3840},
    {ItemCodeBase + 12, 1, 91, -305, -87},
};

DATA_SECTION StageBundle bundleStage14_00[] = {
    {ItemCodeBase + 30, 1, 5816, -507, -4973},
    {ItemCodeBase + 15, 1, 1686, -507, -1197},
    {ItemCodeBase + 53, 1, 5745, -205, -2294},
    {ItemCodeBase + 53, 1, 4810, -799, -4872},
    {ItemCodeBase + 53, 1, 2230, -501, -5256},
    {ItemCodeBase + 12, 1, 5502, -205, -3247},
};

DATA_SECTION StageBundle bundleStage12_00[] = {
    {ItemCodeBase + 18, 1, 1680, -742, -2368},
    {ItemCodeBase + 11, 1, 900, -339, -509},
    {ItemCodeBase + 30, 2, 768, -116, -3931},
    {ItemCodeBase + 30, 2, 4884, -629, -2960},
    {ItemCodeBase + 15, 1, 1987, -143, -3238},
};

DATA_SECTION StageBundle bundleStage15_00[] = {
    {ItemCodeBase + 18, 1, 1315, -707, -2100},
    {ItemCodeBase + 3, 1, 956, 0, -1064},
    {ItemCodeBase + 53, 1, 286, -106, -2340},
    {ItemCodeBase + 53, 1, 1736, -106, -3256},
    {ItemCodeBase + 53, 1, 3399, -714, -2664},
};

DATA_SECTION StageBundle bundleStage16_00[] = {
    {ItemCodeBase + 7, 1, 13328, -405, -3163},
    {ItemCodeBase + 30, 1, 12160, -105, -4912},
    {ItemCodeBase + 3, 2, 12651, -410, -4178},
    {ItemCodeBase + 30, 1, 13387, -1150, -4737},
};

DATA_SECTION StageBundle bundleStage24_00[] = {
    {ItemCodeBase + 9, 1, 1210, -585, -3690},
    {ItemCodeBase + 48, 2, 2450, -1170, -950},
    {ItemCodeBase + 18, 1, 5300, -200, -2240},
};

DATA_SECTION StageBundle bundleStage28_00[] = {
    {ItemCodeBase + 5, 5, 10050, -700, -4200},
    {ItemCodeBase + 3, 4, 10050, -700, -4050},
};

DATA_SECTION StageBundleList bundleLists[127] = {
    // Layout 0, enemy layout 0. Stages 0 to 30
    {2, bundleStage0_00},
    {2, bundleStage1_00},
    {2, bundleStage2_00},
    {4, bundleStage3_00},
    {7, bundleStage4_00},
    {2, bundleStage5_00},
    {4, bundleStage6_00},
    {3, bundleStage7_00},
    {2, bundleStage8_00},
    {2, bundleStage9_00},
    {0, 0},
    {0, 0},
    {5, bundleStage12_00},
    {6, bundleStage13_00},
    {6, bundleStage14_00},
    {5, bundleStage15_00},
    {4, bundleStage16_00},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {3, bundleStage24_00},
    {0, 0},
    {0, 0},
    {0, 0},
    {2, bundleStage28_00},
    {2, bundleStage29_00},
    {2, bundleStage30_00},
    // Layout 0, enemy layout 1. Stages 0 to 9, then 29 and 30
    {3, bundleStage0_01},
    {3, bundleStage1_01},
    {3, bundleStage2_01},
    {5, bundleStage3_01},
    {12, bundleStage4_01},
    {4, bundleStage5_01},
    {6, bundleStage6_01},
    {3, bundleStage7_01},
    {4, bundleStage8_01},
    {3, bundleStage9_01},
    {2, bundleStage29_01},
    {2, bundleStage30_01},
    // Layout 0, enemy layout 2. Stages 0 to 9, then 29 and 30
    {4, bundleStage0_02},
    {5, bundleStage1_02},
    {5, bundleStage2_02},
    {3, bundleStage3_02},
    {5, bundleStage4_02},
    {5, bundleStage5_02},
    {6, bundleStage6_02},
    {6, bundleStage7_02},
    {5, bundleStage8_02},
    {5, bundleStage9_02},
    {3, bundleStage29_02},
    {3, bundleStage30_02},
    // Layout 1, enemy layout 0. Stages 0 to 9, then 29 and 30
    {6, bundleStage0_10},
    {4, bundleStage1_10},
    {2, bundleStage2_10},
    {5, bundleStage3_10},
    {5, bundleStage4_10},
    {3, bundleStage5_10},
    {4, bundleStage6_10},
    {3, bundleStage7_10},
    {2, bundleStage8_10},
    {2, bundleStage9_10},
    {2, bundleStage29_10},
    {3, bundleStage30_10},
    // Layout 1, enemy layout 1. Stages 0 to 9, then 29 and 30
    {7, bundleStage0_11},
    {4, bundleStage1_11},
    {4, bundleStage2_11},
    {5, bundleStage3_11},
    {10, bundleStage4_11},
    {3, bundleStage5_11},
    {7, bundleStage6_11},
    {5, bundleStage7_11},
    {3, bundleStage8_11},
    {4, bundleStage9_11},
    {2, bundleStage29_11},
    {3, bundleStage30_11},
    // Layout 1, enemy layout 2. Stages 0 to 9, then 29 and 30
    {4, bundleStage0_12},
    {3, bundleStage1_12},
    {6, bundleStage2_12},
    {3, bundleStage3_12},
    {9, bundleStage4_12},
    {6, bundleStage5_12},
    {6, bundleStage6_12},
    {4, bundleStage7_12},
    {5, bundleStage8_12},
    {2, bundleStage9_12},
    {3, bundleStage29_12},
    {3, bundleStage30_12},
    // Layout 2, enemy layout 0. Stages 0 to 9, then 29 and 30
    {1, bundleStage0_20},
    {0, 0},
    {1, bundleStage2_20},
    {1, bundleStage3_20},
    {1, bundleStage4_20},
    {1, bundleStage5_20},
    {0, bundleStage6_20},
    {0, 0},
    {0, 0},
    {0, 0},
    {3, bundleStage29_20},
    {2, bundleStage30_20},
    // Layout 2, enemy layout 1. Stages 0 to 9, then 29 and 30
    {2, bundleStage0_21},
    {0, 0},
    {4, bundleStage2_21},
    {1, bundleStage3_21},
    {1, bundleStage4_21},
    {3, bundleStage5_21},
    {3, bundleStage6_21},
    {0, 0},
    {0, 0},
    {0, 0},
    {2, bundleStage29_21},
    {2, bundleStage30_21},
    // Layout 2, enemy layout 2. Stages 0 to 9, then 29 and 30
    {3, bundleStage0_22},
    {0, 0},
    {2, bundleStage2_22},
    {2, bundleStage3_22},
    {2, bundleStage4_22},
    {3, bundleStage5_22},
    {1, bundleStage6_22},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, bundleStage29_22},
    {2, bundleStage30_22},
};

DATA_SECTION unsigned short bundleChoices[28][5] = {
    {ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 48, ItemCodeBase + 13},
    {ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 48, ItemCodeBase + 48},
    {ItemCodeBase + 9, ItemCodeBase + 48, ItemCodeBase + 48, ItemCodeBase + 13, ItemCodeBase + 13},
    {ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 11},
    {ItemCodeBase + 48, ItemCodeBase + 11, ItemCodeBase + 48, ItemCodeBase + 46, ItemCodeBase + 30},
    {ItemCodeBase + 48, ItemCodeBase + 48, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 3},
    {ItemCodeBase + 3, ItemCodeBase + 3, ItemCodeBase + 48, ItemCodeBase + 48, ItemCodeBase + 46},
    {ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 48, ItemCodeBase + 46, ItemCodeBase + 9},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 48, ItemCodeBase + 5, ItemCodeBase + 5},
    {ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 3, ItemCodeBase + 9},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 9, ItemCodeBase + 5, ItemCodeBase + 48, ItemCodeBase + 23, ItemCodeBase + 18},
    {ItemCodeBase + 10, ItemCodeBase + 23, ItemCodeBase + 11, ItemCodeBase + 23, ItemCodeBase + 18},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 9, ItemCodeBase + 5, ItemCodeBase + 3, ItemCodeBase + 23, ItemCodeBase + 18},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
};

DATA_SECTION unsigned short lateBundleChoices[3][5] = {
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 8, ItemCodeBase + 46, ItemCodeBase + 48},
    {ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 8, ItemCodeBase + 8},
};

DATA_SECTION unsigned short secondChoices[10][5] = {
    {ItemCodeBase + 46, ItemCodeBase + 48, ItemCodeBase + 3, ItemCodeBase + 48, ItemCodeBase + 10},
    {ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 48, ItemCodeBase + 13},
    {ItemCodeBase + 48, ItemCodeBase + 3, ItemCodeBase + 14, ItemCodeBase + 12, ItemCodeBase + 4},
    {ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46},
    {ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 3, ItemCodeBase + 48, ItemCodeBase + 48},
    {ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46},
    {ItemCodeBase + 10, ItemCodeBase + 4, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 12},
    {ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 3, ItemCodeBase + 46, ItemCodeBase + 46},
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 48, ItemCodeBase + 46},
};

DATA_SECTION unsigned short lateSecondChoices[3][5] = {
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 5, ItemCodeBase + 5, ItemCodeBase + 46, ItemCodeBase + 48, ItemCodeBase + 48},
    {ItemCodeBase + 3, ItemCodeBase + 48, ItemCodeBase + 48, ItemCodeBase + 46, ItemCodeBase + 46},
};

DATA_SECTION unsigned short thirdChoices[10][5] = {
    {ItemCodeBase + 6, ItemCodeBase + 6, ItemCodeBase + 6, ItemCodeBase + 48, ItemCodeBase + 46},
    {ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46},
    {ItemCodeBase + 6, ItemCodeBase + 6, ItemCodeBase + 48, ItemCodeBase + 14, ItemCodeBase + 48},
    {ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46},
    {ItemCodeBase + 6, ItemCodeBase + 3, ItemCodeBase + 14, ItemCodeBase + 4, ItemCodeBase + 9},
    {ItemCodeBase + 48, ItemCodeBase + 48, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 3},
    {ItemCodeBase + 48, ItemCodeBase + 48, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 3},
    {ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46},
    {ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46},
    {ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 46},
};

DATA_SECTION unsigned short lateThirdChoices[3][5] = {
    {ItemCodeBase + 10, ItemCodeBase + 3, ItemCodeBase + 11, ItemCodeBase + 9, ItemCodeBase + 5},
    {ItemCodeBase + 46, ItemCodeBase + 46, ItemCodeBase + 48, ItemCodeBase + 48, ItemCodeBase + 48},
    {ItemCodeBase + 48, ItemCodeBase + 48, ItemCodeBase + 48, ItemCodeBase + 46, ItemCodeBase + 46},
};
