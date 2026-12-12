#pragma once

enum Character { Rikimaru, Ayame, Tesshu };

enum Skill {
    Block = 1,
    FeignDeath = 2,
    WallKick = 4,
    OpeningCombo = 8,
    GrapplingHookCombo = 0x10,
    NinjaVision = 0x20,
    UpperStraightCombo = 0x40,
    NinjaMindControl = 0x80,
    ClingToCeiling = 0x100,
    WrathOfHeaven = 0x200,
    MimicAnimals = 0x400,
    Enrage = 0x800,
    WallCamouflage = 0x2000,
    Ukemi = 0x4000
};

extern signed char missionStages[3][16];
extern unsigned short activeSkills[2];
extern unsigned short stageSkills[3][19], bonusSkills[3][2];

int missionStage(int character, int mission);
int missionSlot(int character, int stage);
int unlockSkills(int player);
void loadSkills(short player);
unsigned short savedSkills(short player);
void saveSkills(int player, int character);
unsigned short currentSkill(short player);
int updateSkillMenu(short player);
