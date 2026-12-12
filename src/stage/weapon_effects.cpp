#include "fire_effect.h"
#include "stage.h"
#include "linkage.h"
#include "model_motion.h"
#include "packet_api.h"
#include "resource.h"
#include "weapon_effects.h"

extern LegacyModel sharedWeaponMesh;
int checkModelResource(void *data, int mode);

DATA_SECTION int weaponOffsets[] = {
    0, 223744, 10480, 23920, 31760, 37808, 45760, 46576,
    86544, 94384, 101584, 109168, 124240, 131024, 138384, 153024,
    169504, 174928, 193088, 199184, 204608, 209616, 218304, 221152,
    55, 56, -1
};

DATA_SECTION WeaponPreset weaponPresets[36] = {
    {94, 23920, 40, 0, {0, 0, 0, 1}, {0, 0, -86, 1}},
    {94, 23920, 40, 0, {0, 0, 0, 1}, {0, 0, -86, 1}},
    {94, 131024, 40, 0x80000000, {0, 0, 0, 1}, {0, 0, 42, 1}},
    {94, 23920, 40, 0, {0, 0, 0, 1}, {0, 0, -86, 1}},
    {94, 86544, 40, 0, {0, 0, 0, 1}, {0, 0, -88, 1}},
    {94, 0, 40, 0, {0, 0, 0, 1}, {0, 0, -100, 1}},
    {94, 131024, 40, 0x80000000, {0, 0, 0, 1}, {0, 0, 42, 1}},
    {94, 223744, 40, 0x80000000, {0, 0, 0, 1}, {0, 0, 42, 1}},
    {94, 10480, 40, 0x80000000, {0, 0, 0, 1}, {0, 0, -86, 1}},
    {94, 23920, 40, 0, {0, 0, 0, 1}, {0, 0, -86, 1}},
    {94, 31760, 200, 0x80000000, {0, 0, 60, 1}, {0, 0, -175, 1}},
    {94, 23920, 40, 0xf000, {0, 0, 0, 1}, {0, 0, -86, 1}},
    {94, 37808, 40, 0, {0, 0, 0, 1}, {0, 0, -100, 1}},
    {94, 45760, 40, 0, {0, 0, 0, 1}, {0, 0, -86, 1}},
    {94, 46576, 40, 0x80000000, {0, 0, 0, 1}, {0, 0, -86, 1}},
    {94, 86544, 40, 0, {0, 0, 0, 1}, {0, 0, -88, 1}},
    {94, 94384, 40, 0, {0, 0, 0, 1}, {0, 0, -300, 1}},
    {94, 101584, 40, 0x80000000, {0, 0, 63, 1}, {0, 0, -179.5f, 1}},
    {94, 109168, 40, 0x80000000, {0, 0, 86, 1}, {0, 0, -86, 1}},
    {94, 124240, 40, 0x80000000, {0, 0, 0, 1}, {0, 0, -20, 1}},
    {94, 131024, 40, 0x80000000, {0, 0, 0, 1}, {0, 0, 42, 1}},
    {94, 138384, 40, 0x80000000, {0, 0, 0, 1}, {0, 0, -150, 1}},
    {94, 153024, 40, 0x80000000, {0, 0, 0, 1}, {0, 0, -86, 1}},
    {94, 169504, 40, 0, {0, 0, 0, 1}, {0, 0, -80, 1}},
    {94, 174928, 40, 0x80000000, {0, 0, 0, 1}, {0, 0, -86, 1}},
    {94, 193088, 40, 0, {0, 0, 0, 1}, {0, 0, -80, 1}},
    {94, 199184, 40, 0, {0, 0, 0, 1}, {0, 0, -80, 1}},
    {94, 204608, 40, 0, {0, 0, 0, 1}, {0, 0, -80, 1}},
    {94, 209616, 40, 0, {0, 0, 0, 1}, {0, 0, -80, 1}},
    {94, 86544, 40, 0x80000000, {0, 0, 0, 1}, {0, 0, -88, 1}},
    {94, 23920, 40, 0, {0, 0, 0, 1}, {0, 0, -86, 1}},
    {94, 218304, 40, 0, {0, 0, 18.4f, 1}, {0, 0, -72.6f, 1}},
    {94, 37808, 40, 0, {0, 0, 0, 1}, {0, 0, -100, 1}},
    {94, 221152, 40, 0, {0, 0, 0, 1}, {0, 0, -100, 1}},
    {94, 55, 40, 0, {0, 0, 0, 1}, {0, 0, -80, 1}},
    {94, 56, 40, 0, {0, 0, 0, 1}, {0, 0, -53, 1}},
};

