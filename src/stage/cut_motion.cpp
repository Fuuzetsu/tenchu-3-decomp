#include "blood_effects.h"
#include "model_motion.h"
#include "view.h"

#define SPRAY_DROPS
void updateCutSpray(void *task)
#include "cut_motion.inl"
#undef SPRAY_DROPS

void updateCutStreams(void *task)
#include "cut_motion.inl"
