#include "stage.h"
#include "stage_ripple.h"

#define STANDING
void updateStandingSpray(void *task)
#include "spray_motion.inl"

void updateWaterSpray(void *task)
#include "spray_motion.inl"

#define FINE
void updateFineSpray(void *task)
#include "spray_motion.inl"
