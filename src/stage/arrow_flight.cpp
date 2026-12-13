#include "weapon_effects.h"
#include "actor_events.h"
#include "body_list.h"
#include "camera_control.h"
#include "enemy.h"
#include "fire_effect.h"
#include "model_motion.h"
#include "projection.h"
#include "replay_effects.h"
#include "view.h"

#define REGISTER_WHEN_READY()                      \
    if (current->timer-- < 0) {                    \
        registerActor(current);                    \
        current->flags |= 1;                       \
        playActorSound(3004, current);             \
        ++current->phase;                          \
    }

#define FACE_VELOCITY()                                                                            \
    directionAngles(&current->model.rotation, &current->velocity);                                  \
    applyRotationX(&current->model.transform, &identity, current->model.rotation.x);                  \
    applyRotationY(&current->model.transform, &current->model.transform, current->model.rotation.y)

void updateFireArrow(void *data)
{
    int active = 0;
    WeaponEffect *current = (WeaponEffect *)data;
    WeaponPreset *geometry;
    switch (current->phase) {
    case 0:
        REGISTER_WHEN_READY()
    case 1:
        addPosition(&current->model.position, &current->velocity);
        FACE_VELOCITY();
        if (current->contact) {
            current->update = burstFireArrow;
            current->phase = 0;
            burstFireArrow(data);
            current->source = 0;
            stopFireEffect(current->fire);
            return;
        }
        if (traceFlyingModel(current, 0)) {
            subtractPositionInPlace(&current->model.position, &current->velocity);
            current->update = burstFireArrow;
            current->alternate = 0;
            current->phase = 0;
            current->source = 0;
            stopFireEffect(current->fire);
            return;
        }
        scaleXYZInPlace(&current->velocity, 0.9998f);
        current->velocity.y += 0.09f;
    }
    setTranslation(&current->model.transform, &current->model.position);
    geometry = &weaponPresets[current->preset];
    setProjection(&current->model.transform);
    transformVector(&current->position, &geometry->end);
    current->contact = 0;
    drawFlyingModel(current);
}

void burstFireArrow(void *data)
{
    WeaponEffect *current = (WeaponEffect *)data;
    current->contact = 0;
    switch (current->phase) {
    case 0:
        current->damage = 50;
        current->radius = 10;
        current->shape = 3;
        current->collisionFlags |= 5;
        assignActorSerial(current);
        recordNoise(&current->model.position, 6250000);
        shakeCamera(-1, 1, 0, &current->model.position);
        createFireBurst(&current->model.position);
        playActorSound(28, current);
        createGust(&current->model.position, 10, 100, 20);
        if (!(current->flags & 1)) {
            registerActor(current);
            current->flags |= 1;
        }
        current->timer = 8;
        ++current->phase;
    case 1:
        current->radius += 20;
        if (current->timer-- < 0) {
            unregisterActor(current);
            current->flags &= ~1;
            current->update = cancelWeaponEffect;
        }
    }
}

#define WAIT_TO_FADE()                     \
    if (current->timer-- < 0) {            \
        current->timer = 30;               \
        ++current->phase;                  \
    }

#define FADE_ARROW()                               \
    if (current->timer-- < 0) {                    \
        current->update = cancelWeaponEffect;      \
        return;                                    \
    }                                              \
    current->model.lightScale.w *= 0.68f

void updateArrow(void *data)
{
    WeaponEffect *current = (WeaponEffect *)data;
    float inset;
    Matrix4 basis;
    switch (current->phase) {
    case 0:
        REGISTER_WHEN_READY()
    case 1:
        addPosition(&current->model.position, &current->velocity);
        scaleXYZInPlace(&current->velocity, 0.9998f);
        current->velocity.y += 0.09f;
        FACE_VELOCITY();
        if (current->source && current->contactType == 1) {
            current->shape = 0;
            current->bodyType = 0;
            current->timer = 10;
            ++current->phase;
            createItemLight(&current->position);
            break;
        }
        if (current->contact && current->contact != current->owner) {
            current->model.parentJoint = findContactJoint(current);
            if (current->model.parentJoint <= 0) {
                current->timer = 10;
                ++current->phase;
                createItemLight(&current->position);
            } else {
                inset = 0.7f;
                playActorSound(17, current);
                current->phase = 0;
                current->update = updateEmbeddedArrow;
                current->model.parent = current->parent;
                subtractPositionInPlace(&current->model.position, &current->target);
                if (current->jointDistanceSquared > 400)
                    inset = 0.35f;
                scaleXYZInPlace(&current->model.position, inset);
                setOrigin(&current->target);
                attachmentMatrix(&basis, current->parent, current->model.parentJoint, 0);
                setTranslation(&basis, &current->target);
                setTranslation(&current->model.transform, &current->model.position);
                inverseMatrix(&basis, &basis);
                multiplyMatrices(&current->model.joints[0].current, &basis, &current->model.transform);
                if (weaponMaster)
                    current->embeddingIndex = weaponMaster->embeddingCount++;
                else
                    current->embeddingIndex = 1;
                current->timer = 180;
            }
            unregisterActor(current);
            current->flags &= ~1;
            break;
        }
        if (traceFlyingModel(current, 1)) {
            current->timer = 10;
            ++current->phase;
            unregisterActor(current);
            current->flags &= ~1;
            createItemLight(&current->position);
        }
        break;
    case 2:
        WAIT_TO_FADE()
        break;
    case 3:
        FADE_ARROW();
    }
    setTranslation(&current->model.transform, &current->model.position);
    drawFlyingModel(current);
}

void updateEmbeddedArrow(void *data)
{
    WeaponEffect *current = (WeaponEffect *)data;
    Matrix4 basis;
    if (current->parent && (current->parent->renderFlags & 0x400)) {
        current->update = cancelWeaponEffect;
        return;
    }
    if (!enemyShutdown) {
        switch (current->phase) {
        case 0:
            if (current->embeddingIndex + 4 < weaponMaster->embeddingCount) {
                current->timer = 10;
                ++current->phase;
            } else {
                if (current->timer-- > 0)
                    break;
                current->timer = 10;
                ++current->phase;
            }
            break;
        case 1:
            WAIT_TO_FADE()
            break;
        case 2:
            FADE_ARROW();
        }
        attachmentMatrix(&basis, current->model.parent, current->model.parentJoint, current->model.attachmentMode);
        multiplyMatrices(&current->model.transform, &basis, &current->model.joints[0].current);
    }
    drawFlyingModel(current);
}
