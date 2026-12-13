#include "input.h"
#include "linkage.h"
#include "session_packet.h"

extern int holdFade;
DATA_SECTION int menuRepeatBlocked = 0;

int menuInputBlocked()
{
    return menuRepeatBlocked || sessionClosing || holdFade;
}

int suppressMenuRepeat()
{
    return menuRepeatBlocked;
}

void setMenuRepeatBlock(int value)
{
    menuRepeatBlocked = value;
}
