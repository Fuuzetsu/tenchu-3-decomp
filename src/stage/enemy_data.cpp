#include "block_pool.h"
#include "enemy_data.h"
#include "linkage.h"
#include "resource.h"
#include "stage.h"
#include "stage_resources.h"

DATA_SECTION EnemyBank enemyBank = {};
DATA_SECTION EnemyRead enemyRead = {};

// Each character has three layouts. Missing entries have both fields
// set to -1, including all Tesshu layouts in stages 1, 7, 8 and 9.
DATA_SECTION EnemyBlock enemyBlocks[3][3][10] = {
    {
        {
            {0, 33040}, {33040, 32480}, {65520, 25184}, {90704, 24432}, {115136, 30080},
            {145216, 28480}, {173696, 20992}, {194688, 18928}, {213616, 29104}, {242720, 20432},
        },
        {
            {624176, 25872}, {650048, 27312}, {677360, 20368}, {697728, 28560}, {726288, 26144},
            {752432, 26416}, {778848, 20992}, {799840, 16864}, {816704, 26016}, {842720, 21472},
        },
        {
            {1220480, 23808}, {1244288, 30416}, {1274704, 20368}, {1295072, 24432}, {1319504, 27184},
            {1346688, 25392}, {1372080, 20992}, {1393072, 19952}, {1413024, 22912}, {1435936, 17344},
        },
    },
    {
        {
            {263152, 32480}, {295632, 23808}, {319440, 21952}, {341392, 26224}, {367616, 28208},
            {395824, 21744}, {417568, 28080}, {445648, 19824}, {465472, 22848}, {488320, 17200},
        },
        {
            {864192, 23328}, {887520, 21888}, {909408, 17824}, {927232, 28416}, {955648, 28208},
            {983856, 22784}, {1006640, 26016}, {1032656, 19824}, {1052480, 29040}, {1081520, 20304},
        },
        {
            {1453280, 23328}, {1476608, 21888}, {1498496, 16800}, {1515296, 28416}, {1543712, 28208},
            {1571920, 22784}, {1594704, 26016}, {1620720, 19824}, {1640544, 25952}, {1666496, 21328},
        },
    },
    {
        {
            {505520, 20160}, {-1, -1}, {525680, 20928}, {546608, 28288}, {574896, 14656},
            {589552, 21888}, {611440, 12736}, {-1, -1}, {-1, -1}, {-1, -1},
        },
        {
            {1101824, 17072}, {-1, -1}, {1118896, 18864}, {1137760, 30352}, {1168112, 14656},
            {1182768, 22912}, {1205680, 14800}, {-1, -1}, {-1, -1}, {-1, -1},
        },
        {
            {1687824, 15008}, {-1, -1}, {1702832, 18864}, {1721696, 31376}, {1753072, 17760},
            {1770832, 22912}, {1793744, 14800}, {-1, -1}, {-1, -1}, {-1, -1},
        },
    },
};

DATA_SECTION EnemyBlock extraEnemyBlocks[3][3][2] = {
    {
        {{1808544, 15552}, {1824096, 14592}},
        {{1902752, 15632}, {1918384, 14592}},
        {{1999120, 15632}, {2014752, 14592}},
    },
    {
        {{1838688, 13696}, {1852384, 17888}},
        {{1932976, 14736}, {1947712, 17888}},
        {{2029344, 13696}, {2043040, 16864}},
    },
    {
        {{1870272, 14656}, {1884928, 17824}},
        {{1965600, 14656}, {1980256, 18864}},
        {{2059904, 13632}, {2073536, 14736}},
    },
};

int loadEnemyStageData(int stage)
{
    EnemyRead *load = &enemyRead;
    EnemyBank *archive = &enemyBank;
    int variant;
    switch (load->phase) {
    case 0:
        if (currentStage > 9 && currentStage != 29 && currentStage != 30)
            return 1;
        variant = enemyLayout;
        if (currentStage >= 29) {
            load->bytes = extraEnemyBlocks[stageLayout][variant][stage - 29].bytes;
            load->offset = extraEnemyBlocks[stageLayout][variant][stage - 29].offset;
        } else {
            load->bytes = enemyBlocks[stageLayout][variant][stage].bytes;
            load->offset = enemyBlocks[stageLayout][variant][stage].offset;
        }
        if (load->bytes < 0)
            return 1;
        load->bytes = (load->bytes + 2047) & ~2047;
        resourcePool.allocate(&archive->buffer, load->bytes);
        prepareResource(0);
        ++load->phase;
        break;
    case 1:
        if (readResource("\\ARC\\EN_SDATA.BIN;1", archive->buffer, load->offset,
                         load->bytes, &load->complete) <= 0)
            return 0;
        ++load->phase;
    case 2:
        if (!load->complete)
            return 0;
        load->complete = 0;
        load->step = 0;
        load->phase = 0;
        bindEnemyScripts();
        return 1;
    }
    return 0;
}

void bindEnemyScripts()
{
    EnemyBank *bank = &enemyBank;
    int index;
    EnemyScriptIndices *indices = 0;
    EnemyPlacement *enemy = 0;
    EnemyCommand *points = 0;
    bank->header = (EnemyBankHeader *)bank->buffer;
    bank->scripts = (EnemyScript *)(bank->header + 1);
    bank->bindings = (EnemyScriptIndices *)(bank->scripts + bank->header->scriptCount);
    bank->placements = (EnemyPlacement *)((unsigned char *)bank->header +
        ((sizeof(EnemyBankHeader) + bank->header->scriptCount * sizeof(EnemyScript)
          + bank->header->placementCount * sizeof(EnemyScriptIndices) + 15) & ~15));
    for (index = 0; index < bank->header->placementCount; ++index) {
        indices = &bank->bindings[index];
        enemy = &bank->placements[index];
        resourcePool.allocate((void **)&enemy->scripts, 2 * sizeof(EnemyCommand *));
        enemy->scripts[0] = enemy->scripts[1] = 0;
        for (int slot = 0; slot < indices->count; ++slot) {
            points = bank->scripts[indices->ids[slot]].commands;
            enemy->scripts[slot] = points;
        }
    }
}

void releaseEnemyStageData()
{
    EnemyBank *bank = &enemyBank;
    int index;
    EnemyScriptIndices *indices = 0;
    EnemyPlacement *enemy = 0;
    EnemyCommand *points = 0;
    if (bank->buffer) {
        for (index = 0; index < bank->header->placementCount; ++index) {
            indices = &bank->bindings[index];
            enemy = &bank->placements[index];
            if (enemy->scripts) {
                resourcePool.release((void **)&enemy->scripts);
                enemy->scripts = 0;
            }
        }
        resourcePool.release(&bank->buffer);
        bank->buffer = 0;
        bank->header = 0;
        bank->scripts = 0;
        bank->bindings = 0;
    }
}
