#include "inventory.h"
#include "../../src/results/result_task.h"
#include "character.h"
#include "enemy_data.h"
#include "fade.h"
#include "loadout.h"
#include "input.h"
#include "game_state.h"
#include "environment.h"
#include "audio.h"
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
TextureCache textureCache;
BlockPool resourcePool;
PacketCursor *packetCursor;
static ResultTask screen;
static ResultBackdrop backdrop;
static MonzenTask monzen;
static unsigned choice;
static unsigned char file, expanded[14];
static std::vector<std::string> groups;
static int reads, pages, releases, decoded, saved, draws, selection, flash, quads;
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
void finishFade(FadeMode mode) { assert(mode == ToBlack || mode == FromBlack); }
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
unsigned pressedButtons[2], confirmButton = ButtonA, cancelButton = ButtonB;
unsigned gameFlags;
static union {
    SpritePacket numbers;
    TexturedPacket scrollingPage;
} scratch;
static SpritePacket &numbers = scratch.numbers;
SpritePacket *spriteBuffer = &numbers;
static int fadeReady, stops, musicReady, fading, moneyTasks, submits, sounds[64];
static RewardDisplay lines[16];
static std::vector<RewardDisplay *> children;
static std::vector<std::string> freed;
static std::vector<int> clockUV;

