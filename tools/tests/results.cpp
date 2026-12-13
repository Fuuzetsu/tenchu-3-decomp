#include "../../src/results/result_task.h"
#include "character.h"
#include "enemy_data.h"
#include "fade.h"
#include "loadout.h"
#include "packet_api.h"
#include "resource.h"
#include "save.h"
#include "settings.h"
#include "stage.h"
#include "stage_resources.h"
#include "texture_cache.h"
#include <cassert>
#include <cstring>
#include <string>
#include <vector>

short currentStage, enemyLayout, missionNumber;
unsigned short releaseLanguage, gameLanguage;
TextureCache textureCache;
BlockPool resourcePool;
PacketCursor *packetCursor;
TaskCallback resultBackgrounds[5];
static ResultTask screen;
static ResultBackdrop backdrop;
static MonzenTask monzen;
static unsigned choice;
static unsigned char file, expanded[14];
static std::vector<std::string> groups;
static int reads, pages, releases, decoded, saved, draws, labels, selection;
static unsigned groupSize, groupOffset;
static ArchiveEntry *expected;

TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
int TextureCache::loadGroup(const char *name, int mode)
{
    assert(mode == -1);
    groups.push_back(name);
    return 1;
}
void finishFade(FadeMode mode) { assert(mode == ToBlack); }
void saveSkills(int player, int hero)
{
    assert(player == screen.player && hero == missionStats[player].character);
    ++saved;
}
int randomBelow(int n)
{
    assert(n > 0);
    ++draws;
    return selection % n;
}
void buildSprite(SpritePacket *p, const SpriteLayout *layout)
{
    p->texture = layout->texture;
    p->width = layout->width;
    p->height = layout->height;
    ++labels;
}
void prepareSprite(SpritePacket *, int corners) { assert(corners == 2); }
void *allocateFileBuffer(int alignment, unsigned bytes)
{
    assert(alignment == 64 && bytes > 0);
    groupSize = bytes;
    return &file;
}
int readResource(const char *path, void *data, int offset, int bytes, signed char *ready)
{
    assert(data == &file && path == resultPaths[gameLanguage] && bytes == int(groupSize));
    assert(ready == (signed char *)&screen.ready && !*ready);
    groupOffset = offset;
    ++reads;
    return 1;
}
void freeFileBuffer(void *data) { assert(data == &file); ++releases; }
void beginResultTextures() { assert(screen.ready); }
int loadResultTexture(unsigned char *data, ArchiveEntry *entry, int mode)
{
    assert(data == &file && entry == expected + pages && !mode);
    return 100 + pages++;
}
unsigned char *unpackEntry(const unsigned char *data, const ArchiveEntry *entry)
{
    assert(data == &file && entry == expected + (screen.rank == 5 ? 11 : 6 + decoded));
    ++decoded;
    return &expanded[entry - expected];
}
void uploadResultPage(void *data, int mode) { assert(data == &expanded[mode ? 11 : 6]); }
void BlockPool::release(PoolAddress *handle)
{
    assert(*handle == &expanded[screen.rank == 5 ? 11 : 6]);
    *handle = 0;
}
void showMonzen(void *) {}
void showResultScores(void *) {}
PacketCursor *resetPacketBlend(PacketCursor *cursor) { return cursor; }
PacketCursor *packetStatePair(PacketCursor *cursor, unsigned a, unsigned b)
{
    assert(a == 1 && b == 1);
    return cursor;
}
PacketCursor *setPacketBlend(PacketCursor *cursor, unsigned alpha) { assert(alpha == 68); return cursor; }
PacketCursor *packetState(PacketCursor *cursor, unsigned value) { assert(!value); return cursor; }
Task *createTask(TaskCallback fn, short priority, unsigned size, const char *name)
{
    if (priority == 30000) {
        assert(!std::strcmp(name, "rslt ") && size == sizeof(screen));
        screen = {};
        screen.update = fn;
        return &screen;
    }
    assert(priority == 29990);
    if (fn == showMonzen) {
        assert(!std::strcmp(name, "monze") && size == sizeof(monzen));
        monzen = {};
        return &monzen;
    }
    assert(fn == resultBackgrounds[screen.rank - 1]);
    assert(!std::strcmp(name, "resbk") && size == sizeof(backdrop));
    backdrop = {};
    return &backdrop;
}

