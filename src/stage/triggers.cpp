#include "stage.h"

struct TriggerDefinition {
    unsigned char unknown00[0x24];
    unsigned char area;
    unsigned char unknown25[0x13];
};

struct AreaTrigger {
    unsigned char unknown00;
    unsigned char definition;
    unsigned char unknown02[4];
    unsigned char active;
    unsigned char resettable;
    unsigned char unknown08[0x344];
};

struct TriggerList {
    unsigned char unknown00[0x22];
    unsigned char count;
    unsigned char unknown23[9];
    TriggerDefinition *definitions;
    AreaTrigger triggers[1];
};

TriggerList *areaTriggers;

int consumeAreaTrigger()
{
    for (int i = 0; i < areaTriggers->count; ++i) {
        if (areaTriggers->definitions[areaTriggers->triggers[i].definition].area == currentArea &&
            areaTriggers->triggers[i].active) {
            areaTriggers->triggers[i].active = 0;
            return 1;
        }
    }
    return 0;
}

void resetAreaTriggers()
{
    for (int i = 0; i < areaTriggers->count; ++i) {
        if (areaTriggers->triggers[i].resettable == 1)
            areaTriggers->triggers[i].active = 1;
    }
}
