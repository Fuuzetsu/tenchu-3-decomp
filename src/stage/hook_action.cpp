#include "item_use.h"

void useIronSpike(Actor *actor)
{
#define HOOK_ID 1
#include "hook_action.inl"
#undef HOOK_ID
}

void useRetrievingHook(Actor *actor)
{
#define HOOK_ID 2
#include "hook_action.inl"
#undef HOOK_ID
}
