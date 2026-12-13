#include "cut_lights.h"
#include "special_damage.h"

void triggerCutLight(Actor *actor, Vec4 *value, unsigned short joint, int type)
{
    switch (type) {
    case 0:
        growJewel(&actor->lighting, joint);
        break;
    case 1:
        lightJewel(&actor->lighting, joint);
        break;
    case 2:
        flashBell(&actor->lighting, joint);
        break;
    case 3:
        growBell(&actor->lighting, joint);
        break;
    case 4:
        lightBell(&actor->lighting, joint);
        break;
    case 5:
        createWandLight(actor->attachment);
        break;
    case 6:
        startCutFade(&actor->lighting, (unsigned short)truncateFloat(value->x),
                     (unsigned short)truncateFloat(value->y));
        break;
    case 7:
        createCutFuse(&actor->lighting, joint, value);
        break;
    case 8:
        createHealingLights(&actor->lighting, (short)truncateFloat(value->x));
        break;
    case 9:
        createAyameSparks(actor->attachment, &actor->lighting, joint);
        break;
    case 10:
        startCutLightning(&actor->lighting);
        break;
    case 11:
        createWarmHealingLights(&actor->lighting, (short)truncateFloat(value->x));
        break;
    case 12:
        startCutSparks(&actor->lighting);
        break;
    case 13:
        createIzaLight(actor->attachment, 0);
    }
}
