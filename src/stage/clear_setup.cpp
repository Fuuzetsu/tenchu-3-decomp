#include "clear_conditions.h"
#include "controller.h"
#include "linkage.h"
#include "mission.h"
#include "screen.h"
#include "stage.h"
#include "stage_props.h"

void clearStage0Layout0(ClearEvent *event)
{
}

DATA_SECTION ClearZone stage0Exit = {13300, 13800, 0, 0, -7500, -7300, 2};
DATA_SECTION ClearZone stage3Exit = {15805, 15865, -494, -484, -2974, -2718, 0};
DATA_SECTION ClearZone stage4Exit = {12700, 12900, -4322, -4010, -6628, -6170, 2};
DATA_SECTION ClearZone stage5Exit = {5355, 5855, -1695, -1195, -4100, -2200, 0};

DATA_SECTION ClearCondition stageConditions[3][10] = {
    {
        {clearStage0Layout0, 0, &stage0Exit},
        {clearStage1Layout0}, {clearStage2Layout0},
        {clearStage3Layout0, 0, &stage3Exit},
        {clearStage4Layout0}, {clearStage5Layout0}, {clearStage6Layout0},
        {clearStage7Layout0}, {clearStage8Layout0}, {clearStage9Layout0}
    },
    {
        {clearStage0Layout1}, {clearStage1Layout1}, {clearStage2Layout1},
        {clearStage3Layout1}, {clearStage4Layout1}, {clearStage5Layout1},
        {clearStage6Layout1}, {clearStage7Layout1, drawStage7Timer},
        {clearStage8Layout1}, {clearStage9Layout1}
    },
    {
        {clearStage0Layout2}, {0}, {clearStage2Layout2}, {clearStage3Layout2},
        {clearStage4Layout2, 0, &stage4Exit}, {clearStage5Layout2, 0, &stage5Exit},
        {clearStage6Layout2}, {0}, {0}, {0}
    }
};

DATA_SECTION ClearCondition extraConditions[3][2] = {
    {{clearStage29Layout0}, {clearStage30Layout0}},
    {{clearStage29Layout1}, {clearStage30Layout1}},
    {{clearStage29Layout2}, {clearStage30Layout2}}
};

DATA_SECTION ClearCondition matchConditions[6] = {
    {clearStage20, drawStage20Status}, {clearStage21},
    {clearStage22, drawStage22Status}, {clearStage23, drawStage23Status},
    {clearStage24}, {clearStage25}
};

DATA_SECTION ClearCondition guestConditions[6] = {
    {clearGuest, drawStage20Status}, {clearStage21Guest},
    {clearGuest, drawStage22Status}, {clearGuest, drawStage23Status},
    {clearGuest}, {clearGuest}
};

ClearEvent *createClearEvent()
{
    ClearEvent *clear = 0;
    ClearCondition *condition = 0;
    int variant = stageLayout;

    if (!(gameFlags & SplitScreen)) {
        if (currentStage < 10)
            condition = &stageConditions[variant][currentStage];
        else if (currentStage >= 29)
            condition = &extraConditions[variant][currentStage - 29];
        else
            condition = &stageConditions[variant][0];
    } else {
        condition = &matchConditions[currentStage - 20];
        if (onlineSessionActive() && !isSessionHost())
            condition = &guestConditions[currentStage - 20];
    }
    clear = (ClearEvent *)createTask(updateClearEvent, 150, sizeof(ClearEvent), "CLREVT");
    if (currentStage < 10 || (currentStage >= 20 && currentStage <= 25) || currentStage >= 29) {
        if (condition->draw)
            clear->alternate = condition->draw;
    }
    if (clear) {
        clearEvent = clear;
        clearEventFinished = 0;
        timeLimitFlags = 0;
        clear->firstCount = 0;
        clear->phase = 0;
        clear->enabled = 0;
        clear->actor = 0;
        clear->fifth = 0;
        clear->fourth = 0;
        clear->third = 0;
        clear->second = 0;
        clear->zone = 0;
        clear->lastTotal = 0;
        clear->flashTime = 0;
        clear->secondCount = 0;
        clear->timeLeft = 0;

        switch (currentStage) {
        default:
            clear->zone = 0;
            clear->callback = 0;
            break;
        case 0: case 1: case 2: case 3: case 4:
        case 5: case 6: case 7: case 8: case 9:
        case 29: case 30:
            clear->zone = condition->zone;
            clear->callback = condition->update;
            break;
        case 10: case 11: case 12: case 13: case 14: case 15:
            clear->alternate = drawVersusTimer;
            clear->zone = 0;
            clear->callback = clearVersus;
            clear->group = 3;
            controlLocks |= 7;
            break;
        case 16:
            clear->zone = 0;
            clear->callback = clearStage16;
            break;
        case 17:
            clear->zone = 0;
            clear->callback = clearStage17;
            break;
        case 19:
            clear->zone = 0;
            clear->callback = 0;
            break;
        case 20: case 21: case 22: case 23: case 24: case 25:
            clear->zone = condition->zone;
            clear->callback = condition->update;
            break;
        case 26:
            clear->zone = 0;
            clear->callback = clearStage26;
            break;
        case 28:
            clear->zone = 0;
            clear->callback = clearStage28;
        }
        return clear;
    }
    return 0;
}
