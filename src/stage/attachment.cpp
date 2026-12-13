#include "attachment.h"
#include "controller.h"
#include "enemy.h"
#include "model_motion.h"

extern "C" void *memset(void *dest, int value, unsigned size);

#define SHORT_ATTACHMENT (id == 24 || id == 3 || id == 14 || id == 0)

ActorAttachment *createAttachment(int id, int mode, ModelLighting *model, Actor *actor)
{
    ActorAttachment *current;
    int bytes;
    if (SHORT_ATTACHMENT)
        bytes = sizeof(ActorAttachment);
    else
        bytes = sizeof(EquipmentAttachment);
    current = (ActorAttachment *)createTask(updateModelAttachment, 0x2454, bytes, "Weapon");
    current->frame = 0;
    current->phase = 0;
    current->id = id;
    current->trailIndex = 0;
    current->children[0] = 0;
    current->children[1] = 0;
    current->trailFrame = 0;
    current->owner = actor;
    current->parentModel = model;
    current->mode = mode;
    zeroVector(&current->lighting.rotation);
    enemyShutdown = 0;
    if (!SHORT_ATTACHMENT) {
        memset(((EquipmentAttachment *)current)->work, 0, sizeof(((EquipmentAttachment *)current)->work));
        ((EquipmentAttachment *)current)->area = 0;
    }
    switch (id) {
    case 24:
        current->mode = 9;
        current->children[1] = createAttachment(18, 5, model, actor);
        current->update = updatePairedAttachment;
        break;
    case 18:
        current->mode = 4;
        current->lighting.rotation.y = 0.0f;
        current->lighting.rotation.x = 0.0f;
        break;
    case 19:
        if (mode == 5)
            current->children[1] = createAttachment(19, 7, model, actor);
        else
            current->lighting.rotation.y = 3.1415927f;
        break;
    case 6: case 7: case 20: case 28:
        if (mode == 5)
            current->children[1] = createAttachment(id, 7, model, actor);
        else {
            current->lighting.rotation.x = 3.1415927f;
            current->lighting.rotation.y = 3.1415927f;
        }
        break;
    case 14:
        current->update = updatePairedAttachment;
        current->children[1] = createAttachment(15, 7, model, actor);
        current->children[1]->lighting.rotation.y = 3.1415927f;
        current->children[1]->lighting.rotation.x = 3.1415927f;
        break;
    case 0: case 3:
        current->update = updateEmptyAttachment;
        break;
    case 34:
        current->children[1] = createAttachment(35, 7, model, actor);
    }
    if (onlineSessionActive() && !isSessionHost()) {
        switch (id) {
        case 14: case 24:
            current->update = updateRemotePair;
            break;
        case 0: case 3:
            current->update = updateRemoteEmpty;
            break;
        default:
            current->update = updateRemoteAttachment;
        }
    }
    return current;
}

void retireAttachment(void *data)
{
    ActorAttachment *item = (ActorAttachment *)data;
    switch (item->phase) {
    case 0:
        ++item->phase;
        break;
    case 1:
        releaseLegacyModel(&item->lighting);
        destroyTask(item);
    }
}

#define RETIRE_CHILD()                                    \
    current->children[1]->update = retireAttachment;        \
    current->children[1]->alternate = 0;                   \
    current->children[1]->phase = 0

ActorAttachment *replaceAttachment(int id, int mode, ActorAttachment *current)
{
    ActorAttachment *pair, *newItem, *item;
    current->alternate = 0;
    if (current->id == 24 || current->id == 14 || current->id == 34) {
        RETIRE_CHILD();
        current->update = retireAttachment;
        current->phase = 0;
        pair = createAttachment(id, mode, current->parentModel, current->owner);
        return pair;
    }
    if (current->id == 0 || current->id == 3) {
        current->update = retireAttachment;
        current->phase = 0;
        newItem = createAttachment(id, mode, current->parentModel, current->owner);
        return newItem;
    }
    if (current->children[1]) {
        RETIRE_CHILD();
    }
    current->phase = 100;
    current->id = id;
    current->trailIndex = 0;
    current->children[0] = 0;
    current->children[1] = 0;
    current->trailFrame = 0;
    current->mode = mode;
    zeroVector(&current->lighting.rotation);
    switch (id) {
    case 0: case 3: case 14: case 24: case 34:
        current->update = retireAttachment;
        current->phase = 0;
        item = createAttachment(id, mode, current->parentModel, current->owner);
        return item;
    case 18:
        current->mode = 4;
        current->lighting.rotation.y = 0.0f;
        current->lighting.rotation.x = 0.0f;
        break;
    case 19:
        if (mode == 5)
            current->children[1] = createAttachment(19, 7, current->parentModel, current->owner);
        else
            current->lighting.rotation.y = 3.1415927f;
        break;
    case 6: case 7: case 20: case 28:
        if (mode == 5)
            current->children[1] = createAttachment(id, 7, current->parentModel, current->owner);
        else
            current->lighting.rotation.z = 3.1415927f;
    }
    return current;
}

void freeAttachment(ActorAttachment *current)
{
    if (current->children[1]) {
        RETIRE_CHILD();
    }
    current->update = retireAttachment;
    current->alternate = 0;
    current->phase = 0;
}
