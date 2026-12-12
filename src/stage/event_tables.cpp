#include "linkage.h"
#include "mission_event.h"

// Each file has an allocation size per voice setting in 2048-byte sectors.
#define SCENE(id, ja, en, fr, it) \
    {0, #id, {(ja) * 2048, (en) * 2048, (fr) * 2048, 0, 0, (it) * 2048}}

// Rikimaru
DATA_SECTION EventFile sceneRS1D1 = SCENE(RS1D1, 376, 376, 376, 376);
DATA_SECTION EventFile sceneRS1D2 = SCENE(RS1D2, 109, 109, 109, 109);
DATA_SECTION EventFile sceneRS1D3 = SCENE(RS1D3, 350, 350, 350, 350);
DATA_SECTION EventFile sceneRS1D4 = SCENE(RS1D4, 235, 235, 235, 235);
DATA_SECTION EventFile sceneRS2D1 = SCENE(RS2D1, 198, 198, 198, 198);
DATA_SECTION EventFile sceneRS2D2 = SCENE(RS2D2, 211, 211, 211, 211);
DATA_SECTION EventFile sceneRS2D3 = SCENE(RS2D3, 75, 75, 75, 75);
DATA_SECTION EventFile sceneRS3D1 = SCENE(RS3D1, 340, 328, 340, 328);
DATA_SECTION EventFile sceneRS3D2 = SCENE(RS3D2, 570, 570, 570, 570);
DATA_SECTION EventFile sceneRS3D3 = SCENE(RS3D3, 389, 389, 389, 389);
DATA_SECTION EventFile sceneRS4D1 = SCENE(RS4D1, 85, 85, 85, 85);
DATA_SECTION EventFile sceneRS4D2 = SCENE(RS4D2, 27, 27, 0, 0);
DATA_SECTION EventFile sceneRS5D1 = SCENE(RS5D1, 348, 348, 363, 348);
DATA_SECTION EventFile sceneRS5D2 = SCENE(RS5D2, 533, 533, 533, 533);
DATA_SECTION EventFile sceneRS6D1 = SCENE(RS6D1, 635, 635, 635, 635);
DATA_SECTION EventFile sceneRS6D2 = SCENE(RS6D2, 297, 297, 297, 297);
DATA_SECTION EventFile sceneRS6EV1 = SCENE(RS6EV1, 102, 102, 102, 102);
DATA_SECTION EventFile sceneRS7D1 = SCENE(RS7D1, 131, 131, 131, 131);
DATA_SECTION EventFile sceneRS7D2 = SCENE(RS7D2, 123, 123, 123, 123);
DATA_SECTION EventFile sceneRS7D3 = SCENE(RS7D3, 302, 302, 302, 302);
DATA_SECTION EventFile sceneRS8D1 = SCENE(RS8D1, 265, 265, 265, 265);
DATA_SECTION EventFile sceneRS8D2 = SCENE(RS8D2, 363, 363, 363, 363);
DATA_SECTION EventFile sceneRS8D3 = SCENE(RS8D3, 850, 850, 850, 850);
DATA_SECTION EventFile sceneRSE3D1 = SCENE(RSE3D1, 25, 25, 25, 25);
DATA_SECTION EventFile sceneRSE3D2 = SCENE(RSE3D2, 77, 77, 77, 77);
DATA_SECTION EventFile sceneRSE3D3 = SCENE(RSE3D3, 67, 67, 67, 67);
DATA_SECTION EventFile sceneRSE3D4 = SCENE(RSE3D4, 106, 106, 106, 106);
DATA_SECTION EventFile sceneRS17D1 = SCENE(RS17D1, 32, 32, 32, 32);
DATA_SECTION EventFile sceneRS17D2 = SCENE(RS17D2, 71, 71, 71, 71);
DATA_SECTION EventFile sceneRS26D1 = SCENE(RS26D1, 219, 219, 39, 39);
DATA_SECTION EventFile sceneRS26D2 = SCENE(RS26D2, 127, 127, 127, 127);
DATA_SECTION EventFile sceneRS29D1 = SCENE(RS29D1, 127, 127, 0, 0);
DATA_SECTION EventFile sceneRS29D2 = SCENE(RS29D2, 158, 158, 0, 0);
DATA_SECTION EventFile sceneRS29D3 = SCENE(RS29D3, 354, 354, 0, 0);
DATA_SECTION EventFile sceneRS30D1 = SCENE(RS30D1, 188, 188, 0, 0);
DATA_SECTION EventFile sceneRS9D2 = SCENE(RS9D2, 243, 243, 243, 243);
DATA_SECTION EventFile sceneRS9D1A = SCENE(RS9D1A, 373, 373, 373, 373);
DATA_SECTION EventFile sceneRS9D1B = SCENE(RS9D1B, 104, 104, 104, 104);
DATA_SECTION EventFile sceneRS10D1 = SCENE(RS10D1, 160, 160, 160, 160);
DATA_SECTION EventFile sceneRS10D2 = SCENE(RS10D2, 252, 252, 252, 252);
DATA_SECTION EventFile sceneRS10D3 = SCENE(RS10D3, 193, 193, 193, 193);
DATA_SECTION EventFile sceneRS104A = SCENE(RS104A, 445, 445, 445, 445);
DATA_SECTION EventFile sceneRS105A = SCENE(RS105A, 524, 524, 524, 524);
DATA_SECTION EventFile sceneRS104B = SCENE(RS104B, 298, 298, 298, 298);
DATA_SECTION EventFile sceneRS105B = SCENE(RS105B, 730, 729, 730, 730);

DATA_SECTION EventFile *rikimaruClips0[] = {&sceneRS4D1, &sceneRS4D2};
DATA_SECTION EventFile *rikimaruClips1[] = {&sceneRS7D1, &sceneRS7D2, &sceneRS7D3};
DATA_SECTION EventFile *rikimaruClips2[] = {&sceneRS2D3, &sceneRS2D1, &sceneRS2D2};
DATA_SECTION EventFile *rikimaruClips3[] = {&sceneRS1D1, &sceneRS1D2, &sceneRS1D3, &sceneRS1D4};
DATA_SECTION EventFile *rikimaruClips4[] = {&sceneRS3D1, &sceneRS3D2, &sceneRS3D3};
DATA_SECTION EventFile *rikimaruClips5[] = {&sceneRS6D1, &sceneRS6EV1, &sceneRS6D2};
DATA_SECTION EventFile *rikimaruClips6[] = {&sceneRS8D1, &sceneRS8D2, &sceneRS8D3};
DATA_SECTION EventFile *rikimaruClips7[] = {&sceneRS5D1, &sceneRS5D2};
DATA_SECTION EventFile *rikimaruClips8A[] = {&sceneRS9D1A, &sceneRS9D2};
DATA_SECTION EventFile *rikimaruClips9A[] = {&sceneRS10D1, &sceneRS10D2, &sceneRS10D3, &sceneRS104A, &sceneRS105A};
DATA_SECTION EventFile *rikimaruClips16[] = {&sceneRSE3D1, &sceneRSE3D2, &sceneRSE3D3, &sceneRSE3D4};
DATA_SECTION EventFile *rikimaruClips17[] = {&sceneRS17D1, &sceneRS17D2};
DATA_SECTION EventFile *rikimaruClips26[] = {&sceneRS26D1, &sceneRS26D2};
DATA_SECTION EventFile *rikimaruClips29[] = {&sceneRS29D1, &sceneRS29D2, &sceneRS29D3};
DATA_SECTION EventFile *rikimaruClips30[] = {&sceneRS30D1};
DATA_SECTION EventFile *rikimaruClips8B[] = {&sceneRS9D1B, &sceneRS9D2};
DATA_SECTION EventFile *rikimaruClips9B[] = {&sceneRS10D1, &sceneRS10D2, &sceneRS10D3, &sceneRS104B, &sceneRS105B};

DATA_SECTION StageEvents rikimaruStage8A = {2, 2, rikimaruClips8A};
DATA_SECTION StageEvents rikimaruStage8B = {2, 2, rikimaruClips8B};
DATA_SECTION StageEvents rikimaruStage9A = {5, 2, rikimaruClips9A};
DATA_SECTION StageEvents rikimaruStage9B = {5, 2, rikimaruClips9B};

DATA_SECTION StageEvents rikimaruEvents[31] = {
    {2, 1, rikimaruClips0},
    {3, 1, rikimaruClips1},
    {3, 1, rikimaruClips2},
    {4, 1, rikimaruClips3},
    {3, 1, rikimaruClips4},
    {3, 2, rikimaruClips5},
    {3, 2, rikimaruClips6},
    {2, 2, rikimaruClips7},
    {2, 2, rikimaruClips8A},
    {5, 2, rikimaruClips9A},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {4, 2, rikimaruClips16},
    {2, 2, rikimaruClips17},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {2, 2, rikimaruClips26},
    {0, 2, 0},
    {4, 2, rikimaruClips16},
    {3, 2, rikimaruClips29},
    {1, 2, rikimaruClips30},
};

// Ayame
DATA_SECTION EventFile sceneAS1D1 = SCENE(AS1D1, 243, 243, 244, 244);
DATA_SECTION EventFile sceneAS2D1 = SCENE(AS2D1, 841, 841, 841, 841);
DATA_SECTION EventFile sceneAS2D2 = SCENE(AS2D2, 83, 83, 83, 83);
DATA_SECTION EventFile sceneAS2D3 = SCENE(AS2D3, 140, 140, 140, 140);
DATA_SECTION EventFile sceneAS3D1 = SCENE(AS3D1, 343, 342, 343, 343);
DATA_SECTION EventFile sceneAS4D1 = SCENE(AS4D1, 114, 114, 8, 8);
DATA_SECTION EventFile sceneAS5D1 = SCENE(AS5D1, 135, 134, 135, 134);
DATA_SECTION EventFile sceneAS5D2 = SCENE(AS5D2, 345, 345, 345, 345);
DATA_SECTION EventFile sceneAS5D3 = SCENE(AS5D3, 208, 208, 208, 208);
DATA_SECTION EventFile sceneAS5D4 = SCENE(AS5D4, 229, 229, 229, 229);
DATA_SECTION EventFile sceneAS6D1 = SCENE(AS6D1, 194, 194, 194, 194);
DATA_SECTION EventFile sceneAS6D2 = SCENE(AS6D2, 141, 141, 7, 7);
DATA_SECTION EventFile sceneAS6D3 = SCENE(AS6D3, 597, 597, 456, 456);
DATA_SECTION EventFile sceneAS6D4 = SCENE(AS6D4, 140, 140, 140, 140);
DATA_SECTION EventFile sceneAS7D1 = SCENE(AS7D1, 166, 166, 166, 166);
DATA_SECTION EventFile sceneAS7D2 = SCENE(AS7D2, 487, 487, 487, 487);
DATA_SECTION EventFile sceneAS8D1 = SCENE(AS8D1, 244, 244, 5, 5);
DATA_SECTION EventFile sceneAS8D2 = SCENE(AS8D2, 183, 183, 450, 450);
DATA_SECTION EventFile sceneAS8D3 = SCENE(AS8D3, 510, 510, 94, 94);
DATA_SECTION EventFile sceneAS8D4 = SCENE(AS8D4, 94, 94, 0, 0);
DATA_SECTION EventFile sceneAS26D1 = SCENE(AS26D1, 45, 45, 45, 45);
DATA_SECTION EventFile sceneAS29D1 = SCENE(AS29D1, 145, 145, 0, 0);
DATA_SECTION EventFile sceneAS29D2 = SCENE(AS29D2, 415, 415, 0, 0);
DATA_SECTION EventFile sceneAS29D3 = SCENE(AS29D3, 514, 514, 0, 0);
DATA_SECTION EventFile sceneAS30D1 = SCENE(AS30D1, 204, 204, 0, 0);
DATA_SECTION EventFile sceneAS30D2 = SCENE(AS30D2, 404, 404, 0, 0);
DATA_SECTION EventFile sceneAS9D1 = SCENE(AS9D1, 192, 192, 192, 192);
DATA_SECTION EventFile sceneAS9D2A = SCENE(AS9D2A, 284, 284, 284, 284);
DATA_SECTION EventFile sceneAS9D2B = SCENE(AS9D2B, 576, 576, 576, 576);
DATA_SECTION EventFile sceneAS10D1 = SCENE(AS10D1, 357, 357, 357, 357);
DATA_SECTION EventFile sceneAS10D2 = SCENE(AS10D2, 404, 404, 404, 404);
DATA_SECTION EventFile sceneAS103A = SCENE(AS103A, 562, 562, 562, 562);
DATA_SECTION EventFile sceneAS104A = SCENE(AS104A, 502, 502, 502, 502);
DATA_SECTION EventFile sceneAS103B = SCENE(AS103B, 641, 641, 641, 641);

DATA_SECTION EventFile *ayameClips0[] = {&sceneAS5D1, &sceneAS5D2, &sceneAS5D3, &sceneAS5D4};
DATA_SECTION EventFile *ayameClips1[] = {&sceneAS1D1};
DATA_SECTION EventFile *ayameClips2[] = {&sceneAS3D1};
DATA_SECTION EventFile *ayameClips3[] = {&sceneAS2D1, &sceneAS2D2, &sceneAS2D3};
DATA_SECTION EventFile *ayameClips4[] = {&sceneAS8D1, &sceneAS8D2, &sceneAS8D3, &sceneAS8D4};
DATA_SECTION EventFile *ayameClips5[] = {&sceneAS4D1};
DATA_SECTION EventFile *ayameClips6[] = {&sceneAS7D1, &sceneAS7D2};
DATA_SECTION EventFile *ayameClips7[] = {&sceneAS6D1, &sceneAS6D2, &sceneAS6D3, &sceneAS6D4};
DATA_SECTION EventFile *ayameClips8A[] = {&sceneAS9D1, &sceneAS9D2A};
DATA_SECTION EventFile *ayameClips9A[] = {&sceneAS10D1, &sceneAS10D2, &sceneAS103A, &sceneAS104A};
DATA_SECTION EventFile *ayameClips26[] = {&sceneAS26D1};
DATA_SECTION EventFile *ayameClips29[] = {&sceneAS29D1, &sceneAS29D2, &sceneAS29D3};
DATA_SECTION EventFile *ayameClips30[] = {&sceneAS30D1, &sceneAS30D2};
DATA_SECTION EventFile *ayameClips8B[] = {&sceneAS9D1, &sceneAS9D2B};
DATA_SECTION EventFile *ayameClips9B[] = {&sceneAS10D1, &sceneAS10D2, &sceneAS103B};

DATA_SECTION StageEvents ayameStage8A = {2, 2, ayameClips8A};
DATA_SECTION StageEvents ayameStage8B = {2, 2, ayameClips8B};
DATA_SECTION StageEvents ayameStage9A = {4, 2, ayameClips9A};
DATA_SECTION StageEvents ayameStage9B = {3, 2, ayameClips9B};

// Both non-Rikimaru tables declare five clips in stage 16,
// sharing the four-element RSE3 list with Rikimaru.
DATA_SECTION StageEvents ayameEvents[31] = {
    {4, 1, ayameClips0},
    {1, 1, ayameClips1},
    {1, 1, ayameClips2},
    {3, 1, ayameClips3},
    {4, 1, ayameClips4},
    {1, 2, ayameClips5},
    {2, 2, ayameClips6},
    {4, 2, ayameClips7},
    {2, 2, ayameClips8A},
    {4, 2, ayameClips9A},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {5, 2, rikimaruClips16},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {1, 2, ayameClips26},
    {0, 2, 0},
    {0, 2, 0},
    {3, 2, ayameClips29},
    {2, 2, ayameClips30},
};

// Tesshu
DATA_SECTION EventFile sceneTS1D1 = SCENE(TS1D1, 206, 206, 206, 206);
DATA_SECTION EventFile sceneTS1D2 = SCENE(TS1D2, 484, 484, 484, 484);
DATA_SECTION EventFile sceneTS2D1 = SCENE(TS2D1, 83, 83, 83, 83);
DATA_SECTION EventFile sceneTS2D2 = SCENE(TS2D2, 224, 224, 224, 224);
DATA_SECTION EventFile sceneTS3D1 = SCENE(TS3D1, 49, 49, 5, 5);
DATA_SECTION EventFile sceneTS3D2 = SCENE(TS3D2, 194, 194, 194, 194);
DATA_SECTION EventFile sceneTS4D1 = SCENE(TS4D1, 507, 507, 507, 507);
DATA_SECTION EventFile sceneTS5D1 = SCENE(TS5D1, 151, 151, 151, 151);
DATA_SECTION EventFile sceneTS6D1 = SCENE(TS6D1, 526, 526, 526, 526);
DATA_SECTION EventFile sceneTS6D2 = SCENE(TS6D2, 150, 150, 150, 150);
DATA_SECTION EventFile sceneTS6D3 = SCENE(TS6D3, 328, 328, 328, 328);
DATA_SECTION EventFile sceneTS6D4 = SCENE(TS6D4, 609, 609, 609, 609);
DATA_SECTION EventFile sceneTS6D5 = SCENE(TS6D5, 163, 163, 163, 163);
DATA_SECTION EventFile sceneTS29D1 = SCENE(TS29D1, 207, 207, 0, 0);
DATA_SECTION EventFile sceneTS29D2 = SCENE(TS29D2, 102, 102, 0, 0);
DATA_SECTION EventFile sceneTS30D1 = SCENE(TS30D1, 467, 467, 0, 0);
DATA_SECTION EventFile sceneTS30D2 = SCENE(TS30D2, 314, 314, 0, 0);

DATA_SECTION EventFile *tesshuClips0[] = {&sceneTS6D1, &sceneTS6D2, &sceneTS6D3, &sceneTS6D4, &sceneTS6D5};
DATA_SECTION EventFile *tesshuClips2[] = {&sceneTS2D1, &sceneTS2D2};
DATA_SECTION EventFile *tesshuClips3[] = {&sceneTS1D1, &sceneTS1D2};
DATA_SECTION EventFile *tesshuClips4[] = {&sceneTS4D1};
DATA_SECTION EventFile *tesshuClips5[] = {&sceneTS5D1};
DATA_SECTION EventFile *tesshuClips6[] = {&sceneTS3D1, &sceneTS3D2};
DATA_SECTION EventFile *tesshuClips29[] = {&sceneTS29D1, &sceneTS29D2};
DATA_SECTION EventFile *tesshuClips30[] = {&sceneTS30D1, &sceneTS30D2};

DATA_SECTION StageEvents tesshuEvents[31] = {
    {5, 1, tesshuClips0},
    {0, 1, 0},
    {2, 1, tesshuClips2},
    {2, 1, tesshuClips3},
    {1, 1, tesshuClips4},
    {1, 2, tesshuClips5},
    {2, 2, tesshuClips6},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {5, 2, rikimaruClips16},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {0, 2, 0},
    {2, 2, tesshuClips29},
    {2, 2, tesshuClips30},
};

#undef SCENE
