#include "flying_effects.h"
#include "linkage.h"
#include "stage.h"

DATA_SECTION Vec4 mothSites[6] = {
    {1671, -612, -10026, 1},
    {9002, -1214, -5222, 1},
    {8601, -1214, -5222, 1},
    {5123, -1092, -1973, 1},
    {5933, -1096, -2211, 1},
    {9731, -1135, -6330, 1}
};
DATA_SECTION signed char mothCounts[6] = {3, 3, 3, 3, 3, 3};

DATA_SECTION Vec4 fireflySites[6] = {
    {7061, -5635, -7819, 1},
    {6985, -5682, -7605, 1},
    {7126, -5579, -7429, 1},
    {7066, -5885, -8112, 1},
    {3091, -924, -1827, 1},
    {2855, -180, -383, 1}
};
DATA_SECTION signed char fireflyCounts[6] = {3, 3, 3, 3, 3, 3};

DATA_SECTION Vec4 batSites[10] = {
    {5600, -5900, -10150, 1},
    {5090, -5700, -9600, 1},
    {5660, -5450, -8600, 1},
    {7230, -5750, -6650, 1},
    {7030, -5950, -8850, 1},
    {11565, -4527, -7247, 1},
    {11045, -4716, -7177, 1},
    {11813, -4968, -7196, 1},
    {11858, -4968, -6470, 1},
    {10860, -4821, -6183, 1}
};
DATA_SECTION signed char batCounts[10] = {2, 2, 2, 2, 2, 2, 2, 2, 3, 3};

DATA_SECTION Vec4 mosquitoSites[3] = {
    {8704, -289, -8107, 1},
    {8441, -169, -8724, 1},
    {8579, -127, -9724, 1}
};
DATA_SECTION signed char mosquitoCounts[3] = {3, 3, 3};

void createMoths()
{
    int i, group;
    for (group = 0; group < 6; ++group) {
        for (i = 0; i < mothCounts[group]; ++i)
            createMoth(&mothSites[group]);
    }
}

void createFireflies()
{
    int i, group;
    switch (currentStage) {
    case 4:
        for (group = 0; group < 4; ++group) {
            for (i = 0; i < fireflyCounts[group]; ++i)
                createFirefly(&fireflySites[group]);
            createFireflyGlow(&fireflySites[group]);
        }
        break;
    case 12:
    case 22:
        for (group = 0; group < 2; ++group) {
            for (i = 0; i < fireflyCounts[group + 4]; ++i)
                createFirefly(fireflySites + 4 + group);
            createFireflyGlow(fireflySites + 4 + group);
        }
    }
}

void createBats()
{
    int i, group;
    for (group = 0; group < 10; ++group) {
        for (i = 0; i < batCounts[group]; ++i)
            createBat(&batSites[group]);
    }
}

void createMosquitoes()
{
    int i, group;
    for (group = 0; group < 3; ++group) {
        for (i = 0; i < mosquitoCounts[group]; ++i)
            createMosquito(&mosquitoSites[group]);
    }
}

#define FLYING_TASK(name, label) \
    FlyingSprite *create##name(const Vec4 *target) \
    { \
        FlyingSprite *sprite = (FlyingSprite *)createTask(update##name, 23000, sizeof(FlyingSprite), label); \
        if (sprite) { \
            sprite->alternate = draw##name; \
            sprite->group = 17; \
            sprite->target = target; \
            sprite->phase = 0; \
            sprite->stop = 0; \
        } \
        return sprite; \
    }

FLYING_TASK(Moth, "Moth")
FLYING_TASK(Firefly, "frfly")
FLYING_TASK(Bat, "Bat")
FLYING_TASK(Mosquito, "Mosquito")
#undef FLYING_TASK

FireflyGlow *createFireflyGlow(const Vec4 *target)
{
    FireflyGlow *glow = (FireflyGlow *)createTask(updateFireflyGlow, 23000, sizeof(FireflyGlow), "hotaru");
    if (glow) {
        glow->alternate = drawFireflyGlow;
        glow->group = 17;
        copyVector(&glow->center, target);
    }
    return glow;
}
