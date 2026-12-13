#include "wall_cling.h"
#include "actor_events.h"
#include "character.h"
#include "linkage.h"

DATA_SECTION WallView wallViews[3] = {
    {1.5707964f, -1.5707964f, 0, 149, 150, -1.5707964f, 1.5707964f, 0, 21, 23, 22, 151, 152, 2, 1},
    {3.1415927f, 0, 1.5707964f, 149, 150, -1.5707964f, 1.5707964f, 0, 26, 28, 27, 151, 152, 2, 1},
    {3.1415927f, 0, -1.5707964f, 150, 149, 1.5707964f, -1.5707964f, 0, 31, 32, 33, 152, 151, 1, 2}
};

DATA_SECTION ActorFrameEvent wallStepA[] = {
    {38, FrameEffect, 1, 2}, {38, FrameFootstep, 2, 0},
    {57, FrameEffect, 1, 3}, {57, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent wallStepB[] = {
    {38, FrameEffect, 1, 3}, {38, FrameFootstep, 2, 0},
    {57, FrameEffect, 1, 2}, {57, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent rikimaruHide[] = {
    {36, FrameSound, 65, 0}, {78, FrameSound, 67, 0}, {104, FrameSound, 33, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameHide[] = {
    {22, FrameSound, 65, 0}, {57, FrameSound, 67, 0}, {97, FrameSound, 33, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent rikimaruReveal[] = {
    {12, FrameSound, 67, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameReveal[] = {
    {8, FrameSound, 67, 0}, {-1, FrameEnd, ~0u, ~0u}
};

int wantsAnimalCall(Actor *actor)
{
    if ((activeSkills[actor->playerIndex] & MimicAnimals) &&
        (actor->buttons & LeftTrigger) && (actor->recentButtons & ButtonB))
        return 1;
    return 0;
}

int wantsWallCamouflage(Actor *actor)
{
    if ((activeSkills[actor->playerIndex] & WallCamouflage) &&
        (actor->buttons & LeftTrigger) && (actor->pressedButtons & LeftThumb))
        return 1;
    return 0;
}