static void reset(int hero = Rikimaru, int stage = 0, int player = 0)
{
    resetSaveData();
    missionNumber = 0;
    enemyLayout = 0;
    currentStage = stage;
    releaseLanguage = gameLanguage = English;
    groups.clear();
    expected = 0;
    reads = pages = releases = decoded = saved = draws = labels = selection = 0;
    missionStats[player] = {};
    missionStats[player].character = hero;
    missionStats[player].time = 360001;
    loadouts[player] = {};
    loadouts[player].size = 1;
    loadouts[player].pendingItem = -1;
    inventories[player] = {};
    inventories[player].active = 1;
    choice = 0;
    assert(openResults(&choice, player) == &screen);
    assert(screen.player == player && screen.choice == &choice);
    assert(screen.update == (stage == 28 ? updateStage28Results : updateResults));
}

static void advance(ArchiveEntry *entries, int count, int unpacked)
{
    assert(saved == 1 && reads == 1 && screen.phase == 1 && !screen.ready);
    screen.update(&screen);
    assert(!pages && !releases && screen.phase == 1);
    expected = entries;
    screen.ready = 1;
    screen.update(&screen);
    assert(screen.phase == 2 && pages == count && releases == 1 && decoded == unpacked);
    for (int i = 0; i < count; ++i)
        assert(screen.slots[i] == 100 + i);
    if (unpacked == 6) {
        assert(monzen.screen == &screen && monzen.choice == &choice);
        assert(monzen.camera == expanded + 7 && monzen.motion == expanded + 8);
        assert(monzen.scene == expanded + 9 && monzen.equipment == expanded + 10);
        assert(monzen.extra == expanded + 11 && !screen.ready);
        screen.update(&screen);
        assert(screen.phase == 2);
        screen.ready = 1;
    } else {
        assert(backdrop.screen == &screen && backdrop.choice == &choice);
        assert(screen.ready);
    }
    screen.update(&screen);
    assert(screen.update == showResultScores && !screen.phase && !screen.step);
}

static void checkRanks()
{
    for (int score : {95, 100, 245, 250, 345, 350, 445, 450}) {
        reset(Rikimaru, 28, 1);
        MissionStats &m = missionStats[1];
        m.timesSpotted = 10;
        m.regularKills = score / 5;
        screen.update(&screen);
        assert(screen.score == score && screen.time == 359994);
        int rank = 1 + (score >= 100) + (score >= 250) + (score >= 350) + (score >= 450);
        assert(screen.rank == rank && screen.killPoints == score && !screen.stealthPoints);
        assert(progress.missions[Rikimaru][0].rank[0] == rank);
        assert(progress.missions[Rikimaru][0].rank[1] == -1);
        assert(progress.missions[Rikimaru][1].rank[0] == -1);
        assert(!draws && !screen.masterItem && labels == 13);
        if (rank == 1)
            advance(monzenResults[English][Rikimaru], 6, 6);
        else if (rank == 5)
            advance(masterResults[English][Rikimaru], 11, 1);
        else {
            assert(groupOffset == resultGroups[English][Rikimaru][0].offset);
            if (rank == 2)
                assert(groups.back() == "rt_genin2_E.con");
            if (rank == 3)
                assert(groups.back() == "rt_chuunin2_E.con");
            advance(stageResults[English][Tesshu][6], 19, 0);
        }
    }
}

