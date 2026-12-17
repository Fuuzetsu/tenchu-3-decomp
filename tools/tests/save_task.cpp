#include "application.h"
#include "draw_queue.h"
#include "input.h"
#include "packet_api.h"
#include "save_task.h"
#include <cassert>
#include <cstring>

static SaveTask job;
static int exists, readable, writable, writes, resets, deleted, account, found, names, dashboard;
static int blocks, selected, sprites, digit;
unsigned sharedPressed, pressedButtons[2];
int playerPort[2], forceControllerCheck;
PacketCursor *packetCursor;
DialogBox warningBox;
SpriteLayout warningLayouts[10] = {{48, 176, 0, 0, 0, 544, 128}};
DrawQueue drawQueue;
const unsigned short *saveName;

Task *createTask(TaskCallback update, short priority, unsigned size, const char *name)
{
    assert(!activeSaveTask && priority == 31000 && size == sizeof(job));
    assert(!std::strcmp(name, "MCGALOAD") || !std::strcmp(name, "MCGSAVE"));
    job = {};
    job.update = update;
    return &job;
}
void destroyTask(Task *task) { assert(task == &job && !activeSaveTask); }
int saveExists() { return exists; }
int availableSaveBlocks(unsigned required) { assert(required == 3); return blocks; }
int readGameSave(SaveData *data)
{
    assert(data == &gameSave.data);
    if (readable)
        data->progress.unlocks = 85;
    return readable;
}
int writeGameSave(SaveData *data)
{
    if (data == &newGame)
        ++resets;
    else {
        assert(data == &gameSave.data && data->progress.unlocks == 98);
        ++writes;
    }
    return writable;
}
extern "C" unsigned XDeleteSaveGame(const char *root, const unsigned short *name)
{
    assert(!std::strcmp(root, "U:\\") && name == saveName);
    ++deleted;
    return 0;
}
int launchDashboard(int reason) { assert(reason == 2); ++dashboard; return (int)0x80004005; }
int accountNoticePending() { return account; }
unsigned acceptedInviteFlags() { return 1; }
void findAccountName() { ++found; }
void drawAccountName(int x, int y) { assert(x == 84 && y == 212); ++names; }

DrawQueue::DrawQueue() {}
void DrawQueue::screenSprite(const TexturedPoint *) { assert(::selected == ErrorTexture); }
PacketCursor *setPacketBlend(PacketCursor *c, unsigned blend) { assert(blend == 0x44); return c; }
PacketCursor *setPacketTexture(PacketCursor *c, int texture) { selected = texture; return c; }
PacketCursor *submitSprite(PacketCursor *c, const SpritePacket *s)
{
    assert(selected == s->texture && s->flags == EnableBlend);
    assert(s->corners[1].x - s->corners[0].x == s->width);
    if (s->width == 16 * 16)
        digit = s->uv[0].u / 256;
    ++sprites;
    return c;
}

static void tick(unsigned button = 0, unsigned shared = 0)
{
    assert(activeSaveTask == &job);
    pressedButtons[0] = button;
    sharedPressed = shared;
    job.update(&job);
}

static void waitFrames(int frames)
{
    for (int i = 0; i < frames; ++i)
        tick();
}

int main()
{
    initializeSaveState();
    assert(gameSave.data.version == 10 && progress.unlocks == 3);
    beginAutoLoad();
    tick();
    assert(autoLoadResult == 20 && !activeSaveTask && !sprites);
    beginLoadWarning();
    waitFrames(10);
    assert(!sprites);
    tick(0, Start);
    assert(!activeSaveTask && autoLoadResult == -1 && sprites == 1);

    exists = 1;
    beginAutoLoad();
    tick();
    assert(autoLoadResult == 10 && !activeSaveTask);
    beginLoadWarning();
    waitFrames(10);
    tick(0, ButtonA);
    assert(deleted == 1 && job.message == ConfirmNewSave);
    tick(0, Start);
    writable = 1;
    tick();
    assert(job.timer == 59 && resets == 1);
    waitFrames(59);
    assert(job.message == SaveComplete);
    waitFrames(60);
    assert(!activeSaveTask);

    readable = 1;
    beginAutoLoad();
    tick();
    assert(progress.unlocks == 85 && job.message == LoadComplete && job.timer == 59);
    waitFrames(59);
    assert(!activeSaveTask && !autoLoadResult);
    account = 1;
    beginLoadWarning();
    waitFrames(11);
    assert(names == 1 && found == 1 && job.message == AccountNotice);
    tick(0, Start);
    tick();
    assert(!activeSaveTask);

    beginLoad(0);
    tick(ButtonA);
    tick();
    assert(job.message == ReadingSave && job.timer == 59);
    waitFrames(119);
    assert(!activeSaveTask);
    beginLoad(0);
    tick(ButtonB);
    tick();
    assert(!activeSaveTask);

    progress.unlocks = 98;
    beginSave(1);
    tick(ButtonB);
    assert(job.message == ConfirmExit);
    tick(ButtonB);
    assert(job.message == ConfirmSave);
    tick(ButtonA);
    tick();
    assert(job.message == ConfirmOverwrite && !writes);
    tick(ButtonA);
    tick();
    assert(job.timer == 59 && writes == 1);
    waitFrames(119);
    assert(!activeSaveTask);

    exists = 0;
    blocks = -1;
    beginSave(0);
    tick(ButtonA);
    waitFrames(2);
    assert(job.message == InsufficientSpace && digit == 1);
    tick(ButtonB);
    tick(ButtonA);
    assert(dashboard == 1);
    tick(ButtonB);
    tick(ButtonA);
    assert(!activeSaveTask && !gameSave.data.settings[1]);
    blocks = 3;
    writable = 0;
    beginSave(0);
    tick(ButtonA);
    waitFrames(2);
    assert(job.message == WriteFailed && writes == 2);
    tick(Start);
    assert(!activeSaveTask);

    blocks = -2;
    playerPort[0] = UnassignedPort;
    beginSpaceWarning();
    waitFrames(10);
    tick(ButtonA);
    assert(activeSaveTask && !forceControllerCheck && digit == 0);
    tick(0, ButtonA);
    assert(!activeSaveTask);
    playerPort[0] = 1;
    beginSpaceWarning();
    waitFrames(10);
    tick(0, ButtonA);
    assert(activeSaveTask && forceControllerCheck);
    tick(ButtonB);
    tick(ButtonB);
    tick(ButtonA);
    assert(!activeSaveTask && !forceControllerCheck);
}
