#include "linkage.h"
#include "stage_lights.h"

DATA_SECTION FlameList candles = {};
DATA_SECTION FlameList flames[2] = {};
DATA_SECTION FlameList flameContacts = {};
DATA_SECTION short flameLights[2][32] = {};
DATA_SECTION Vec4 emptyFlame = {0, 0, 0, 1};

extern "C" void *memset(void *dest, int value, unsigned size);

void setupCandles(short count, short flags)
{
    candles.count = count;
    candles.capacity = count;
    for (int i = 0; i < count; ++i)
        copyVector(&candles.positions[i], &emptyFlame);
    createCandles(candles.positions, 0, &candles.count, count, flags);
}

void reserveFlameContacts(short capacity)
{
    flameContacts.count = 0;
    flameContacts.capacity = capacity;
    for (int i = 0; i < capacity; ++i)
        copyVector(&flameContacts.positions[i], &emptyFlame);
}

void startFlameContacts()
{
    if (flameContacts.capacity >= 32 || flameContacts.capacity < flameContacts.count)
        return;
    createFlameContact(flameContacts.positions, flameContacts.capacity);
}

void clearFlameLights()
{
    memset(flameLights[0], 0, sizeof(flameLights[0]));
    memset(flameLights[1], 0, sizeof(flameLights[1]));
}

void setupFlames(unsigned short group, short count, signed char type, signed char contact, short flags)
{
    if (contact == 1)
        flameContacts.count += count;
    flames[group].capacity = count;
    flames[group].count = count;
    for (int i = 0; i < count; ++i)
        copyVector(&flames[group].positions[i], &emptyFlame);
    switch (type) {
    case 0:
        createTorches(flames[group].positions, flameLights[group], &flames[group].count, flames[group].capacity, flags);
        break;
    case 2:
        createTorches(flames[group].positions, 0, &flames[group].count, flames[group].capacity, flags);
        break;
    case 1:
        createLanterns(flames[group].positions, flameLights[group], &flames[group].count, flames[group].capacity, flags);
        break;
    case 3:
        createLanterns(flames[group].positions, 0, &flames[group].count, flames[group].capacity, flags);
    }
}
