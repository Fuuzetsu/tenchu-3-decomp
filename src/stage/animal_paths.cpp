#include "stage_animals.h"
#include "linkage.h"

DATA_SECTION int rodentClips[2] = {3, 2};
DATA_SECTION int frogClips[3] = {4, 2, 3};
DATA_SECTION int catClips[3] = {4, 2, 3};
DATA_SECTION int beetleClips[3] = {2, 2, 2};
DATA_SECTION int *animalClips[4] = {catClips, frogClips, rodentClips, beetleClips};

DATA_SECTION AnimalModel animalModels[6] = {
    {73, StageCat}, {74, StageCat}, {75, StageCat},
    {76, StageFrog}, {77, StageRodent}, {82, StageBeetle}
};

DATA_SECTION AnimalStep stage0AnimalPath0[] = {
    {PlaceAnimal, 3100, -1500, -7054},
    {WalkAnimal, 3100, -7054},
    {WalkAnimal, 3332, -6889},
    {WalkAnimal, 3952, -7089},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage0AnimalPath1[] = {
    {PlaceAnimal, 10893, -122, -7412},
    {WalkAnimal, 10893, -7412},
    {WalkAnimal, 11033, -7262},
    {WalkAnimal, 10843, -7192},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage0AnimalPath2[] = {
    {PlaceAnimal, 10693, -122, -6092},
    {WalkAnimal, 10693, -6092},
    {WalkAnimal, 10053, -6032},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage3AnimalPath0[] = {
    {PlaceAnimal, 16000, 0, -4200},
    {WalkAnimal, 16000, -4200},
    {WalkAnimal, 16200, -4200},
    {WalkAnimal, 16300, -4300},
    {WalkAnimal, 16100, -4300},
    {WalkAnimal, 16000, -4100},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage3AnimalPath1[] = {
    {PlaceAnimal, 16000, -990, -4200},
    {WalkAnimal, 16000, -4200},
    {WalkAnimal, 16000, -3800},
    {WalkAnimal, 16000, -4200},
    {WalkAnimal, 16500, -4300},
    {WalkAnimal, 16300, -4200},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage3AnimalPath2[] = {
    {PlaceAnimal, 16200, -1490, -4300},
    {WalkAnimal, 16200, -4300},
    {WalkAnimal, 16000, -4000},
    {WalkAnimal, 16000, -3600},
    {WalkAnimal, 16000, -4000},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage3AnimalPath3[] = {
    {PlaceAnimal, 17200, -490, -3100},
    {WalkAnimal, 17200, -3100},
    {WalkAnimal, 17200, -4400},
    {WalkAnimal, 17200, -3300},
    {WalkAnimal, 16000, -4000},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage3AnimalPath4[] = {
    {PlaceAnimal, 3100, -450, -3400},
    {WalkAnimal, 3100, -3400},
    {WalkAnimal, 3300, -3500},
    {WalkAnimal, 3400, -3300},
    {WalkAnimal, 3200, -3500},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage5AnimalPath0[] = {
    {PlaceAnimal, 5814, -1510, -1253},
    {WalkAnimal, 5814, -1253},
    {WalkAnimal, 6514, -1032},
    {WalkAnimal, 6534, -182},
    {WalkAnimal, 8434, -172},
    {WalkAnimal, 8474, -1922},
    {WalkAnimal, 8434, -172},
    {WalkAnimal, 6534, -182},
    {WalkAnimal, 6514, -1032},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage5AnimalPath1[] = {
    {PlaceAnimal, 6884, -930, -6330},
    {WalkAnimal, 6884, -6330},
    {WalkAnimal, 6254, -6240},
    {WalkAnimal, 6034, -5570},
    {WalkAnimal, 6964, -5820},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage5AnimalPath2[] = {
    {PlaceAnimal, 8676, -320, -8036},
    {WalkAnimal, 8676, -8036},
    {WalkAnimal, 8976, -8356},
    {WalkAnimal, 9306, -7866},
    {WalkAnimal, 8486, -7836},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage5AnimalPath3[] = {
    {PlaceAnimal, 771, -1220, -14465},
    {WalkAnimal, 771, -14465},
    {WalkAnimal, 921, -15305},
    {WalkAnimal, 1961, -15285},
    {WalkAnimal, 2031, -14895},
    {WalkAnimal, 4471, -14915},
    {WalkAnimal, 2031, -14895},
    {WalkAnimal, 1961, -15285},
    {WalkAnimal, 921, -15305},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage5AnimalPath4[] = {
    {PlaceAnimal, 915, -1230, -12124},
    {WalkAnimal, 915, -12124},
    {WalkAnimal, 811, -11615},
    {WalkAnimal, 1158, -12004},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage26AnimalPath0[] = {
    {PlaceAnimal, 7914, -187, -9123},
    {RotateAnimal, -90, -90, 0},
    {MoveAnimal, 7904, -337, -9122},
    {RepeatRoute, 2},
};

DATA_SECTION AnimalStep stage28AnimalPath0[] = {
    {PlaceAnimal, 11660, -100, -5360},
    {WalkAnimal, 11660, -5360},
    {WalkAnimal, 11660, -4960},
    {WalkAnimal, 11660, -5360},
    {WalkAnimal, 12160, -5460},
    {WalkAnimal, 11960, -5360},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage28AnimalPath1[] = {
    {PlaceAnimal, 11660, -100, -5360},
    {WalkAnimal, 11660, -5360},
    {WalkAnimal, 11800, -5210},
    {WalkAnimal, 11610, -5140},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage28AnimalPath2[] = {
    {PlaceAnimal, 11660, -100, -5360},
    {WalkAnimal, 11660, -5360},
    {WalkAnimal, 12360, -5139},
    {WalkAnimal, 12380, -4289},
    {WalkAnimal, 13280, -4279},
    {WalkAnimal, 14320, -6029},
    {WalkAnimal, 13280, -4279},
    {WalkAnimal, 12380, -4289},
    {WalkAnimal, 12360, -5139},
    {RepeatRoute, 1},
};

DATA_SECTION AnimalStep stage28AnimalPath3[] = {
    {PlaceAnimal, 11660, -100, -5360},
    {RotateAnimal, -90, -90, 0},
    {MoveAnimal, 11650, -250, -5359},
    {RepeatRoute, 2},
};

DATA_SECTION AnimalSpawn stage0Frogs[] = {
    {3, 0, stage0AnimalPath1},
    {3, 0, stage0AnimalPath2},
    {0xffff, 0xffff, 0}
};

DATA_SECTION AnimalSpawn stage0Rodents[] = {
    {4, 0, stage0AnimalPath0},
    {0xffff, 0xffff, 0}
};

DATA_SECTION AnimalSpawn stage3Animals[] = {
    {1, 0, stage3AnimalPath0},
    {1, 0, stage3AnimalPath1},
    {0xffff, 0xffff, 0}
};

DATA_SECTION AnimalSpawn stage5Animals[] = {
    {4, 0, stage5AnimalPath0},
    {4, 0, stage5AnimalPath1},
    {4, 0, stage5AnimalPath2},
    {4, 0, stage5AnimalPath3},
    {2, 0, stage5AnimalPath4},
    {0xffff, 0xffff, 0}
};

DATA_SECTION AnimalSpawn stage26Animals[] = {
    {5, 0, stage26AnimalPath0},
    {0xffff, 0xffff, 0}
};

DATA_SECTION AnimalSpawn stage28Animals[] = {
    {4, 0, stage28AnimalPath2},
    {0xffff, 0xffff, 0}
};
