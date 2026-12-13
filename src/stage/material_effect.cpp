#include "actor_events.h"
#include "screen.h"
#include "stage_snow.h"

void spawnMaterialEffect(Actor *actor, const Vec4 *position)
{
    int i;
    Vec4 delta;
    if (gameFlags & SplitScreen)
        return;
    for (i = 0; i < 3; ++i) {
        delta.x = (randomUnit() + -0.5f) * 60;
        delta.y = 0;
        delta.z = (randomUnit() + -0.5f) * 60;
        delta.w = 0;
        addVector(&delta, position, &delta);
        if (actorMaterial(actor) == 11)
            createSnowSpray(actor, &delta, 1);
        else if (waterRegion(&delta, 0))
            createWaterSpray(&delta, 1);
        else
            createGroundDust2(&delta);
    }
}
