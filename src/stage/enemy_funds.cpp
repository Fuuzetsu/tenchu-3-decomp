#include "enemy.h"

short rollFunds(int item)
{
    short amount = 0;
    int roll = randomBelow(100);
    switch (item) {
    case ItemCodeBase + 56:
        if (roll < 40)
            amount = 0;
        else if (roll < 70)
            amount = 5;
        else if (roll < 90)
            amount = 10;
        else
            amount = 30;
        break;
    case ItemCodeBase + 57:
        if (roll < 50)
            amount = 100;
        else if (roll < 80)
            amount = 150;
        else if (roll < 95)
            amount = 200;
        else
            amount = 300;
    }
    return amount;
}

void giveActorFunds(Actor *actor, int item)
{
    actor->funds += rollFunds(item);
}
