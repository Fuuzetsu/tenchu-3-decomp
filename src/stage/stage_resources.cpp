#include "bamboo.h"
#include "legacy_files.h"
#include "model.h"
#include "model_draw.h"
#include "model_motion.h"
#include "save.h"
#include "stage.h"
#include "stage_resources.h"
#include "texture_cache.h"

extern void *graphicsDevice;
// The numbered phases include empty waits and deliberate fallthroughs.
// Moving a break changes the number of scheduler polls before the next read.
#define CURRENT_MODELS stageModels[currentStage][stageLayout]

int loadStage0Resources(StageLoad *load)
{
    int loaded = 0;
    int done = loaded;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
    case 1:
        if (!load->loaded)
            break;
        if (!stageLayout) {
            if (currentStage == 16) {
                if (textureCache.loadGroup("ST16_riki_E.con", 0x200000))
                    loaded = 1;
            } else if (currentStage == 28) {
                if (textureCache.loadGroup("ST28_riki_E.con", 0x200000))
                    loaded = 1;
            } else {
                if (textureCache.loadGroup("ST00_riki_E.con", 0x200000))
                    loaded = 1;
            }
        } else if (stageLayout == 1) {
            if (textureCache.loadGroup("ST00_aya_E.con", 0x200000))
                loaded = 1;
        } else {
            if (textureCache.loadGroup("ST00_tetu_E.con", 0x200000))
                loaded = 1;
        }
        if (loaded)
            ++load->phase;
        break;
    case 2:
        ++load->phase;
    case 3:
        ++load->phase;
        break;
    case 4:
        if (textureCache.loadGroup("mapobj00.con", 0x200000))
            ++load->phase;
        break;
    case 5:
        ++load->phase;
        load->modelPhase = 0;
    case 6:
        ++load->phase;
        load->modelPhase = 0;
    case 7:
        ++load->phase;
        load->request = 0;
        load->modelPhase = 0;
        break;
    case 8:
        if (loadModelRequests(load, CURRENT_MODELS))
            ++load->phase;
        break;
    case 9:
        if (loadStageProps(currentStage))
            ++load->phase;
        break;
    case 10:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage0Resources()
{
    int ready = 1;
    ready = releaseModelRequests(CURRENT_MODELS);
    textureCache.releaseGroup("D:\\Media\\stg_model\\ST00\\mapobj00.con");
    if (!stageLayout) {
        if (currentStage == 16) {
            textureCache.releaseGroup("ST16_riki_E.con");
        } else if (currentStage == 28) {
            textureCache.releaseGroup("ST28_riki_E.con");
        } else {
            textureCache.releaseGroup("ST00_riki_E.con");
        }
    } else if (stageLayout == 1) {
        textureCache.releaseGroup("ST00_aya_E.con");
    } else {
        textureCache.releaseGroup("ST00_tetu_E.con");
    }
    return ready;
}

int loadStage1Resources(StageLoad *load)
{
    int loaded = 0;
    int done = loaded;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
    case 1:
        if (!load->loaded)
            break;
        if (!stageLayout) {
            if (textureCache.loadGroup("ST01_riki_E.con", 0x200000))
                loaded = 1;
        } else if (stageLayout == 1) {
            if (textureCache.loadGroup("ST01_aya_E.con", 0x200000))
                loaded = 1;
        } else {
            loaded = 1;
        }
        if (loaded)
            ++load->phase;
        break;
    case 2:
        ++load->phase;
        break;
    case 3:
        ++load->phase;
        break;
    case 4:
        if (textureCache.loadGroup("mapobj01.con", 0x200000))
            ++load->phase;
        break;
    case 5:
        ++load->phase;
        load->modelPhase = 0;
    case 6:
        ++load->phase;
        load->request = 0;
        load->modelPhase = 0;
        break;
    case 7:
        if (loadModelRequests(load, CURRENT_MODELS))
            ++load->phase;
        break;
    case 8:
        if (loadStageProps(currentStage))
            ++load->phase;
        break;
    case 9:
        load->phase = 50;
        break;
    case 50:
    case 51: case 52: case 53: case 54:
    case 55: case 56: case 57: case 58: case 59:
        initLegacyItem(&bambooModels[load->phase - 50][0], 0, 0, bambooFiles[load->phase - 50][0], 1);
        initLegacyItem(&bambooModels[load->phase - 50][1], 0, 0, bambooFiles[load->phase - 50][1], 1);
        initLegacyItem(&bambooModels[load->phase - 50][2], 0, 0, bambooFiles[load->phase - 50][2], 1);
        ++load->phase;
        break;
    case 60:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage1Resources()
{
    int ready = 1;
    unsigned index, form;
    ready = releaseModelRequests(CURRENT_MODELS);
    for (index = 0; index < 10; ++index) {
        for (form = 0; form < 3; ++form)
            releaseLegacyModel(&bambooModels[index][form]);
    }
    textureCache.releaseGroup("mapobj01.con");
    if (!stageLayout) {
        textureCache.releaseGroup("ST01_riki_E.con");
    } else if (stageLayout == 1) {
        textureCache.releaseGroup("ST01_aya_E.con");
    }
    return ready;
}

int loadStage2Resources(StageLoad *load)
{
    int loaded = 0;
    int done = loaded;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
        break;
    case 1:
        if (!load->loaded)
            break;
        if (!stageLayout) {
            if (textureCache.loadGroup("ST02_riki_E.con", 0x200000))
                loaded = 1;
        } else if (stageLayout == 1) {
            if (textureCache.loadGroup("ST02_aya_E.con", 0x200000))
                loaded = 1;
        } else {
            if (textureCache.loadGroup("ST02_tetu_E.con", 0x200000))
                loaded = 1;
        }
        if (loaded)
            ++load->phase;
        break;
    case 2:
        ++load->phase;
        break;
    case 3:
        ++load->phase;
        load->modelPhase = 0;
        break;
    case 4:
        if (textureCache.loadGroup("mapobj02.con", 0x200000))
            ++load->phase;
        break;
    case 5:
        ++load->phase;
        load->request = 0;
        load->modelPhase = 0;
        break;
    case 6:
        if (loadModelRequests(load, CURRENT_MODELS))
            ++load->phase;
        break;
    case 7:
        if (loadStageProps(currentStage))
            ++load->phase;
        break;
    case 8:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage2Resources()
{
    int ready = 1;
    ready = releaseModelRequests(CURRENT_MODELS);
    textureCache.releaseGroup("D:\\Media\\stg_model\\ST02\\mapobj02.con");
    if (!stageLayout) {
        textureCache.releaseGroup("ST02_riki_E.con");
    } else if (stageLayout == 1) {
        textureCache.releaseGroup("ST02_aya_E.con");
    } else {
        textureCache.releaseGroup("ST02_tetu_E.con");
    }
    return ready;
}

int loadStage3Resources(StageLoad *load)
{
    int loaded = 0;
    int done = loaded;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
    case 1:
        if (!load->loaded)
            break;
        ++load->phase;
        break;
    case 2:
        if (!stageLayout) {
            if (textureCache.loadGroup("ST03_riki_E.con", 0x200000))
                loaded = 1;
        } else if (stageLayout == 1) {
            if (textureCache.loadGroup("ST03_aya_E.con", 0x200000))
                loaded = 1;
        } else {
            if (textureCache.loadGroup("ST03_tetu_E.con", 0x200000))
                loaded = 1;
        }
        if (loaded)
            ++load->phase;
        break;
    case 3:
        ++load->phase;
        break;
    case 4:
        if (textureCache.loadGroup("mapobj03.con", 0x200000))
            ++load->phase;
        break;
    case 5:
        ++load->phase;
        break;
    case 6:
        ++load->phase;
        load->request = 0;
        load->modelPhase = 0;
        break;
    case 7:
        if (loadModelRequests(load, CURRENT_MODELS))
            ++load->phase;
        break;
    case 8:
        if (loadStageProps(currentStage))
            ++load->phase;
        break;
    case 9:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage3Resources()
{
    int ready = 1;
    ready = releaseModelRequests(CURRENT_MODELS);
    textureCache.releaseGroup("mapobj03.con");
    if (!stageLayout) {
        textureCache.releaseGroup("ST03_riki_E.con");
    } else if (stageLayout == 1) {
        textureCache.releaseGroup("ST03_aya_E.con");
    } else {
        textureCache.releaseGroup("ST03_tetu_E.con");
    }
    return ready;
}

int loadStage4Resources(StageLoad *load)
{
    int loaded = 0;
    int done = loaded;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
        break;
    case 1:
        if (!load->loaded)
            break;
        ++load->phase;
        break;
    case 2:
        if (!stageLayout) {
            if (textureCache.loadGroup("ST04_riki_E.con", 0x200000))
                loaded = 1;
        } else if (stageLayout == 1) {
            if (textureCache.loadGroup("ST04_aya_E.con", 0x200000))
                loaded = 1;
        } else {
            if (textureCache.loadGroup("ST04_tetu_E.con", 0x200000))
                loaded = 1;
        }
        if (loaded)
            ++load->phase;
        break;
    case 3:
        ++load->phase;
        break;
    case 4:
        if (textureCache.loadGroup("mapobj04.con", 0x200000))
            ++load->phase;
        break;
    case 5:
        ++load->phase;
    case 6:
        ++load->phase;
        break;
    case 7:
        ++load->phase;
        load->request = 0;
        load->modelPhase = 0;
        break;
    case 8:
        if (loadModelRequests(load, CURRENT_MODELS))
            ++load->phase;
        break;
    case 9:
        if (loadStageProps(currentStage))
            ++load->phase;
        break;
    case 10:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage4Resources()
{
    int ready = 1;
    ready = releaseModelRequests(CURRENT_MODELS);
    textureCache.releaseGroup("mapobj04.con");
    if (!stageLayout) {
        textureCache.releaseGroup("ST04_riki_E.con");
    } else if (stageLayout == 1) {
        textureCache.releaseGroup("ST04_aya_E.con");
    } else {
        textureCache.releaseGroup("ST04_tetu_E.con");
    }
    return ready;
}

int loadStage5Resources(StageLoad *load)
{
    int loaded = 0;
    int done = loaded;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
        break;
    case 1:
        if (!load->loaded)
            break;
        ++load->phase;
        break;
    case 2:
        if (!stageLayout) {
            if (textureCache.loadGroup("ST05_riki_E.con", 0x200000))
                loaded = 1;
        } else if (stageLayout == 1) {
            if (textureCache.loadGroup("ST05_aya_E.con", 0x200000))
                loaded = 1;
        } else {
            if (textureCache.loadGroup("ST05_tetu_E.con", 0x200000))
                loaded = 1;
        }
        if (loaded)
            ++load->phase;
        break;
    case 3:
        ++load->phase;
        break;
    case 4:
        if (textureCache.loadGroup("mapobj05.con", 0x200000)) {
            ++load->phase;
            load->modelPhase = 0;
        }
        break;
    case 5:
        ++load->phase;
    case 6:
        ++load->phase;
        break;
    case 7:
        if (!stageLayout) {
            if (textureCache.loadGroup("ST05_riki_sentaku_E.con", 0x200000))
                ++load->phase;
        } else {
            ++load->phase;
        }
        // This empty test preserves VC7.1 register selection in the remaining phases.
        if (load->ready) {}
        break;
    case 8:
        ++load->phase;
        load->request = 0;
        load->modelPhase = 0;
        break;
    case 9:
        if (loadModelRequests(load, CURRENT_MODELS))
            ++load->phase;
        break;
    case 10:
        if (loadStageProps(currentStage))
            ++load->phase;
        break;
    case 11:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage5Resources()
{
    int ready = 1;
    ready = releaseModelRequests(CURRENT_MODELS);
    textureCache.releaseGroup("mapobj05.con");
    if (!stageLayout) {
        textureCache.releaseGroup("ST05_riki_E.con");
    } else if (stageLayout == 1) {
        textureCache.releaseGroup("ST05_aya_E.con");
    } else {
        textureCache.releaseGroup("ST05_tetu_E.con");
    }
    if (!stageLayout)
        textureCache.releaseGroup("ST05_riki_sentaku_E.con");
    return ready;
}

int loadStage6Resources(StageLoad *load)
{
    int loaded = 0;
    int done = loaded;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
        break;
    case 1:
        if (!load->loaded)
            break;
        if (!stageLayout) {
            if (textureCache.loadGroup("ST06_riki_E.con", 0x200000))
                loaded = 1;
        } else if (stageLayout == 1) {
            if (textureCache.loadGroup("ST06_aya_E.con", 0x200000))
                loaded = 1;
        } else {
            if (textureCache.loadGroup("ST06_tetu_E.con", 0x200000))
                loaded = 1;
        }
        if (loaded)
            ++load->phase;
        break;
    case 2:
        ++load->phase;
        break;
    case 3:
        ++load->phase;
        load->modelPhase = 0;
        break;
    case 4:
        if (textureCache.loadGroup("mapobj06.con", 0x200000)) {
            ++load->phase;
            load->modelPhase = 0;
        }
        break;
    case 5:
        ++load->phase;
    case 6:
        ++load->phase;
        load->modelPhase = 0;
    case 7:
        ++load->phase;
        load->request = 0;
        load->modelPhase = 0;
        break;
    case 8:
        if (loadModelRequests(load, CURRENT_MODELS))
            ++load->phase;
        break;
    case 9:
        if (loadStageProps(currentStage))
            ++load->phase;
        break;
    case 10:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage6Resources()
{
    int ready = 0;
    ready = releaseModelRequests(CURRENT_MODELS);
    textureCache.releaseGroup("mapobj06.con");
    if (!stageLayout) {
        textureCache.releaseGroup("ST06_riki_E.con");
    } else if (stageLayout == 1) {
        textureCache.releaseGroup("ST06_aya_E.con");
    } else {
        textureCache.releaseGroup("ST06_tetu_E.con");
    }
    return ready;
}

int loadStage7Resources(StageLoad *load)
{
    int loaded = 0;
    int done = loaded;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
    case 1:
        if (!load->loaded)
            break;
        if (!stageLayout) {
            if (textureCache.loadGroup("ST07_riki_E.con", 0x200000))
                loaded = 1;
        } else if (stageLayout == 1) {
            if (textureCache.loadGroup("ST07_aya_E.con", 0x200000))
                loaded = 1;
        }
        if (loaded)
            ++load->phase;
        break;
    case 2:
        ++load->phase;
        break;
    case 3:
        ++load->phase;
        break;
    case 4:
        if (textureCache.loadGroup("mapobj07.con", 0x200000)) {
            ++load->phase;
            load->modelPhase = 0;
        }
        break;
    case 5:
        ++load->phase;
    case 6:
        if (stageLayout == 1) {
            if (textureCache.loadGroup("ST07_aya_sentaku_E.con", 0x200000))
                ++load->phase;
        } else {
            ++load->phase;
        }
        break;
    case 7:
        ++load->phase;
        break;
    case 8:
        ++load->phase;
        // This empty test preserves VC7.1 register selection in the remaining phases.
        if (load->ready) {}
        break;
    case 9:
        ++load->phase;
        break;
    case 10:
        ++load->phase;
        load->request = 0;
        load->modelPhase = 0;
        break;
    case 11:
        if (loadModelRequests(load, CURRENT_MODELS))
            ++load->phase;
        break;
    case 12:
        if (loadStageProps(currentStage))
            ++load->phase;
        break;
    case 13:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage7Resources()
{
    int ready = 1;
    ready = releaseModelRequests(CURRENT_MODELS);
    releaseStageBlocks();
    textureCache.releaseGroup("mapobj07.con");
    if (!stageLayout) {
        textureCache.releaseGroup("ST07_riki_E.con");
    } else if (stageLayout == 1) {
        textureCache.releaseGroup("ST07_aya_E.con");
    }
    if (stageLayout == 1)
        textureCache.releaseGroup("ST07_aya_sentaku_E.con");
    return ready;
}

int loadStage8Resources(StageLoad *load)
{
    int loaded = 0;
    int done = loaded;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
    case 1:
        if (!load->loaded)
            break;
        ++load->phase;
        break;
    case 2:
        if (!stageLayout) {
            if (progress.flags[0] == 1) {
                if (textureCache.loadGroup("ST08_riki_a_E.con", 0x200000))
                    loaded = 1;
            } else {
                if (textureCache.loadGroup("ST08_riki_b_E.con", 0x200000))
                    loaded = 1;
            }
        } else if (stageLayout == 1) {
            if (progress.flags[2] == 1) {
                if (textureCache.loadGroup("ST08_aya_a_E.con", 0x200000))
                    loaded = 1;
            } else {
                if (textureCache.loadGroup("ST08_aya_b_E.con", 0x200000))
                    loaded = 1;
            }
        } else {
            loaded = 1;
        }
        if (loaded)
            ++load->phase;
        break;
    case 3:
        ++load->phase;
        load->modelPhase = 0;
        break;
    case 4:
        if (textureCache.loadGroup("mapobj08.con", 0x200000)) {
            ++load->phase;
            load->request = 0;
            load->modelPhase = 0;
        }
        break;
    case 5:
        ++load->phase;
    case 6:
        ++load->phase;
        load->request = 0;
        load->modelPhase = 0;
        break;
    case 7:
        if (loadModelRequests(load, CURRENT_MODELS))
            ++load->phase;
        break;
    case 8:
        if (loadStageProps(currentStage))
            ++load->phase;
        break;
    case 9:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage8Resources()
{
    int ready = 1;
    ready = releaseModelRequests(CURRENT_MODELS);
    textureCache.releaseGroup("mapobj08.con");
    if (!stageLayout) {
        if (progress.flags[0] == 1) {
            textureCache.releaseGroup("ST08_riki_a_E.con");
        } else {
            textureCache.releaseGroup("ST08_riki_b_E.con");
        }
    } else if (stageLayout == 1) {
        if (progress.flags[2] == 1) {
            textureCache.releaseGroup("ST08_aya_a_E.con");
        } else {
            textureCache.releaseGroup("ST08_aya_b_E.con");
        }
    }
    return ready;
}

int loadStage9Resources(StageLoad *load)
{
    int loaded = 0;
    int done = loaded;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
    case 1:
        if (!load->loaded)
            break;
        if (!stageLayout) {
            if (progress.flags[0] == 1) {
                if (textureCache.loadGroup("ST09_riki_a_E.con", 0x200000))
                    loaded = 1;
            } else {
                if (textureCache.loadGroup("ST09_riki_b_E.con", 0x200000))
                    loaded = 1;
            }
        } else if (stageLayout == 1) {
            if (progress.flags[2] == 1) {
                if (textureCache.loadGroup("ST09_aya_a_E.con", 0x200000))
                    loaded = 1;
            } else {
                if (textureCache.loadGroup("ST09_aya_b_E.con", 0x200000))
                    loaded = 1;
            }
        }
        if (loaded)
            ++load->phase;
        break;
    case 2:
        ++load->phase;
        break;
    case 3:
        ++load->phase;
        load->modelPhase = 0;
        break;
    case 4:
        ++load->phase;
        break;
    case 5:
        ++load->phase;
        break;
    case 6:
        if (textureCache.loadGroup("mapobj09.con", 0x200000)) {
            ++load->phase;
            load->request = 0;
            load->modelPhase = 0;
        }
        break;
    case 7:
        ++load->phase;
        load->modelPhase = 0;
    case 8:
        ++load->phase;
        load->request = 0;
        load->modelPhase = 0;
        break;
    case 9:
        if (loadModelRequests(load, CURRENT_MODELS))
            ++load->phase;
        break;
    case 10:
        ++load->phase;
        break;
    case 11:
        if (loadStageProps(currentStage))
            ++load->phase;
        break;
    case 12:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage9Resources()
{
    int ready = 1;
    textureCache.releaseGroup("mapobj09.con");
    ready = releaseModelRequests(CURRENT_MODELS);
    switch (stageLayout) {
    case 0:
        ready *= releaseModelRequests(stage9Extra);
        break;
    case 1:
        ready *= releaseModelRequests(stage9OtherExtra);
    }
    ready *= releaseModelResource(100);
    releaseObjectBuffers();
    if (!stageLayout) {
        if (progress.flags[0] == 1) {
            textureCache.releaseGroup("ST09_riki_a_E.con");
        } else {
            textureCache.releaseGroup("ST09_riki_b_E.con");
        }
    } else if (stageLayout == 1) {
        if (progress.flags[2] == 1) {
            textureCache.releaseGroup("ST09_aya_a_E.con");
        } else {
            textureCache.releaseGroup("ST09_aya_b_E.con");
        }
    }
    return ready;
}

int loadStage17Resources(StageLoad *load)
{
    int done = 0;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
    case 1:
        if (!load->loaded)
            break;
        ++load->phase;
    case 2:
        if (textureCache.loadGroup("ST17_riki.con", 0x200000))
            ++load->phase;
        break;
    case 3:
        if (textureCache.loadGroup("mapobj17.con", 0x200000)) {
            ++load->phase;
            load->modelPhase = 0;
        }
        break;
    case 4:
        ++load->phase;
    case 5:
        ++load->phase;
    case 6:
        ++load->phase;
        load->request = 0;
        load->modelPhase = 0;
        break;
    case 7:
        if (loadModelRequests(load, CURRENT_MODELS))
            ++load->phase;
        break;
    case 8:
        if (loadStageProps(currentStage))
            ++load->phase;
        break;
    case 9:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage17Resources()
{
    int ready = 1;
    ready = releaseModelRequests(CURRENT_MODELS);
    textureCache.releaseGroup("mapobj17.con");
    textureCache.releaseGroup("ST17_riki.con");
    return ready;
}

int loadStage26Resources(StageLoad *load)
{
    int done = 0;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
        break;
    case 1:
        if (!load->loaded)
            break;
        ++load->phase;
        load->modelPhase = 0;
    case 2:
        if (textureCache.loadGroup("ST26_riki.con", 0x200000))
            ++load->phase;
        break;
    case 3:
        if (textureCache.loadGroup("mapobj26.con", 0x200000)) {
            ++load->phase;
            load->request = 0;
            load->modelPhase = 0;
        }
        break;
    case 4:
        if (!stageLayout) {
            if (loadModelRequests(load, trainingModels0))
                ++load->phase;
        } else {
            if (loadModelRequests(load, trainingModels1))
                ++load->phase;
        }
        break;
    case 5:
        if (loadStageProps(currentStage))
            ++load->phase;
        break;
    case 6:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage26Resources()
{
    int ready = 1;
    textureCache.releaseGroup("D:\\Media\\stg_model\\ST26\\mapobj26.con");
    if (!stageLayout)
        ready = releaseModelRequests(trainingModels0);
    else
        ready = releaseModelRequests(trainingModels1);
    textureCache.releaseGroup("ST26_riki.con");
    return ready;
}

int loadStage29Resources(StageLoad *load)
{
    int loaded = 0;
    int done = loaded;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
    case 1:
        if (!load->loaded)
            break;
        ++load->phase;
    case 2:
        if (loadModelRequests(load, CURRENT_MODELS))
            ++load->phase;
        break;
    case 3:
        if (textureCache.loadGroup("mapobj29.con", 0x200000))
            ++load->phase;
        break;
    case 4:
        if (!stageLayout) {
            if (textureCache.loadGroup("ST29_riki_E.con", 0x200000))
                loaded = 1;
        } else if (stageLayout == 1) {
            if (textureCache.loadGroup("ST29_aya_E.con", 0x200000))
                loaded = 1;
        } else {
            if (textureCache.loadGroup("ST29_tetu_E.con", 0x200000))
                loaded = 1;
        }
        if (loaded)
            ++load->phase;
        break;
    case 5:
        if (loadStageProps(currentStage))
            ++load->phase;
        break;
    case 6:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage29Resources()
{
    int ready = 0;
    textureCache.releaseGroup("mapobj29.con");
    ready = releaseModelRequests(CURRENT_MODELS);
    if (!stageLayout) {
        textureCache.releaseGroup("ST29_riki_E.con");
    } else if (stageLayout == 1) {
        textureCache.releaseGroup("ST29_aya_E.con");
    } else {
        textureCache.releaseGroup("ST29_tetu_E.con");
    }
    return ready;
}

int loadStage30Resources(StageLoad *load)
{
    int loaded = 0;
    int done = loaded;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
    case 1:
        if (!load->loaded)
            break;
        ++load->phase;
    case 2:
        if (loadModelRequests(load, CURRENT_MODELS))
            ++load->phase;
        break;
    case 3:
        if (textureCache.loadGroup("mapobj30.con", 0x200000))
            ++load->phase;
        break;
    case 4:
        if (!stageLayout) {
            if (textureCache.loadGroup("ST30_riki_E.con", 0x200000))
                loaded = 1;
        } else if (stageLayout == 1) {
            if (textureCache.loadGroup("ST30_aya_E.con", 0x200000))
                loaded = 1;
        } else {
            if (textureCache.loadGroup("ST30_tetu_E.con", 0x200000))
                loaded = 1;
        }
        if (loaded)
            ++load->phase;
        break;
    case 5:
        if (loadStageProps(currentStage))
            load->phase = 50;
        break;
    case 50:
        stage30Scenery[Bell].open(graphicsDevice, legacyFiles[475], 1);
        ++load->phase;
        break;
    case 51:
        stage30Scenery[PaperDoll].open(graphicsDevice, legacyFiles[476], 1);
        ++load->phase;
        break;
    case 52:
        stage30Scenery[WindChime].open(graphicsDevice, legacyFiles[474], 1);
        load->phase = 100;
        break;
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage30Resources()
{
    int ready = 0;
    textureCache.releaseGroup("mapobj30.con");
    ready = releaseModelRequests(CURRENT_MODELS);
    stage30Scenery[Bell].close(0);
    stage30Scenery[PaperDoll].close(0);
    stage30Scenery[WindChime].close(0);
    if (!stageLayout) {
        textureCache.releaseGroup("ST30_riki_E.con");
    } else if (stageLayout == 1) {
        textureCache.releaseGroup("ST30_aya_E.con");
    } else {
        textureCache.releaseGroup("ST30_tetu_E.con");
    }
    return ready;
}