void TextureCache::releaseGroup(const char *name) { freed.push_back(name); }
void setFog(float a, float b, int, int, int, int, float scale)
{
    assert(a == 4000 && b == 5000 && scale == 1);
}
void selectResultTexture(int, int) {}
void finishPackets(PacketCursor *) {}
static Task *dismissed;
void destroyTask(Task *task) { dismissed = task; if (task == &screen) ++stops; }
int playMusic(unsigned short track) { assert(track == 4); return musicReady; }
void startFade(int time, FadeMode mode)
{
    if (mode == FromWhite) {
        flash = time;
        return;
    }
    assert(mode == ToBlack && time == 40);
    ++fading;
}
void prepareResultQuad(TexturedPacket *p, int vertices)
{
    assert(p == &scratch.scrollingPage && vertices == 4);
}
PacketCursor *submitShadedQuad(PacketCursor *cursor, const TexturedPacket *quad)
{
    assert(quad == &scratch.scrollingPage);
    assert(quad->position[1].x - quad->position[0].x == (640 << 4));
    assert(quad->position[3].y - quad->position[1].y == (448 << 3));
    assert(quad->st[0].s >= 0 && quad->st[0].s <= 1);
    assert(quad->st[1].s == quad->st[0].s + 1);
    assert(quad->st[2].t == 0.582f && quad->color[3].q == 1);
    ++quads;
    return cursor;
}
int fadeComplete() { return fadeReady; }
int playChannelEffect(unsigned short sound, unsigned char channel, unsigned short l, unsigned short r)
{
    assert(l == 0x3fff && r == l && sound < 64 && (channel == 1 || channel == 2));
    ++sounds[sound];
    return 0;
}
PacketCursor *clearPacketTexture(PacketCursor *cursor) { return cursor; }
PacketCursor *setPacketTexture(PacketCursor *cursor, int) { return cursor; }
PacketCursor *passPacket(PacketCursor *cursor, unsigned) { return cursor; }
PacketCursor *submitSprite(PacketCursor *cursor, const SpritePacket *sprite)
{
    ++submits;
    if (sprite == &numbers && sprite->uv[0].v == (60 << 4) + 8)
        clockUV.push_back(sprite->uv[0].u >> 4);
    return cursor;
}
PacketCursor *resetPacketBlend(PacketCursor *cursor) { return cursor; }
PacketCursor *packetStatePair(PacketCursor *cursor, unsigned a, unsigned b)
{
    assert(a == 1 && b == 1);
    return cursor;
}
PacketCursor *setPacketBlend(PacketCursor *cursor, unsigned alpha) { assert(alpha == 68); return cursor; }
PacketCursor *packetState(PacketCursor *cursor, unsigned value) { assert(value <= 1); return cursor; }
Task *createTask(TaskCallback fn, short priority, unsigned size, const char *name)
{
    if (priority == 30000) {
        assert(!std::strcmp(name, "rslt ") && size == sizeof(screen));
        screen = {};
        screen.update = fn;
        return &screen;
    }
    if (priority == 30010) {
        assert(children.size() < 16 && size == sizeof(RewardDisplay));
        if (fn == showResultMoney) {
            ++moneyTasks;
            assert(!std::strcmp(name, "Money"));
        } else {
            assert(fn == showRewardLine && !std::strcmp(name, "Ritem"));
        }
        RewardDisplay *line = lines + children.size();
        *line = {};
        line->update = fn;
        children.push_back(line);
        return line;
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
    backdrop.update = fn;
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
    dismissed = 0;
    freed.clear();
    children.clear();
    clockUV.clear();
    std::memset(sounds, 0, sizeof(sounds));
    pressedButtons[0] = fadeReady = stops = musicReady = fading = moneyTasks = submits = 0;
    expected = 0;
    reads = pages = releases = decoded = saved = draws = flash = quads = selection = 0;
    missionStats[player] = {};
    missionStats[player].character = hero;
    missionStats[player].time = 360001;
    loadouts[player] = {};
    loadouts[player].size = 1;
    loadouts[player].stockReward = -1;
    inventoryStorage.players[player] = {};
    inventoryStorage.players[player].active = 1;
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
        assert(monzen.scene == expanded + 9 && monzen.doors == expanded + 10);
        assert(monzen.textures == expanded + 11 && !screen.ready);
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

static void checkContinueDeduction()
{
    for (int stage : {0, 28}) {
        for (int used : {0, 1, 2}) {
            reset(Rikimaru, stage);
            missionStats[0].continuesUsed = used;
            missionStats[0].timesSpotted = 11;
            missionStats[0].scoreCodeUses = 1;
            screen.update(&screen);
            // Only the sighting component is clamped. Continues cost 200 once.
            assert(screen.stealthPoints == (used ? -100 : 100));
            assert(screen.score == screen.stealthPoints);
        }
    }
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
        assert(!draws && !screen.masterItem && screen.labels[3].width == (256 << 4));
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
    inventoryStorage.players[0].stock[5].flags = StockUnlocked;
    screen.update(&screen);
    assert(screen.rank == 5 && draws == 12);
    // Already acquired but depleted. Both the flat refill and the first
    // four draws go in the supplies column. Other draws are new items.
    assert(screen.supplies[0].item == 5 && screen.supplies[0].count == 6);
    assert(screen.extras[0].item == 14 && screen.extras[0].count == 4);
    assert(screen.extras[1].item == 30 && screen.extras[1].count == 4);
    assert(screen.bonuses[0].item == 22 && screen.bonuses[1].item == 41);
    assert(screen.masterItem == 23 && inventoryStorage.players[0].stock[23].count == 1);
    assert(progress.inventory[Rikimaru].items[0].id == 5);
    assert(progress.inventory[Rikimaru].items[0].count == 6);
    assert(progress.missions[Rikimaru][1].rank[0] == 0);
    assert(progress.missions[Rikimaru][0].rank[1] == 0);
    advance(masterResults[English][Rikimaru], 11, 1);

    reset(Ayame);
    releaseLanguage = 6;
    inventoryStorage.players[0].stock[18] = {StockUnlocked, 98};
    screen.update(&screen);
    assert(!screen.masterItem && inventoryStorage.players[0].stock[18].count == 99);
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
    assert(screen.labels[3].width == (64 << 4) && screen.labels[0].uv[0].v == (108 << 4));
    assert(screen.rank == 1 && groups[0] == "result_monzen_tetu_E.con");
    assert(loadouts[0].size == 1);
    // The first two matches come from rows 3 and 4 of the transposed scan.
    assert(screen.carried[0].item == 41 && screen.carried[0].count == 2);
    assert(screen.carried[1].item == 20 && screen.carried[1].count == 3);
    assert(screen.carried[2].item == 27 && screen.carried[2].count == 4);
    assert(!screen.carried[3].count && inventoryStorage.players[0].stock[31].count == 5);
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
        gameSave.data.difficulty = difficulty;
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
        assert(gameSave.data.flags & 1);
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
    missionStats[0].scoreCodeUses = 3;
    missionStats[0].continuesUsed = 1;
    inventoryStorage.players[0].stock[17].flags = StockUnlocked;
    selection = 6;
    screen.update(&screen);
    assert(screen.rank == 4 && screen.stealthPoints == 340 && screen.innocentPoints == -50);
    assert(screen.score == 370 && screen.killPoints == 20 && screen.stealthKillPoints == 60);
    assert(draws == 15 && screen.bonuses[0].item == 41);
    assert(screen.bonuses[1].item == 17 && screen.bonuses[1].count == 4);
    assert(!(gameSave.data.flags & 1) && !(progress.unlocks & (1 << 2)));
}

static void tick(unsigned buttons = 0)
{
    clockUV.clear();
    pressedButtons[0] = buttons;
    screen.update(&screen);
}

static void finish(unsigned buttons, unsigned expectedChoice)
{
    assert(screen.phase == 100);
    tick(buttons);
    assert(screen.phase == 101 && !choice);
    tick();
    assert(screen.phase == 102 && fading == 1);
    tick();
    assert(!choice && !stops && freed.empty());
    fadeReady = 1;
    tick();
    assert(stops == 1 && choice == expectedChoice && freed == groups);
}

static void skipToRewards()
{
    musicReady = 1;
    tick(ButtonA);
    assert(screen.step == 7 && screen.skip);
    tick();
    assert(screen.phase == 3 && screen.lastLabel == 11);
    tick(ButtonA);
    tick(ButtonB);
    assert(screen.phase == 10 && screen.lastLabel == -1 && screen.lastNumber == -1);
    tick();
    assert(screen.phase == 0 && !screen.skip);
}

static void checkPresentation()
{
    reset();
    tick();
    advance(masterResults[English][Rikimaru], 11, 1);
    gameFlags = 0x1800001;
    tick();
    assert(!screen.phase && gameFlags == 0x1800001);
    musicReady = 1;
    for (int i = 0; i < 360; ++i)
        tick();
    assert(gameFlags == 1 && screen.phase == 1 && screen.step == 7);
    tick();
    assert(sounds[52] == 6 && sounds[39] == 1);
    assert(screen.phase == 3 && screen.lastLabel == 11 && screen.lastNumber == 5);
    // The clock is capped at 99 minutes, 59 seconds and nine tenths.
    assert(clockUV == std::vector<int>({210, 210, 226, 146, 210, 242, 210}));
    tick(ButtonB);
    assert(screen.phase == 3);
    tick(ButtonA);
    assert(screen.step == 8 && sounds[39] == 2);
    for (int i = 0; i < 110; ++i)
        tick();
    assert(screen.step == 15);
    tick();
    tick();
    assert(screen.update == showResultRewards);
    tick();
    tick();
    assert(children.size() == 1 && children[0]->step == 0 && !screen.ready);
    screen.ready = 1;
    tick();
    tick();
    assert(children.size() == 2 && children[1]->step == 2);
    tick(ButtonA);
    tick();
    assert(children.size() == 8 && children.back()->step == 7);
    for (auto line : children)
        assert(line->screen == &screen && line->update == showRewardLine);
    finish(ButtonA | Start | ButtonB, 3);

    reset(Tesshu);
    tick();
    advance(masterResults[English][Tesshu], 11, 1);
    skipToRewards();
    tick();
    tick(ButtonA);
    assert(screen.phase == 11 && screen.skip && !screen.ready && moneyTasks == 1);
    screen.ready = 1;
    tick();
    finish(Start | ButtonA, 2);

    reset(Rikimaru, 28);
    tick();
    advance(masterResults[English][Rikimaru], 11, 1);
    skipToRewards();
    assert(screen.update == showStage28Verdict);
    tick();
    tick();
    assert(children.empty() && screen.labels[0].texture == 131);
    finish(ButtonA, 1);
}

static void checkRewardLine()
{
    reset();
    tick();
    advance(masterResults[English][Rikimaru], 11, 1);
    skipToRewards();
    screen.supplies[0] = {5, 8};
    screen.supplies[1] = {3, 12};
    tick();
    for (int frame = 0; frame < 500 && screen.phase != 100; ++frame) {
        tick();
        for (auto line : children)
            line->update(line);
    }
    assert(screen.phase == 100 && children.size() == 8);
    RewardDisplay *supplies = children[1];
    assert(supplies->phase == 6 && supplies->spriteCount == 7);
    assert(supplies->sprites[2].uv[0].u == 4 * 32 * 16);
    assert(supplies->sprites[3].uv[0].u == 8 * 19 * 16 + 8);
    assert(supplies->sprites[5].uv[0].u == 19 * 16 + 8);
    assert(supplies->sprites[6].uv[0].u == 2 * 19 * 16 + 8);
    assert(children[4]->spriteCount == 5);
    assert(children[4]->sprites[3].texture == 68);
    assert(children[4]->sprites[4].texture == 66 || children[4]->sprites[4].texture == 67);
    finish(ButtonA, 1);
    for (auto line : children) {
        line->update(line);
        assert(dismissed == line);
    }

    reset();
    releaseLanguage = German;
    screen.skip = 1;
    screen.extras[0] = {3, 4};
    screen.extras[1] = {5, 7};
    RewardDisplay line = {};
    line.screen = &screen;
    line.step = 2;
    showRewardLine(&line);
    showRewardLine(&line);
    assert(line.phase == 5 && line.itemIndex == 2 && line.spriteCount == 6);
    assert(!sounds[21]);
}

static void checkPay(int time, int bonus, int skipAt, int start)
{
    reset(Tesshu);
    screen.time = time;
    screen.score = 465;
    screen.masterItem = 27;
    screen.carried[0] = {6, 12};
    screen.carried[1] = {7, 2};
    missionStats[0].collectedFunds = 125;
    progress.inventory[Tesshu].funds = start;

    RewardDisplay pay = {};
    pay.screen = &screen;
    int frame = 0;
    for (; frame < 300 && !screen.ready; ++frame) {
        if (frame == skipAt)
            screen.skip = 1;
        showResultMoney(&pay);
        assert(progress.inventory[Tesshu].funds == start);
    }
    assert(screen.ready && pay.phase == 10 && pay.step == 5);
    assert(pay.itemIndex == 2 && pay.carriedCount == 2);
    assert(pay.itemPay == 50 * 12 + 480 * 2);
    assert(pay.timePay == bonus && pay.scorePay == 930 && pay.pickedUp == 125);
    assert(pay.total == 2615 + bonus);
    if (skipAt >= 0)
        assert(frame == skipAt + 2);
    choice = 1;
    showResultMoney(&pay);
    assert(dismissed == &pay);
    assert(progress.inventory[Tesshu].funds == (start == 1000 ? 3615 + bonus : 99999999));
}

static void checkFunds()
{
    const int minutes[] = {21, 23, 26, 29, 30};
    const int bonuses[] = {220, 160, 120, 80, 30, 0};
    for (int i = 0; i < 5; ++i) {
        for (int skip : {-1, 0, 85}) {
            checkPay(minutes[i] * 3600 - 1, bonuses[i], skip, 1000);
            checkPay(minutes[i] * 3600, bonuses[i+1], skip, 1000);
        }
    }
    checkPay(600, 220, -1, 99999998);
    reset(Tesshu);
    screen.score = -100;
    screen.time = 110000;
    RewardDisplay pay = {};
    pay.screen = &screen;
    for (int i = 0; i < 250 && !screen.ready; ++i)
        showResultMoney(&pay);
    assert(screen.ready && pay.total == 0 && pay.step == 4);

    submits = 0;
    drawFunds(100, 10, 12, 24, -20);
    assert(submits == 1 && numbers.uv[0].u == 8);
    drawFunds(100, 10, 12, 24, 100000000);
    assert(submits == 9 && numbers.uv[0].u == 9 * 19 * 16 + 8);
}

static int runBackdrop(int end, bool skip, int maxFrames)
{
    int frames = 0;
    screen.skip = skip;
    for (; frames < maxFrames && backdrop.phase != end; ++frames)
        backdrop.update(&backdrop);
    assert(backdrop.phase == end);
    choice = 1;
    backdrop.update(&backdrop);
    assert(dismissed == &backdrop);
    return frames;
}

static void checkBackdrops()
{
    for (int skip : {0, 1}) {
        reset(Ayame);
        missionStats[0].timesSpotted = 1;
        tick();
        advance(stageResults[English][Ayame][0], 19, 0);
        assert(backdrop.update == showStageBackdrop);
        int frames = runBackdrop(4, skip, 400);
        assert(frames == (skip ? 2 : 355) && flash == 20);
        assert(!backdrop.backgroundX && !backdrop.portraitX);
        assert(backdrop.sprites[0].rgba == 0x80808080 && backdrop.sprites[15].rgba == 0x80808080);

        reset();
        tick();
        advance(masterResults[English][Rikimaru], 11, 1);
        assert(backdrop.update == showMasterBackdrop);
        frames = runBackdrop(2, skip, 400);
        assert(frames == (skip ? 1 : 321) && flash == (skip ? 10 : 0));
        assert(quads == frames && backdrop.scroll > 0 && backdrop.scroll < 1);
        assert(backdrop.sprites[0].rgba == 0x80808080);

        reset(Tesshu);
        missionStats[0].timesSpotted = 10;
        tick();
        advance(monzenResults[English][Tesshu], 9, 0);
        assert(backdrop.update == showTesshuBackdrop);
        frames = runBackdrop(11, skip, 600);
        assert((skip ? frames == 2 : frames > 400) && flash == (skip ? 10 : 0));
        assert(!backdrop.opacity && backdrop.intensity == 0x800000);
        assert(!backdrop.sprites[0].uv[0].u && backdrop.sprites[0].uv[1].u == (640 << 4));
    }
}

int main()
{
    checkContinueDeduction();
    checkRanks();
    checkRewards();
    checkProgress();
    checkPresentation();
    checkRewardLine();
    checkFunds();
    checkBackdrops();
}
