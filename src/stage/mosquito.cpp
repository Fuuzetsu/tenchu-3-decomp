#include "effect_render.h"
#include "effect_vertices.h"
#include "flying_effects.h"
#include "screen.h"
#include "stage.h"
#include "view.h"

void drawMosquito(void *task)
{
    FlyingSprite *bug = (FlyingSprite *)task;
    int total = 1;
    ApiMatrix view, world;
    ApiVector4 center;
    ScreenPoint point;
    int screen;
    if (!bug->phase)
        return;
    if (positionIsActive(bug->target) && distanceXYZ(bug->target, &primaryCamera->eye) < 2000) {
        if (gameFlags & SplitScreen)
            total = 2;
        point.x = 0;
        point.y = 0;
        point.z = 0;
        point.color = 0xc0404040;
        for (screen = 0; screen < total; ++screen) {
            center = ApiVector4(0, 0, 0, 1);
            effectView(screen, &view);
            apiIdentity(&world);
            world.rows[3].x = FLOAT_COMPONENT(bug->position.x);
            world.rows[3].y = -bug->position.y;
            world.rows[3].z = FLOAT_COMPONENT(bug->position.z);
            apiTransform4(&center, &center, &world);
            apiTransform4(&center, &center, &view);
            if (rejectEffect(screen, center))
                continue;
            beginEffect(screen);
            appendEffectWord(EFFECT_ADDRESS((drawSolidList<PointList, InverseSourceAlpha>)));
            appendEffectFloat(center.z);
            appendEffectWord(WorldColorFormat);
            appendEffectWord(sizeof(ScreenPoint));
            appendEffectMatrix(&world);
            appendEffectPosition(point.x, point.y, point.z);
            appendEffectWord(point.color);
            appendEffectWord(1);
            endEffect();
        }
    }
}
