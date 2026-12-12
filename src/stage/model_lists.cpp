#include "linkage.h"
#include "stage_resources.h"

#define END_LIST {RequestEnd, RequestEnd}

DATA_SECTION ModelRequest initialModels[] = {
    {84, 0}, {93, LoadLegacy}, {94, LoadLegacy}, {95, LoadLegacy}, END_LIST
};

DATA_SECTION ModelRequest models00_0[] = {
    {2, 0}, {20, OmitMotion}, {29, 0}, {32, 0}, {33, 0}, {34, 0}, {47, 0}, {69, 0}, {70, 0},
    {71, 0}, {76, 0}, END_LIST
};
DATA_SECTION ModelRequest models00_1[] = {
    {3, 0}, {6, 0}, {11, 0}, {19, ExtraMesh}, {28, OmitMotion}, {36, 0}, {37, 0}, {47, 0},
    {67, OmitMotion}, {69, 0}, {70, 0}, {71, 0}, {77, 0}, END_LIST
};
DATA_SECTION ModelRequest models00_2[] = {
    {2, OmitMotion}, {9, 0}, {20, 0}, {29, 0}, {32, 0}, {33, 0}, {34, 0}, {36, 0}, {37, 0},
    {67, OmitMotion}, {77, 0}, {81, 0}, END_LIST
};

DATA_SECTION ModelRequest models01_0[] = {
    {2, 0}, {7, 0}, {12, ExtraMesh}, {18, ExtraMesh}, {21, ExtraMesh}, {28, OmitMotion},
    {36, OmitMesh}, {39, 0}, {44, 0}, {47, OmitMesh}, {48, 0}, {71, 0}, END_LIST
};
DATA_SECTION ModelRequest models01_1[] = {
    {6, 0}, {30, 0}, {32, 0}, {33, 0}, {34, 0}, {47, 0}, {69, 0}, {71, 0}, END_LIST
};
DATA_SECTION ModelRequest models01_2[] = {
    {7, 0}, {9, 0}, {21, OmitMotion}, {28, OmitMotion}, {36, OmitMesh}, {39, 0}, {44, 0},
    {47, OmitMesh}, {48, 0}, END_LIST
};

DATA_SECTION ModelRequest models02_0[] = {
    {2, 0}, {6, OmitMotion}, {25, OmitMotion}, {32, OmitMesh}, {33, OmitMesh}, {34, OmitMesh},
    {35, 0}, {36, 0}, {47, OmitMesh}, {64, OmitMotion}, {65, OmitMotion}, {71, 0}, END_LIST
};
DATA_SECTION ModelRequest models02_1[] = {
    {6, 0}, {25, 0}, {32, OmitMesh}, {33, OmitMesh}, {34, OmitMesh}, {36, 0}, {37, 0},
    {47, OmitMesh}, {64, OmitMotion}, {65, OmitMotion}, {71, 0}, END_LIST
};
DATA_SECTION ModelRequest models02_2[] = {
    {3, 0}, {9, 0}, {32, OmitMesh}, {33, 0}, {34, 0}, {35, 0}, END_LIST
};

DATA_SECTION ModelRequest models03_0[] = {
    {2, 0}, {16, ExtraMesh}, {23, ExtraMeshAndMotion}, {24, OmitMotion}, {29, 0},
    {30, ExtraMeshAndMotion}, {32, 0}, {33, 0}, {34, 0}, {47, 0}, {69, 0}, {71, 0}, {74, 0},
    {91, 0}, END_LIST
};
DATA_SECTION ModelRequest models03_1[] = {
    {6, 0}, {23, ExtraMeshAndMotion}, {24, OmitMotion}, {29, 0}, {32, 0}, {33, 0}, {34, 0},
    {47, 0}, {69, 0}, {71, 0}, {74, 0}, {91, 0}, END_LIST
};
DATA_SECTION ModelRequest models03_2[] = {
    {2, OmitMotion}, {9, 0}, {23, OmitMotion}, {24, OmitMotion}, {32, 0}, {33, 0}, {34, 0},
    {67, OmitMotion}, {72, OmitMotion}, {74, 0}, {76, 0}, {77, 0}, END_LIST
};

