#include "character.h"
#include "controller.h"
#include "linkage.h"
#include "results.h"
#include "save.h"
#include "stage.h"

// Map each character's mission order in the save to shared stage IDs.
DATA_SECTION signed char missionStages[3][16] = {
    {3, 2, 4, 30, 0, 7, 5, 29, 1, 6, 8, 9, 17, 28, -1},
    {1, 3, 2, 5, 29, 30, 0, 7, 6, 4, 8, 9, -1, -1, -1},
    {3, 2, 29, 30, 6, 4, 5, 0, -1, -1, -1, -1, -1, -1, -1},
};

DATA_SECTION unsigned short activeSkills[2] = {};
DATA_SECTION unsigned short stageSkills[3][19] = {
    {GrapplingHookCombo, WallKick, Block, OpeningCombo, NinjaVision,
     FeignDeath, NinjaMindControl, ClingToCeiling, WrathOfHeaven, WrathOfHeaven,
     0, 0, 0, 0, 0, 0, OpeningCombo},
    {ClingToCeiling, OpeningCombo, NinjaVision, Block, NinjaMindControl,
     GrapplingHookCombo, WallKick, FeignDeath, WrathOfHeaven, WrathOfHeaven},
    {Enrage, 0, Block, UpperStraightCombo, MimicAnimals, FeignDeath, ClingToCeiling},
};

DATA_SECTION unsigned short bonusSkills[3][2] = {
    {WallCamouflage, Ukemi}, {WallCamouflage, Ukemi}, {WallCamouflage, Ukemi}
};

extern unsigned short onlineSkills[2];

int missionStage(int character, int mission)
{
    return missionStages[character][mission];
}

int missionSlot(int character, int stage)
{
    int i, number;
    for (i = 0; i < 16; ++i) {
        number = missionStages[character][i];
        if (number == stage)
            return i;
        if (number == -1)
            break;
    }
    return 0;
}

int unlockSkills(int player)
{
    Actor *actor = playerActors[player];
    int stage;
    if (!actor)
        return 0;
    activeSkills[player] = 0;
    switch (actor->type->character) {
    case Rikimaru:
    case Ayame:
    case Tesshu:
        for (stage = 0; stage < 10; ++stage)
            activeSkills[player] |= stageSkills[actor->type->character][stage];
        for (stage = 29; stage <= 30; ++stage)
            activeSkills[player] |= bonusSkills[actor->type->character][stage - 29];
        break;
    }
    return 1;
}

#define LOAD_REWARDS(target)                                                       \
    for (stage = 0; stage < 10; ++stage) {                                         \
        level = missionSlot(character, stage);                                     \
        if (progress.missions[character][level].skillEarned)                        \
            target |= stageSkills[character][stage];                               \
    }                                                                              \
    for (stage = 29; stage <= 30; ++stage) {                                       \
        level = missionSlot(character, stage);                                     \
        if (progress.missions[character][level].skillEarned)                        \
            target |= bonusSkills[character][stage - 29];                          \
    }

void loadSkills(short player)
{
    int level, stage;
    int character = missionStats[player].character;
    activeSkills[player] = 0;
    switch (character) {
    case Rikimaru:
    case Ayame:
        switch (currentStage) {
        case 16:
        case 17:
        case 28:
            return;
        }
        if (onlineSessionActive()) {
            if (character == Rikimaru)
                activeSkills[player] = onlineSkills[0];
            else if (character == Ayame)
                activeSkills[player] = onlineSkills[1];
        } else {
            LOAD_REWARDS(activeSkills[player])
        }
        break;
    case Tesshu:
        unlockSkills(player);
        break;
    }
}

unsigned short savedSkills(short player)
{
    int level, stage;
    int character = player;
    unsigned short learned = 0;
    switch (character) {
    case Rikimaru:
    case Ayame:
        switch (currentStage) {
        case 16:
        case 17:
        case 28:
            return learned;
        }
        LOAD_REWARDS(learned)
        break;
    case Tesshu:
        unlockSkills(player);
        break;
    }
    return learned;
}

void saveSkills(int player, int character)
{
    int level, i;
    signed char earned;
    unsigned short skill;
    if (character > Ayame)
        return;
    switch (currentStage) {
    case 16:
    case 17:
    case 28:
        return;
    }
    for (i = 0; i < 10; ++i) {
        skill = stageSkills[character][i];
        level = missionSlot(character, i);
        earned = (activeSkills[player] & skill) ? 1 : 0;
        progress.missions[character][level].skillEarned = earned;
    }
    for (i = 29; i <= 30; ++i) {
        skill = bonusSkills[character][i - 29];
        level = missionSlot(character, i);
        earned = (activeSkills[player] & skill) ? 1 : 0;
        progress.missions[character][level].skillEarned = earned;
    }
}

unsigned short currentSkill(short player)
{
    if (currentStage >= 19 && currentStage < 29)
        return 0;
    if (currentStage >= 29)
        return bonusSkills[missionStats[player].character][currentStage - 29];
    return stageSkills[missionStats[player].character][currentStage];
}
