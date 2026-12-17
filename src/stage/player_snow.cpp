#include "character.h"
#include "snowfall.h"
#include "stage_props.h"
#include "stage_snow.h"

// This call folds with the other return-zero hooks on Xbox.
int prepareSnowStage(int) { return 0; }

void startPlayerSnow(Actor *)
{
    int status = prepareSnowStage(1);
    startSnowfall();
    startPoolSteam();
    if (stageLayout == Ayame)
        startSnowTracks(playerActors[0], 0.85f);
    else
        startSnowTracks(playerActors[0], 1);
}
