#include "item_use.h"
#include "item_manager.h"

// Normal use and equipment changes share the transition into behavior 6.
#define SELECT_ITEM(action)                                              \
    if ((actor->stateFlags & 2) && !(actor->stateFlags & StateOnWall)) { \
        actor->stateFlags &= ~2;                                         \
        actor->itemMotion.blendFrames = 10;                              \
    } else {                                                             \
        actor->itemMotion.blendFrames = 0;                               \
    }                                                                    \
    actor->itemMotion.code = code;                                       \
    setActorBehavior(actor, 6);                                          \
    setActorAction(actor, action)

int startItemAction(Actor *actor, int code)
{
    actor->actionItemCode = code;
    switch (code) {
    case 10000: case 10001: case 10002: case 10003: case 10004:
    case 10005: case 10006: case 10007: case 10008: case 10009:
    case 10010: case 10011: case 10012: case 10013: case 10014:
    case 10015: case 10017: case 10018: case 10020: case 10023:
    case 10024: case 10025: case 10026: case 10027: case 10029:
    case 10030: case 10041: case 10042: case 10043: case 10046:
    case 10048: case 10050: case 10051: case 10058: case 10059:
        SELECT_ITEM(90);
        actor->updateAction(actor);
        break;
    case 10032: case 10033: case 10034: case 10035: case 10036:
    case 10037: case 10038: case 10039: case 10040: case 10047:
        SELECT_ITEM(84);
        changeEquipmentAction(actor);
        break;
    case 10044:
        playItemAlert(actor, actor->playerIndex);
        return 0;
    default:
        return 0;
    }
    return 1;
}

int useActorItem(Actor *actor)
{
    int code, state;
    if (itemManager->usesThisFrame >= 6)
        return 0;
    // Once an item effect is active, apply the same restrictions as
    // during its animation without changing the actor's current state.
    state = actor->stateFlags;
    if (actor->statusFlags & StatusCamouflaged)
        state |= StateConcealed;
    else if (actor->statusFlags & StatusDisguised)
        state |= StateDisguise;
    code = useSelectedItem(state, &actor->bag);
    if (startItemAction(actor, code)) {
        ++itemManager->usesThisFrame;
        return 1;
    }
    return 0;
}
