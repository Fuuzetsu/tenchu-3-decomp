#include "item_manager.h"
#include "linkage.h"

DATA_SECTION ItemManager *itemManager = 0;

// The item update seeds the counter from the frame number. Contacts
// take turns using their real collision shape, one in four per call.
int staggerItemContact(CollisionBody *body, signed char type, signed char shape)
{
    unsigned char phase;
    ++itemManager->contactIndex;
    phase = itemManager->contactIndex & 3;
    if (!phase) {
        body->bodyType = type;
        body->shape = shape;
    } else {
        body->bodyType = 0;
        body->shape = 0;
    }
    return phase;
}
