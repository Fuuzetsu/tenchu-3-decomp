// The initial sweep includes the distance from the owner's model to
// the release point. Later sweeps start at the item's last position.
#define STEP_ITEM_XZ(item, body)                                           \
    (item)->displacement.x = (body)->velocity.x * (item)->speed;           \
    (item)->displacement.z = (body)->velocity.z * (item)->speed

#define SWEEP_FROM_OWNER(item, body, actor, next)                          \
        (next).x = (body)->velocity.x * (item)->speed + (body)->position.x; \
        (next).z = (body)->velocity.z * (item)->speed + (body)->position.z; \
        (item)->displacement.x = (next).x - (actor)->lighting.position.x;  \
        (item)->displacement.z = (next).z - (actor)->lighting.position.z;  \
        (body)->position.x = (actor)->lighting.position.x;                  \
        (body)->position.z = (actor)->lighting.position.z;                  \
        (item)->flags |= ItemInFlight

#define START_ITEM_STEP_FROM(item, body, actor, next, origin)              \
    if ((item)->flags & ItemInFlight) {                                    \
        STEP_ITEM_XZ(item, body);                                          \
    } else {                                                               \
        (actor) = (origin)->owner;                                         \
        SWEEP_FROM_OWNER(item, body, actor, next);                         \
    }

#define START_ITEM_STEP(item, body, actor, next) \
    START_ITEM_STEP_FROM(item, body, actor, next, item)

#define ITEM_GRAVITY(item)                                                 \
    (item)->displacement.y += 0.5f;                                        \
    (item)->speed -= gameFlags & Timing50Hz ? 0.072f : 0.06f;              \
    if (0.0f >= (item)->speed)                                             \
        (item)->speed = 0.0f

#define CONTACT_ACTION(item, slot) \
    itemDefinitions[(item)->category - ItemCodeBase].actions[slot]
