#include "view.h"
#include "environment.h"
#include "linkage.h"

DATA_SECTION Camera cameras[4] = {};
DATA_SECTION Camera *primaryCamera = 0;
DATA_SECTION Camera *secondaryCamera = 0;
DATA_SECTION ViewState primaryView = {};
DATA_SECTION ViewState secondaryView = {};
DATA_SECTION ViewState *activeView = 0;
DATA_SECTION ProjectionSettings viewports[3] = {};
DATA_SECTION Matrix4 identity = {};
DATA_SECTION float projectionDepthMax = 0;
DATA_SECTION int stageValue1d8 = 0;
