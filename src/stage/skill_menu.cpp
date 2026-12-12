#include "character.h"
#include "debug_text.h"
#include "input.h"
#include "linkage.h"
#include "results.h"
#include "screen.h"

DATA_SECTION int skillCursor[2] = {};

int updateSkillMenu(short player)
{
    const char *rikiNames[] = {
        "Shoulder Thrust", "Grappling Hook Combo", "Ninja Vision", "Ninjutsu Block",
        "Cling to Ceiling", "Feign Death", "Wall Kick", "Ninja Mind Control",
        "Wall Camouflage", "Ukemi", "Wrath of Heaven", 0
    };
    const char *ayameLabels[] = {
        "Sommersault Kick", "Grappling Hook Combo", "Ninja Vision", "Ninjutsu Block",
        "Cling to Ceiling", "Feign Death", "Wall Kick", "Ninja Mind Control",
        "Wall Camouflage", "Ukemi", "Wrath of Heaven", 0
    };
    const char *tesshuAbilityText[] = {
        "Upper Straight Combo", "Mimick Animals", "Power Block", "Cling to Ceiling",
        "Feign Death", "Wall Camouflage", "Ukemi", "Enrage", 0
    };
    int tesshuAbilityIds[] = {
        UpperStraightCombo, MimicAnimals, Block, ClingToCeiling,
        FeignDeath, WallCamouflage, Ukemi, Enrage
    };
    int ninjaAbilityBits[] = {
        OpeningCombo, GrapplingHookCombo, NinjaVision, Block, ClingToCeiling,
        FeignDeath, WallKick, NinjaMindControl, WallCamouflage, Ukemi, WrathOfHeaven
    };
    const char *flagStrings[] = {"ON", "OFF"};
    const char **skillNames;
    int *masks;
    int x, menuY, index, skillCount, flagIndex;
    unsigned textColor;

    if (gameFlags & SplitScreen) {
        x = player ? 344 : 40;
        menuY = (gameFlags & Timing50Hz) ? 68 : 60;
    } else {
        x = 164;
        menuY = (gameFlags & Timing50Hz) ? 68 : 60;
    }
    switch (missionStats[player].character) {
    default:
        return 1;
    case Rikimaru:
        skillNames = rikiNames;
        masks = ninjaAbilityBits;
        break;
    case Ayame:
        skillNames = ayameLabels;
        masks = ninjaAbilityBits;
        break;
    case Tesshu:
        skillNames = tesshuAbilityText;
        masks = tesshuAbilityIds;
        break;
    }

    skillCount = 0;
    drawColoredText(x, menuY - 24, "******ABILITY******", 3, 0x80703070);
    for (index = 0; index < 11; ++index) {
        if (!skillNames[index])
            break;
        textColor = (activeSkills[player] & masks[index]) ? 0x80608060 : 0x80103010;
        drawColoredText(x, menuY + skillCount * 12, skillNames[index], 3, textColor);
        flagIndex = (activeSkills[player] & masks[skillCount]) ? 0 : 1;
        drawColoredText(x + 200, menuY + skillCount * 12, flagStrings[flagIndex], 3, textColor);
        ++skillCount;
    }
    if (repeatButtons[player] & Up)
        --skillCursor[player];
    if (repeatButtons[player] & Down)
        ++skillCursor[player];
    if (pressedButtons[player] & ButtonA) {
        unsigned short character = missionStats[player].character;
        unsigned short selectedSkill = (unsigned short)masks[skillCursor[player]];
        activeSkills[player] ^= selectedSkill;
    }
    if (skillCursor[player] >= skillCount)
        skillCursor[player] = 0;
    else if (skillCursor[player] < 0)
        skillCursor[player] = skillCount - 1;
    drawColoredText(x - 18, menuY + skillCursor[player] * 12, ">", 3, 0x80808080);
    if (releasedButtons[player] & ButtonB)
        return 1;
    return (gameFlags & GamePaused) ? 0 : 1;
}
