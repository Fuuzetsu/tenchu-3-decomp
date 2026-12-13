#include "flying_effects.h"
#include "stage.h"
#include "view.h"

#define DRAW drawMoth
void updateMoth(void *task)
#include "flying_motion.inl"

#define DRAW drawFirefly
#define FIREFLY
void updateFirefly(void *task)
#include "flying_motion.inl"

#define DRAW drawBat
#define CHECK_ORBIT
void updateBat(void *task)
#include "flying_motion.inl"

#define DRAW drawMosquito
#define CHECK_ORBIT
void updateMosquito(void *task)
#include "flying_motion.inl"

void updateFireflyGlow(void *task)
{
    FireflyGlow *glow = (FireflyGlow *)task;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    if (positionIsActive(&glow->center))
        drawFireflyGlow(task);
}
