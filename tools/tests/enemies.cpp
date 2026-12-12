#include "block_pool.h"
#include "enemy_data.h"
#include "resource.h"
#include "stage.h"
#include "stage_resources.h"
#include <cassert>
#include <cstdio>
#include <cstring>

short currentStage, enemyLayout;
unsigned short stageLayout;

void checkPatrol();
void checkEnemyBank();

static_assert(sizeof(EnemyPlacement) == 64 && sizeof(EnemyScript) == 964);
static unsigned char archive[2088272 + 2048];
static int prepared, reads;
static bool blocked, testingPath;
int sightClips;

void prepareResource(int mode)
{
    assert(!mode && !prepared++);
}

int readResource(const char *path, void *buffer, int offset, int bytes, signed char *ready)
{
    assert(!strcmp(path, "\\ARC\\EN_SDATA.BIN;1") && buffer && prepared == 1);
    assert(ready == &enemyRead.complete && !*ready && buffer == enemyBank.buffer);
    assert(offset >= 0 && bytes > 0 && !(bytes % 2048) && offset + bytes <= sizeof(archive));
    if (++reads == 1)
        return 0;
    assert(reads == 2);
    memcpy(buffer, archive + offset, bytes);
    return 1;
}

int clipStageLine(const Vec4 *start, const Vec4 *end, Vec4 *out, Vec4 *, int mode)
{
    if (!testingPath) {
        ++sightClips;
        return 0;
    }
    assert(!mode && start->x == 3 && end->x == 8 && end->y == 1 && end->z == 9 && end->w == 1);
    *out = {7, 1, 8, 1};
    return blocked;
}

static void checkPath()
{
    Actor actor = {};
    actor.position = {3, 1, 4, 1};
    Vec4 delta = {5, 0, 5, 22}, hit = {};
    assert(!clipActorPath(&actor, &delta, &hit, ~16u, 16) && !hit.x);
    blocked = true;
    assert(clipActorPath(&actor, &delta, nullptr, ~16u, 16));
    assert(clipActorPath(&actor, &delta, &hit, ~16u, 16) && hit.x == 7 && hit.z == 8);
    EnemyCommand route[4] = {};
    route[0].flags = HasPosition;
    route[1].flags = HasPosition;
    route[1].x = 1;
    route[2].flags = EndOfScript;
    route[3].flags = HasPosition;
    route[3].x = 2;
    EnemyCommand *scripts[] = {nullptr, route};
    actor.scriptIndex = 1;
    actor.enemyScripts = scripts;
    assert(!nearestScriptPoint(&actor));
    actor.position.x = 5;
    assert(!nearestScriptPoint(&actor));
    actor.position.x = 20;
    assert(nearestScriptPoint(&actor) == 1);
}

static void writeInt(int value)
{
    assert(fwrite(&value, sizeof(value), 1, stdout) == 1);
}

static void checkBank(const EnemyBlock &block)
{
    prepared = reads = 0;
    if (block.bytes < 0) {
        assert(loadEnemyStageData(currentStage));
        assert(!prepared && !reads && !enemyBank.buffer);
        return;
    }
    assert(!loadEnemyStageData(currentStage) && enemyRead.phase == 1 && !reads);
    assert(enemyRead.offset == block.offset && enemyRead.bytes == ((block.bytes + 2047) & ~2047));
    assert(!loadEnemyStageData(currentStage) && enemyRead.phase == 1 && reads == 1);
    assert(!loadEnemyStageData(currentStage) && enemyRead.phase == 2 && reads == 2);
    assert(!loadEnemyStageData(currentStage) && reads == 2);
    enemyRead.complete = 1;
    assert(loadEnemyStageData(currentStage) && !enemyRead.phase && !enemyRead.complete);
    auto &bank = enemyBank;
    int n = bank.header->placementCount, m = bank.header->scriptCount;
    assert(n > 0 && n <= 128 && m >= 0 && m <= 128);
    assert((unsigned char *)(bank.placements + n) == (unsigned char *)bank.buffer + block.bytes);
    checkEnemyBank();
    writeInt(n);
    writeInt(m);
    for (int i = 0; i < n; ++i) {
        auto &enemy = bank.placements[i];
        assert(enemy.scripts);
        writeInt(enemy.type);
        writeInt(enemy.id);
        for (int slot = 0; slot < 2; ++slot) {
            EnemyCommand *commands = enemy.scripts[slot];
            if (!commands) {
                writeInt(-1);
                continue;
            }
            int script = 0;
            while (script < m && bank.scripts[script].commands != commands)
                ++script;
            assert(script < m);
            writeInt(script);
        }
    }
    Actor actor = {};
    actor.position = {42, 2000, -91, 1};
    for (int i = 0; i < m; ++i) {
        EnemyCommand *commands = bank.scripts[i].commands;
        actor.enemyScripts = &commands;
        int last = 0;
        while (last < 48 && !(commands[last].flags & EndOfScript))
            ++last;
        assert(last < 48);
        writeInt(last + 1);
        writeInt(nearestScriptPoint(&actor));
    }
    EnemyPlacement *saved = bank.placements;
    releaseEnemyStageData();
    assert(!bank.buffer && !bank.header && !bank.scripts && !bank.bindings);
    assert(bank.placements == saved);
    releaseEnemyStageData();
}

int main(int argc, char **argv)
{
    testingPath = true;
    checkPath();
    testingPath = false;
    alignas(16) static unsigned char memory[262144], bitmap[128];
    static Allocation records[256];
    resourcePool.init(memory, sizeof(memory), bitmap, 256, records, 256);
    checkPatrol();
    currentStage = 11;
    assert(loadEnemyStageData(currentStage) && !prepared && !enemyRead.phase);
    if (argc == 2 && !strcmp(argv[1], "disc")) {
        assert(fread(archive, 1, 2088272, stdin) == 2088272);
        for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
            for (enemyLayout = 0; enemyLayout < 3; ++enemyLayout) {
                for (currentStage = 0; currentStage <= 9; ++currentStage)
                    checkBank(enemyBlocks[stageLayout][enemyLayout][currentStage]);
                for (currentStage = 29; currentStage <= 30; ++currentStage)
                    checkBank(extraEnemyBlocks[stageLayout][enemyLayout][currentStage - 29]);
            }
        }
    }
    for (auto &entry : records)
        assert(!entry.handle);
}
