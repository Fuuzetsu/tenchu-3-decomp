// Stand-ins for callbacks whose selection is tested independently of execution.
#include "item_actions.h"
#include <cassert>

void throwIronSpike(void *) { assert(false); }
void launchHook(void *) { assert(false); }
void stopHook(void *) { assert(false); }
void throwSpreadShot(void *) { assert(false); }
void hitSpreadShot(void *) { assert(false); }
