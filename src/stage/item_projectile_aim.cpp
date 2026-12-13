#include "item_actions.h"
#include "player_camera.h"

void aimDart(WorldItem *item, Vec4 *target)
{
    Actor *actor = item->owner;
    Actor *enemy;
    if (isPlayerActor(actor) && (playerCameraFlags(actor->playerIndex) & LockView)) {
        traceItemAim(item, target, 1000.0f);
        subtractPosition(&item->surfaceNormal, target, &item->position);
        item->surfaceNormal.w = 0.0f;
        normalizeXYZ(&item->surfaceNormal);
    } else {
        itemHeading(&item->surfaceNormal, actor->rotation.y);
        if (!isPlayerActor(actor) && actor->enemyTarget) {
            enemy = actor->enemyTarget;
            jointPosition(&item->surfaceNormal, &enemy->lighting, 20);
            subtractInPlace(&item->surfaceNormal, &item->position);
        } else {
            itemHeading(&item->surfaceNormal, actor->lighting.rotation.y);
        }
    }
    scaleXYZ(target, &item->surfaceNormal, 1000.0f);
    item->surfaceNormal.w = 0.0f;
    normalizeXYZ(&item->surfaceNormal);
    scaleXYZ(&item->displacement, &item->surfaceNormal, itemPower(item->owner) * 24.0f);
}

void aimProjectile(WorldItem *item, Vec4 *target, float speed)
{
    Actor *actor;
    float distance = 1000.0f;
    Actor *enemy;
    actor = item->owner;
    if (isPlayerActor(actor) && (playerCameraFlags(actor->playerIndex) & LockView)) {
        traceItemAim(item, target, 1000.0f);
        subtractPosition(&item->surfaceNormal, target, &item->position);
        item->surfaceNormal.w = 0.0f;
        normalizeXYZ(&item->surfaceNormal);
    } else {
        if (!isPlayerActor(actor) && actor->enemyTarget) {
            enemy = actor->enemyTarget;
            jointPosition(&item->surfaceNormal, &enemy->lighting, 20);
            subtractInPlace(&item->surfaceNormal, &item->position);
        } else {
            item->surfaceNormal.x = -sine(actor->lighting.rotation.y) * 8.0f;
            item->surfaceNormal.z = -cosine(actor->lighting.rotation.y) * 8.0f;
            item->surfaceNormal.y = 1.0f;
            item->surfaceNormal.w = 0.0f;
        }
        normalizeIntoXYZ(&item->surfaceNormal, &item->surfaceNormal);
        scaleXYZ(&item->displacement, &item->surfaceNormal, distance);
        item->displacement.w = 0.0f;
        addDisplacement(target, &item->position, &item->displacement);
    }
    item->surfaceNormal.w = 0.0f;
    normalizeXYZ(&item->surfaceNormal);
    scaleXYZ(&item->displacement, &item->surfaceNormal, itemPower(item->owner) * speed);
}
