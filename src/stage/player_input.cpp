#include "input.h"
#include "save.h"

unsigned remapButtons(unsigned buttons, int player)
{
    unsigned keys[8] = { ButtonX, ButtonB, ButtonY, ButtonA, LeftTrigger, RightTrigger, WhiteButton, BlackButton };
    unsigned result = buttons & ~0xff00;
    if (buttons & ButtonX)
        result |= keys[gameSave.data.controls[playerPort[player]][0]];
    if (buttons & ButtonB)
        result |= keys[gameSave.data.controls[playerPort[player]][1]];
    if (buttons & ButtonY)
        result |= keys[gameSave.data.controls[playerPort[player]][2]];
    if (buttons & ButtonA)
        result |= keys[gameSave.data.controls[playerPort[player]][3]];
    if (buttons & LeftTrigger)
        result |= keys[gameSave.data.controls[playerPort[player]][4]];
    if (buttons & RightTrigger)
        result |= keys[gameSave.data.controls[playerPort[player]][5]];
    if (buttons & WhiteButton)
        result |= keys[gameSave.data.controls[playerPort[player]][6]];
    if (buttons & BlackButton)
        result |= keys[gameSave.data.controls[playerPort[player]][7]];
    return result;
}
