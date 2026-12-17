#include "attack_selection.h"
#include "settings.h"
#include "view.h"

int attackStickBeyond(Actor *actor, float angle)
{
    float heading, delta;
    if (actor->stickSpeed > 1) {
        heading = wrapAngle(actor->lighting.rotation.y - (*actor->cameraSlot)->angles.y - 3.1415927f);
        delta = absoluteValue(wrapAngle(3.1415927f - actor->lastStickHeading - heading));
        if (delta > angle)
            return 1;
    }
    return 0;
}

int useDirectionalAttack(Actor *actor)
{
    float threshold = releaseLanguage == Japanese ? 2.3561945f : 0.2617994f;
    return attackStickBeyond(actor, threshold);
}

int useReverseAttack(Actor *actor)
{
    return attackStickBeyond(actor, 2.3561945f);
}