DATA_SECTION ModelRequest models04_0[] = {
    {3, OmitMotion}, {2, 0}, {16, OmitMotion}, {17, 0}, {36, 0}, {39, 0}, {47, OmitMesh}, {49, 0},
    {71, 0}, {96, 0}, {97, 0}, END_LIST
};
DATA_SECTION ModelRequest models04_1[] = {
    {6, 0}, {21, 0}, {36, OmitMesh}, {39, 0}, {44, 0}, {47, OmitMesh}, {49, 0}, {50, 0}, {52, 0},
    {37, OmitMesh}, {66, OmitMotion}, {65, OmitMotion}, {71, 0}, {96, 0}, {97, 0}, END_LIST
};
DATA_SECTION ModelRequest models04_2[] = {
    {9, 0}, {20, OmitMotion}, {32, 0}, {33, 0}, {34, 0}, {36, 0}, {96, 0}, {97, 0}, END_LIST
};

DATA_SECTION ModelRequest models05_0[] = {
    {2, 0}, {12, OmitMotion}, {15, OmitMotion}, {32, OmitMesh}, {33, 0}, {40, 0}, {41, 0},
    {42, 0}, {47, OmitMesh}, {55, 0}, {56, 0}, {57, 0}, {63, 0}, {68, OmitMotion}, {71, 0},
    {75, 0}, {77, 0}, {98, 0}, {99, 0}, END_LIST
};
DATA_SECTION ModelRequest models05_1[] = {
    {6, 0}, {27, 0}, {32, OmitMesh}, {33, 0}, {36, 0}, {40, 0}, {41, 0}, {42, 0}, {47, OmitMesh},
    {55, 0}, {56, 0}, {57, 0}, {63, 0}, {71, 0}, {75, 0}, {77, 0}, {98, 0}, {99, 0}, END_LIST
};
DATA_SECTION ModelRequest models05_2[] = {
    {9, 0}, {32, 0}, {33, 0}, {34, 0}, {36, 0}, {39, 0}, {20, OmitMotion}, {72, OmitMotion},
    {75, 0}, {77, 0}, {98, 0}, {99, 0}, END_LIST
};