void initWeaponEffects()
{
    WeaponMaster *system;
    WeaponEffect *current;
    unsigned char *resource;
    WeaponPreset *geometry;
    int index;
    system = (WeaponMaster *)createTask(updateWeaponEffects, 0x23f0, sizeof(WeaponMaster), "WepMst");
    system->group = 17;
    system->unknown24 = 0;
    system->unknown22 = 0;
    system->closePhase = 0;
    resource = (unsigned char *)modelResources[94].model;
    for (index = 0; ; ++index) {
        int offset = weaponOffsets[index];
        if (offset != -1)
            checkModelResource(resource + offset, 0);
        else
            break;
    }
    current = system->effects;
    geometry = &weaponPresets[23];
    for (index = 0; index < 32; ++index) {
        initSharedModel(&current->model, &geometry->offset, 0, &sharedWeaponMesh, 0);
        current->frame = 0;
        current->phase = 0;
        current->preset = 23;
        current->timer = 0;
        current->flags = 0;
        current->unknown248 = 0;
        current->active = 0;
        current->owner = 0;
        current->parent = 0;
        current->joint = 0;
        current->contact = 0;
        ++current;
    }
    for (index = 0; index < 8; ++index) {
        setOrigin(&system->gusts[index].center);
        system->gusts[index].radius = 0.0f;
        system->gusts[index].radiusStep = 0.0f;
        system->gusts[index].strength = 0.0f;
        system->gusts[index].flags = 0;
    }
    system->alternate = drawWeaponEffects;
    weaponMaster = system;
}

void stopWeaponEffects()
{
    WeaponMaster *system = weaponMaster;
    if (system)
        system->update = releaseWeaponEffects;
}

void updateWeaponEffects(void *data)
{
    WeaponMaster *system = (WeaponMaster *)data;
    WeaponEffect *current = system->effects;
    int index;
    TaskCallback step;
    for (index = 0; index < 32; ++index) {
        if (current->active) {
            step = current->update;
            step(current);
        }
        ++current;
    }
    selectPacketLayer(1, 0);
    prepareResource(5);
    prepareResource(6);

    Gust *pulse = system->gusts;
    for (index = 0; index < 8; ++index) {
        if (pulse->flags & 1) {
            pulse->radius += pulse->radiusStep;
            pulse->strength *= 0.9f;
            if (pulse->strength <= 0.1f)
                pulse->flags &= ~1;
        }
        ++pulse;
    }
}

void drawWeaponEffects(void *data)
{
    WeaponMaster *system = (WeaponMaster *)data;
    WeaponEffect *current = system->effects;
    int index;
    for (index = 0; index < 32; ++index) {
        if (current->active) {
            TaskCallback step = current->alternate;
            if (step)
                step(current);
        }
        ++current;
    }
    selectPacketLayer(1, 0);
    prepareResource(5);
    prepareResource(6);
}

void releaseWeaponEffects(void *data)
{
    WeaponMaster *system = (WeaponMaster *)data;
    WeaponEffect *current = system->effects;
    int index;
    switch (system->closePhase) {
    case 0:
        ++system->closePhase;
        break;
    case 1:
        for (index = 0; index < 32; ++index) {
            releaseLegacyModel(&current->model);
            ++current;
        }
        destroyTask(system);
        weaponMaster = 0;
        break;
    }
}

WeaponEffect *allocateWeaponEffect(int preset, unsigned short joint, ModelLighting *parent, Actor *owner)
{
    WeaponMaster *manager = weaponMaster;
    WeaponEffect *record;
    int number;
    if (manager) {
        record = manager->effects;
        for (number = 0; number < 32; ++number) {
            if (!record->active) {
                WeaponPreset *geometry;
                switch (preset) {
                default:
                    record->update = initFlyingEffect;
                    record->fire = createFireEffect(&record->position);
                    break;
                case 23: case 26:
                    record->update = updateLooseEffect;
                    break;
                }
                record->frame = 0;
                record->phase = 0;
                record->preset = preset;
                geometry = &weaponPresets[record->preset];
                record->model.resource = record->model.base =
                    (unsigned char *)modelResources[geometry->modelId].model + geometry->offset;
                record->timer = 0;
                record->flags = 0;
                record->unknown248 = 0;
                record->owner = owner;
                record->parent = parent;
                record->model.parent = 0;
                record->model.parentJoint = 0;
                record->joint = joint;
                record->contact = 0;
                record->source = 0;
                record->impactTime = 80;
                record->active = 1;
                if (record->parent)
                    record->parent->renderFlags &= ~0x60000000;
                assignActorSerial(record);
                return record;
            }
            ++record;
        }
    }
    return 0;
}