static void checkRewards()
{
    reset();
    inventories[0].stock[5].flags = StockUnlocked;
    screen.update(&screen);
    assert(screen.rank == 5 && draws == 12);
    // Already acquired but depleted. Both the flat refill and the first
    // four draws go in the supplies column. Other draws are new items.
    assert(screen.supplies[0].item == 5 && screen.supplies[0].count == 6);
    assert(screen.extras[0].item == 14 && screen.extras[0].count == 4);
    assert(screen.extras[1].item == 30 && screen.extras[1].count == 4);
    assert(screen.bonuses[0].item == 22 && screen.bonuses[1].item == 41);
    assert(screen.masterItem == 23 && inventories[0].stock[23].count == 1);
    assert(progress.inventory[Rikimaru].items[0].id == 5);
    assert(progress.inventory[Rikimaru].items[0].count == 6);
    assert(progress.missions[Rikimaru][1].rank[0] == 0);
    assert(progress.missions[Rikimaru][0].rank[1] == 0);
    advance(masterResults[English][Rikimaru], 11, 1);

    reset(Ayame);
    releaseLanguage = 6;
    inventories[0].stock[18] = {StockUnlocked, 98};
    screen.update(&screen);
    assert(!screen.masterItem && inventories[0].stock[18].count == 99);
    assert(screen.bonuses[2].item == 18 && screen.bonuses[2].count == 1);
    advance(masterResults[6][Ayame], 11, 1);

    reset(Tesshu);
    releaseLanguage = gameLanguage = Japanese;
    missionStats[0].timesSpotted = 10;
    loadouts[0].size = 5;
    loadouts[0].slots[1] = {41, 2, 0};
    loadouts[0].slots[2] = {20, 3, 0};
    loadouts[0].slots[3] = {27, 4, 0};
    loadouts[0].slots[4] = {31, 5, 0};
    screen.update(&screen);
    assert(labels == 18 && screen.labels[3].width == 64);
    assert(screen.rank == 1 && groups[0] == "result_monzen_tetu_E.con");
    assert(loadouts[0].size == 1);
    // The first two matches come from rows 3 and 4 of the transposed scan.
    assert(screen.carried[0].item == 41 && screen.carried[0].count == 2);
    assert(screen.carried[1].item == 20 && screen.carried[1].count == 3);
    assert(screen.carried[2].item == 27 && screen.carried[2].count == 4);
    assert(!screen.carried[3].count && inventories[0].stock[31].count == 5);
    advance(monzenResults[Japanese][Tesshu], 9, 0);
}

static void checkProgress()
{
    for (int previous : {399, 401}) {
        reset(Rikimaru, 17);
        missionNumber = 10;
        enemyLayout = 1;
        MissionRecord &old = progress.missions[Rikimaru][10];
        old.rank[1] = 5;
        old.score = 270;
        old.time = previous;
        missionStats[0].timesSpotted = 1;
        missionStats[0].time = 400;
        screen.update(&screen);
        assert(screen.rank == 3 && old.rank[1] == 5 && old.rank[2] == 0);
        assert(old.time == (previous < 400 ? previous : 400));
        assert(groups[1] == "result_back_ST17.con");
        assert(!progress.extra[1].cleared && progress.extra[1].rank[0] == -1);
        advance(stageResults[English][Rikimaru][10], 19, 0);
    }

    for (int difficulty : {0, 1, 2}) {
        reset(Ayame);
        gameSave.difficulty = difficulty;
        for (int h = 0; h < 3; ++h) {
            for (int i = 0; i < (h == Tesshu ? 8 : 12); ++i) {
                MissionRecord &record = progress.missions[h][i];
                record.cleared = 1;
                record.rank[i % 3] = h == Ayame ? 4 : 5;
            }
        }
        missionNumber = 11;
        progress.missions[Ayame][11].cleared = 0;
        screen.update(&screen);
        assert(progress.missions[Rikimaru][12].rank[0] == (difficulty ? 0 : -1));
        assert(gameSave.flags & 1);
        for (int i = 1; i < 6; ++i)
            assert(progress.extra[i].rank[0] == 0);
        assert(progress.unlocks & (1 << 2));
        assert(progress.unlocks & (1 << 12));
        assert(!(progress.unlocks & (1 << 15)));
        assert(progress.unlocks & (1 << 16));
        assert(!(progress.unlocks & (1 << 17)));
        assert(progress.unlocks & (1 << 19));
    }

    reset(Ayame);
    missionStats[0].timesSpotted = 2;
    missionStats[0].regularKills = 4;
    missionStats[0].stealthKills = 3;
    missionStats[0].innocentsKilled = 1;
    missionStats[0].scoreBonuses = 3;
    missionStats[0].penaltyCount = 1;
    inventories[0].stock[17].flags = StockUnlocked;
    selection = 6;
    screen.update(&screen);
    assert(screen.rank == 4 && screen.stealthPoints == 340 && screen.innocentPoints == -50);
    assert(screen.score == 370 && screen.killPoints == 20 && screen.stealthKillPoints == 60);
    assert(draws == 15 && screen.bonuses[0].item == 41);
    assert(screen.bonuses[1].item == 17 && screen.bonuses[1].count == 4);
    assert(!(gameSave.flags & 1) && !(progress.unlocks & (1 << 2)));
}

int main()
{
    checkRanks();
    checkRewards();
    checkProgress();
}