DATA_SECTION ModelRequest models06_0[] = {
    {2, 0}, {12, ExtraMesh}, {15, 0}, {18, 0}, {21, 0}, {33, 0}, {34, 0}, {46, 0}, {47, OmitMesh},
    {58, 0}, {59, 0}, {71, 0}, END_LIST
};
DATA_SECTION ModelRequest models06_1[] = {
    {6, 0}, {15, OmitMotion}, {18, 0}, {33, 0}, {34, 0}, {46, 0}, {47, OmitMesh}, {48, 0},
    {58, 0}, {59, 0}, {71, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest models06_2[] = {
    {9, 0}, {18, 0}, {20, OmitMotion}, {32, OmitMotion}, {33, 0}, {34, 0}, {46, 0},
    {47, OmitMesh}, {58, 0}, {59, 0}, END_LIST
};

DATA_SECTION ModelRequest models07_0[] = {
    {2, 0}, {6, ExtraMesh}, {12, OmitMotion}, {19, 0}, {32, 0}, {33, 0}, {34, 0}, {43, 0},
    {47, OmitMesh}, {54, 0}, {66, 0}, {71, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest models07_1[] = {
    {2, ExtraMesh}, {6, 0}, {17, 0}, {19, ExtraMeshAndMotion}, {32, OmitMesh}, {33, 0}, {34, 0},
    {43, 0}, {47, OmitMesh}, {54, 0}, {71, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest models07_2[] = {
    {9, 0}, {6, OmitMotion}, {12, OmitMotion}, {19, 0}, {32, OmitMesh}, {33, 0}, {34, 0}, {43, 0},
    {47, OmitMesh}, {54, 0}, {66, 0}, {71, OmitMotion}, END_LIST
};

DATA_SECTION ModelRequest models08_0[] = {
    {2, 0}, {17, 0}, {32, OmitMesh}, {36, OmitMesh}, {37, OmitMesh}, {39, 0}, {42, OmitMesh},
    {45, 0}, {47, OmitMesh}, {52, 0}, {53, OmitMotion}, {71, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest models08_1[] = {
    {6, 0}, {15, 0}, {17, ExtraMesh}, {32, OmitMesh}, {36, OmitMesh}, {39, 0}, {42, OmitMesh},
    {45, 0}, {47, OmitMesh}, {53, OmitMotion}, {71, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest models08_2[] = {
    {9, 0}, {17, 0}, {36, OmitMesh}, {39, 0}, {42, OmitMesh}, {47, OmitMesh}, {52, 0},
    {53, OmitMotion}, {71, OmitMotion}, END_LIST
};

DATA_SECTION ModelRequest models09_0[] = {
    {2, 0}, {6, ExtraMesh}, {12, 0}, {14, 0}, {32, OmitMesh}, {36, OmitMesh}, {37, OmitMesh},
    {39, 0}, {45, 0}, {47, OmitMesh}, {52, 0}, {71, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest models09_1[] = {
    {6, 0}, {12, 0}, {13, 0}, {32, OmitMesh}, {36, OmitMesh}, {39, OmitMotion}, {42, OmitMesh},
    {45, 0}, {47, OmitMesh}, {53, OmitMotion}, {71, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest models09_2[] = {
    {6, OmitMotion}, {9, 0}, {12, 0}, {13, 0}, {36, OmitMesh}, {39, 0}, {45, 0}, {47, OmitMesh},
    {64, OmitMotion}, {65, OmitMotion}, {71, OmitMotion}, {80, OmitMotion}, END_LIST
};

DATA_SECTION ModelRequest models16_0[] = {
    {2, 0}, {29, 0}, {30, 0}, {32, 0}, {33, 0}, {34, 0}, {47, 0}, {69, 0}, {70, 0}, {71, 0},
    END_LIST
};
DATA_SECTION ModelRequest models16_1[] = {
    {6, 0}, {29, 0}, {30, 0}, {32, 0}, {33, 0}, {34, 0}, {47, 0}, {69, 0}, {70, 0}, {71, 0},
    END_LIST
};
DATA_SECTION ModelRequest models16_2[] = {
    {9, 0}, {29, 0}, {30, 0}, {32, 0}, {33, 0}, {34, 0}, {47, 0}, {69, 0}, {70, 0}, {71, 0},
    END_LIST
};

DATA_SECTION ModelRequest models17_0[] = {
    {2, 0}, {29, OmitMesh}, {31, 0}, {32, OmitMesh}, {33, 0}, {47, 0}, {61, 0}, {62, 0}, {71, 0},
    {77, 0}, END_LIST
};
DATA_SECTION ModelRequest models17_1[] = {
    {6, 0}, {29, OmitMesh}, {31, 0}, {32, OmitMesh}, {33, 0}, {47, 0}, {61, 0}, {62, 0}, {71, 0},
    {77, 0}, END_LIST
};
DATA_SECTION ModelRequest models17_2[] = {
    {9, 0}, {29, OmitMesh}, {31, 0}, {32, OmitMesh}, {33, 0}, {47, 0}, {61, 0}, {62, 0}, {71, 0},
    {77, 0}, END_LIST
};

DATA_SECTION ModelRequest models28_0[] = {
    {2, 0}, {30, 0}, {32, 0}, {33, 0}, {34, 0}, END_LIST
};
DATA_SECTION ModelRequest models28_1[] = {
    {6, 0}, {30, 0}, {32, 0}, {33, 0}, {34, 0}, END_LIST
};
DATA_SECTION ModelRequest models28_2[] = {
    {9, 0}, {30, 0}, {32, 0}, {33, 0}, {34, 0}, END_LIST
};

DATA_SECTION ModelRequest models29_0[] = {
    {2, 0}, {102, 0}, {104, 0}, {32, OmitMesh}, {33, OmitMesh}, {34, OmitMesh}, {36, OmitMesh},
    {37, OmitMesh}, {47, OmitMesh}, {106, OmitMotion}, {71, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest models29_1[] = {
    {6, 0}, {102, 0}, {104, 0}, {32, OmitMesh}, {33, OmitMesh}, {34, OmitMesh}, {36, OmitMesh},
    {37, OmitMesh}, {47, OmitMesh}, {106, OmitMotion}, {71, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest models29_2[] = {
    {9, 0}, {103, 0}, {29, OmitMesh}, {104, 0}, {105, 0}, {32, OmitMesh}, {33, OmitMesh},
    {34, OmitMesh}, {36, OmitMesh}, {37, OmitMesh}, {47, OmitMesh}, {71, OmitMotion}, END_LIST
};

DATA_SECTION ModelRequest models30_0[] = {
    {2, 0}, {32, OmitMesh}, {36, 0}, {37, OmitMesh}, {39, 0}, {47, OmitMesh}, {52, 0},
    {71, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest models30_1[] = {
    {6, 0}, {20, 0}, {15, OmitMotion}, {29, OmitMesh}, {105, 0}, {32, 0}, {33, 0}, {34, 0},
    {36, OmitMesh}, {37, OmitMesh}, {47, OmitMesh}, {71, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest models30_2[] = {
    {9, 0}, {102, OmitMotion}, {29, 0}, {105, 0}, {32, 0}, {33, 0}, {34, 0}, {36, OmitMesh},
    {37, OmitMesh}, {47, OmitMesh}, {71, OmitMotion}, END_LIST
};

DATA_SECTION ModelRequest *stageModels[31][3] = {
    {models00_0, models00_1, models00_2},
    {models01_0, models01_1, models01_2},
    {models02_0, models02_1, models02_2},
    {models03_0, models03_1, models03_2},
    {models04_0, models04_1, models04_2},
    {models05_0, models05_1, models05_2},
    {models06_0, models06_1, models06_2},
    {models07_0, models07_1, models07_2},
    {models08_0, models08_1, models08_2},
    {models09_0, models09_1, models09_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models16_0, models16_1, models16_2},
    {models17_0, models17_1, models17_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models00_0, models00_1, models00_2},
    {models28_0, models28_1, models28_2},
    {models29_0, models29_1, models29_2},
    {models30_0, models30_1, models30_2}
};

DATA_SECTION ModelRequest stage9Base[] = {
    {12, 0}, {32, OmitMesh}, {36, OmitMesh}, {39, 0}, {42, OmitMesh}, {45, 0}, {47, OmitMesh},
    {53, OmitMotion}, {71, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest stage9Extra[] = {
    {17, ExtraMesh}, {64, OmitMotion}, {65, OmitMotion}, {80, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest stage9OtherBase[] = {
    {12, 0}, {32, OmitMesh}, {36, OmitMesh}, {39, OmitMotion}, {42, OmitMesh}, {45, 0},
    {47, OmitMesh}, {53, OmitMotion}, {71, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest stage9OtherExtra[] = {
    {2, ExtraMesh}, {15, ExtraMesh}, {17, ExtraMesh}, {64, OmitMotion}, {65, OmitMotion},
    {66, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest trainingModels0[] = {
    {2, 0}, {82, 0}, {83, 0}, END_LIST
};
DATA_SECTION ModelRequest trainingModels1[] = {
    {6, 0}, {82, 0}, {83, 0}, END_LIST
};

DATA_SECTION ModelRequest pairModels0[] = {
    {32, 0}, {33, 0}, {34, 0}, {101, 0}, END_LIST
};
DATA_SECTION ModelRequest pairModels1[] = {
    {32, 0}, {33, 0}, {34, 0}, {101, 0}, END_LIST
};
DATA_SECTION ModelRequest pairModels2[] = {
    {32, 0}, {33, 0}, {34, 0}, {101, 0}, END_LIST
};
DATA_SECTION ModelRequest pairModels3[] = {
    {32, 0}, {33, 0}, {34, 0}, {101, 0}, END_LIST
};
DATA_SECTION ModelRequest pairModels4[] = {
    {32, 0}, {33, 0}, {34, 0}, {101, 0}, END_LIST
};
DATA_SECTION ModelRequest pairModels5[] = {
    {32, 0}, {33, 0}, {34, 0}, {101, 0}, END_LIST
};
DATA_SECTION ModelRequest *pairModels[6] = {
    pairModels0, pairModels1, pairModels2, pairModels3, pairModels4, pairModels5
};

DATA_SECTION ModelRequest versusModels0[] = {
    {32, OmitMesh}, {33, 0}, {34, 0}, {36, OmitMesh}, {37, OmitMesh}, {39, 0}, {45, 0}, {52, 0},
    {92, 0}, {101, 0}, END_LIST
};
DATA_SECTION ModelRequest versusModels1[] = {
    {32, OmitMesh}, {33, 0}, {34, 0}, {29, OmitMesh}, {92, 0}, {101, 0}, END_LIST
};
DATA_SECTION ModelRequest versusModels2[] = {
    {36, 0}, {39, 0}, {92, 0}, {101, 0}, END_LIST
};
DATA_SECTION ModelRequest versusModels3[] = {
    {36, 0}, {92, 0}, {101, 0}, END_LIST
};
DATA_SECTION ModelRequest versusModels4[] = {
    {32, 0}, {33, 0}, {34, 0}, {36, 0}, {64, 0}, {92, 0}, {101, 0}, END_LIST
};
DATA_SECTION ModelRequest versusModels5[] = {
    {32, 0}, {33, 0}, {34, 0}, {35, 0}, {92, 0}, {101, 0}, END_LIST
};
DATA_SECTION ModelRequest *versusModels[6] = {
    versusModels0, versusModels1, versusModels2, versusModels3, versusModels4, versusModels5
};

DATA_SECTION ModelRequest selection0[] = {
    {2, 0}, END_LIST
};
DATA_SECTION ModelRequest selection1[] = {
    {6, 0}, END_LIST
};
DATA_SECTION ModelRequest selection2[] = {
    {9, 0}, END_LIST
};
DATA_SECTION ModelRequest selection86[] = {
    {15, 0}, END_LIST
};
DATA_SECTION ModelRequest selection87[] = {
    {17, 0}, END_LIST
};
DATA_SECTION ModelRequest selection88[] = {
    {18, 0}, END_LIST
};
DATA_SECTION ModelRequest selection89[] = {
    {19, 0}, END_LIST
};
DATA_SECTION ModelRequest selection90[] = {
    {20, 0}, END_LIST
};
DATA_SECTION ModelRequest selection91[] = {
    {6, 0}, {21, 0}, END_LIST
};
DATA_SECTION ModelRequest selection92[] = {
    {30, 0}, END_LIST
};
DATA_SECTION ModelRequest selection93[] = {
    {23, 0}, {29, OmitMesh}, {32, OmitMesh}, END_LIST
};
DATA_SECTION ModelRequest selection94[] = {
    {25, 0}, {32, OmitMesh}, {33, OmitMesh}, END_LIST
};
DATA_SECTION ModelRequest selection95[] = {
    {6, 0}, {49, OmitMotion}, END_LIST
};
DATA_SECTION ModelRequest selection96[] = {
    {29, OmitMesh}, {31, 0}, END_LIST
};
DATA_SECTION ModelRequest selection98[] = {
    {36, OmitMesh}, {39, 0}, END_LIST
};
DATA_SECTION ModelRequest selection100[] = {
    {43, 0}, END_LIST
};
DATA_SECTION ModelRequest selection101[] = {
    {6, OmitMesh}, {37, OmitMesh}, {52, 0}, END_LIST
};
DATA_SECTION ModelRequest selection102[] = {
    {59, 0}, {60, 0}, END_LIST
};
DATA_SECTION ModelRequest selection103[] = {
    {2, OmitMesh}, {71, 0}, END_LIST
};
DATA_SECTION ModelRequest selection104[] = {
    {6, 0}, {102, 0}, END_LIST
};
DATA_SECTION ModelRequest selection105[] = {
    {103, 0}, {32, 0}, END_LIST
};

ModelRequest *selectedModels(unsigned short character)
{
    ModelRequest *list = 0;
    switch (character) {
    default:  list = selection0; break;
    case 1:   list = selection1; break;
    case 2:   list = selection2; break;
    case 86:  list = selection86; break;
    case 87:  list = selection87; break;
    case 88:  list = selection88; break;
    case 89:  list = selection89; break;
    case 90:  list = selection90; break;
    case 91:  list = selection91; break;
    case 92:  list = selection92; break;
    case 93:  list = selection93; break;
    case 94:  list = selection94; break;
    case 95:  list = selection95; break;
    case 96:  list = selection96; break;
    case 97:  list = selection0; break;
    case 98:  list = selection98; break;
    case 99:  list = selection98; break;
    case 100: list = selection100; break;
    case 101: list = selection101; break;
    case 102: list = selection102; break;
    case 103: list = selection103; break;
    case 104: list = selection104; break;
    case 105: list = selection105;
    }
    return list;
}
