// Stand-ins for callbacks whose selection is tested independently of execution.
#include "item_actions.h"
#include <cassert>

void throwIronSpike(void *) { assert(false); }
void launchHook(void *) { assert(false); }
void stopHook(void *) { assert(false); }
void useRevivalItem(void *) { assert(false); }
void bounceRevivalItem(void *) { assert(false); }
void landRevivalItem(void *) { assert(false); }
void throwSpreadShot(void *) { assert(false); }
void hitSpreadShot(void *) { assert(false); }
void launchPinwheel(void *) { assert(false); }
void bouncePinwheel(void *) { assert(false); }
void landPinwheel(void *) { assert(false); }
