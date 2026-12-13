#include "attachment.h"
#include "enemy.h"
#include "item_actions.h"
#include "model_draw.h"
#include "model_motion.h"
#include "view.h"
#include "weapon_effects.h"

void initFlyingEffect(void *data)
{
    WeaponEffect *current = (WeaponEffect *)data;
    int active = 0;
    WeaponPreset *geometry = &weaponPresets[current->preset];
    float range;
    initBaseMotion(&current->model, 0);
    setOrigin(&current->velocity);
    current->model.viewDetail[1] = 128;
    current->model.viewDetail[0] = 128;
    current->model.lightScale.w = 128;
    if (!current->parent) {
        copyVector(&current->model.position, &current->owner->position);
        applyRotationY(&current->model.transform, &identity, current->owner->rotation.y);
    } else {
        current->model.nearest[0] = current->parent->nearest[0];
        current->model.nearest[1] = 1;
        current->model.nearest[2] = 2;
        current->model.nearest[3] = 0;
        jointPosition(&current->model.position, current->parent, current->joint);
        applyRotationY(&current->model.transform, &identity, current->parent->rotation.y);
    }
    current->alternate = redrawPairedAttachment;
    current->update = updateFireArrow;
#include "arrow_velocity.inl"
    initBody(current, &current->model.position, &current->model.rotation, 15, 10, ItemCodeBase + 18);
    current->bodyType = 0;
    current->shape = 2;
    current->damageFlags = 0xcf0002;
    current->flags9a = 0;
    current->flags9b = 0;
    current->collisionFlags = 4;
    current->damage = 50;
    current->timer = 0;
    current->parent = 0;
    setTranslation(&current->model.transform, &current->model.position);
    drawFlyingModel(current);
}

void updateLooseEffect(void *data)
{
    WeaponEffect *current = (WeaponEffect *)data;
    int active = 0;
    float range;
    switch (current->phase) {
    case 0:
        initBaseMotion(&current->model, 0);
        setOrigin(&current->model.position);
        zeroVector(&current->model.rotation);
        setOrigin(&current->velocity);
        current->model.lightScale.w = 128;
        current->model.nearest[0] = current->parent->nearest[0];
        current->model.nearest[1] = 1;
        current->model.nearest[2] = 2;
        current->model.nearest[3] = 30;
        current->model.viewDetail[1] = 128;
        current->model.viewDetail[0] = 128;
        current->alternate = redrawPairedAttachment;
        ++current->phase;
    case 1:
        if (current->parent) {
            attachModel(&current->model, current->parent, current->joint, 0);
            ++current->phase;
        }
        break;
    case 2:
        if (enemyShutdown)
            break;
        attachmentMatrix(&current->model.transform, current->model.parent, current->model.parentJoint,
                         current->model.attachmentMode);
        jointPosition(&current->model.position, current->parent, current->joint);
        if (current->parent->renderFlags & 0x60000000) {
            current->model.unknown40 = 0;
            current->update = updateArrow;
            if (current->parent->renderFlags & 0x40000000)
                current->flags &= ~2;
#include "arrow_velocity.inl"
            initBody(current, &current->model.position, &current->model.rotation, 15, 10, ItemCodeBase + 31);
            current->bodyType = 2;
            current->shape = 2;
            current->damageFlags = 0x40000;
            current->flags9a = 0;
            current->flags9b = 0;
            current->collisionFlags |= 4;
            current->damage = 10;
            current->timer = 3;
            current->parent->renderFlags &= ~0x60000000;
            current->parent = 0;
        }
    }
    setTranslation(&current->model.transform, &current->model.position);
    drawFlyingModel(current);
}
