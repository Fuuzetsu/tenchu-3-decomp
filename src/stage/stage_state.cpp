#include "enemy_data.h"
#include "environment.h"
#include "fade.h"
#include "linkage.h"
#include "model_draw.h"
#include "stage.h"
#include "stage_resources.h"

DATA_SECTION short currentStage = 0;
DATA_SECTION short missionNumber = 0;
DATA_SECTION short enemyLayout = 0;

DATA_SECTION float fogStart = 0;
DATA_SECTION float fogEnd = 0;
DATA_SECTION float fogScale = 0;
DATA_SECTION float fogRangeSquared = 0;
DATA_SECTION int fogRangeLimit = 0;
DATA_SECTION FogColorBytes fogColor = {};
DATA_SECTION FogColorBytes savedFogColor = {};
DATA_SECTION int stageValue674 = 0;
DATA_SECTION short screenFadeAlpha = 0;
DATA_SECTION unsigned renderFrame = 0;

// The retail sky mask takes the address but ignores the two bounds.
DATA_SECTION Vec4 skyBounds[2] = {};
// The skipped model-release scan has a 400-byte list before pauseMessage.
DATA_SECTION ModelRequest previousRequests[100] = {};
