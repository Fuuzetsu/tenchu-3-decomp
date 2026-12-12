#include "linkage.h"
#include "stage.h"
#include "weapon_effects.h"

DATA_SECTION Wind *stageWind = 0;
DATA_SECTION WeaponMaster *weaponMaster = 0;

Wind *startWind(float horizontal, float vertical, int period)
{
    Wind *wind;
    if (stageWind)
        destroyTask(stageWind);
    wind = (Wind *)createTask(updateWind, 0, sizeof(Wind), "wind");
    wind->group = 17;
    zeroVector(&wind->velocity);
    wind->horizontal = horizontal;
    wind->vertical = vertical;
    wind->change.x = (randomUnit() + (-0.5f)) * 0.1f * horizontal;
    wind->change.y = (randomUnit() + (-0.5f)) * 0.1f * vertical;
    wind->change.z = (randomUnit() + (-0.5f)) * 0.1f * horizontal;
    wind->period = period;
    wind->remaining = randomBelow(wind->period);
    wind->phase = 0;
    stageWind = wind;
    return stageWind;
}

void updateWind(void *data)
{
    Wind *wind = (Wind *)data;
    if (stageSignals & 1) {
        stageWind = 0;
        destroyTask((Task *)data);
        return;
    }
    switch (wind->phase) {
    case 0:
        wind->change.x = (randomUnit() + (-0.5f)) * 0.1f * wind->horizontal;
        wind->change.y = (randomUnit() + (-0.5f)) * 0.1f * wind->vertical;
        wind->change.z = (randomUnit() + (-0.5f)) * 0.1f * wind->horizontal;
        wind->remaining = randomBelow(wind->period);
        ++wind->phase;
        break;
    case 1:
        wind->velocity.x += wind->change.x;
        wind->velocity.z += wind->change.z;
        if (wind->velocity.x > 0.0f && wind->velocity.x > wind->horizontal)
            wind->velocity.x = wind->horizontal;
        if (wind->velocity.x < 0.0f && wind->velocity.x < -wind->horizontal)
            wind->velocity.x = -wind->horizontal;
        if (wind->velocity.z > 0.0f && wind->velocity.z > wind->horizontal)
            wind->velocity.z = wind->horizontal;
        if (wind->velocity.z < 0.0f && wind->velocity.z < -wind->horizontal)
            wind->velocity.z = -wind->horizontal;
        wind->velocity.y += wind->change.y;
        if (wind->velocity.y > 0.0f && wind->velocity.y > wind->vertical)
            wind->velocity.y = wind->vertical;
        if (wind->velocity.y < 0.0f)
            wind->velocity.y = 0.0f;
        if (wind->remaining)
            --wind->remaining;
        else
            wind->phase = 0;
        break;
    }
}

void createGust(const Vec4 *center, float strength, float radius, float radiusStep)
{
    WeaponMaster *system = weaponMaster;
    int slot;
    Gust *field;
    if (system) {
        field = system->gusts;
        for (slot = 0; slot < 8; ++slot) {
            if (!(field->flags & 1)) {
                copyVector(&field->center, center);
                field->strength = strength;
                field->radius = radius;
                field->radiusStep = radiusStep;
                field->flags |= 1;
                break;
            }
            ++field;
        }
    }
}

Gust *getGust(int index)
{
    Gust *field = 0;
    WeaponMaster *system = weaponMaster;
    if (system)
        field = &system->gusts[index & 7];
    return field;
}

void sampleClothWind(const Vec4 *position, Vec4 *wind)
{
    Vec4 amount, outward;
    int slot;
    Gust *zone;
    setOrigin(&amount);
    zone = getGust(0);
    if (zone) {
        for (slot = 0; slot < 8; ++slot) {
            if ((zone->flags & 1) && distanceXYZ(&zone->center, position) < zone->radius) {
                subtractPosition(&outward, position, &zone->center);
                normalizeXYZ(&outward);
                scaleXYZInPlace(&outward, zone->strength * 50.0f);
                addPosition(&amount, &outward);
            }
            ++zone;
        }
    }
    if (stageWind) {
        amount.x += stageWind->velocity.x;
        amount.y += stageWind->velocity.y;
        amount.z += stageWind->velocity.z;
    }
    amount.x *= -1.0f;
    amount.z *= -1.0f;
    wind->x = amount.x;
    wind->y = amount.y;
    wind->z = amount.z;
}
