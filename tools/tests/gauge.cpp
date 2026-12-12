// Run the real allocator, scheduler, scoring, skill lookup and draw queue.
// Stand in for system input, audio, camera shake and the subsequent skill demo.
#include "stealth_gauge.h"
#include "block_pool.h"
#include "camera_control.h"
#include "character.h"
#include "draw_queue.h"
#include "fade.h"
#include "packet_api.h"
#include "save.h"
#include "screen.h"
#include <cassert>

static Actor player;
Actor *playerActors[2] = {&player};
SaveData gameSave;
int playerPort[2] = {0, 1};
short currentStage, screenFadeAlpha;
unsigned releasedButtons[2], repeatButtons[2];
ProjectionSettings viewports[3];
static int notes, shakes, demos;

void emptyTask(void *) {}
void finishPackets(PacketCursor *) {}
void selectPacketLayer(int, int) {}
void shakePlayerView(int) {}
void shakeCamera(int id, int index, int type, const Vec4 *source)
{
    assert(id == -1 && index == 4 && !type && source == &player.stagePosition);
    ++shakes;
}
int playEffect(unsigned short id, unsigned char source)
{
    assert(id == 43 && !source);
    return ++notes;
}
SkillDemo *startSkillDemo(short playerIndex)
{
    assert(playerIndex == 0);
    ++demos;
    return nullptr;
}
float randomUnit() { return 0.5f; }
int randomBelow(int limit) { return limit - 1; }

static void tick()
{
    drawQueue.count = 0;
    drawQueue.first = nullptr;
    runTasks(0);
    int linked = 0;
    for (DrawCommand *cmd = drawQueue.first; cmd; cmd = cmd->next) {
        assert(++linked <= drawQueue.count);
        if (cmd->next)
            assert(cmd->textured[0].z <= cmd->next->textured[0].z);
    }
    assert(linked == drawQueue.count);
}

static void checkAward(bool pal, int start, int amount, int total, int symbols)
{
    MissionStats &stats = missionStats[0];
    stats.stealthGauge = stats.displayedGauge = start;
    notes = shakes = demos = 0;
    gameFlags = pal ? Timing50Hz : 0;
    addStealthGauge(amount, 0);
    assert(taskCount == 4 && actorPauses() == 1 && suspendActors && timerFlags == 1 && eventBlockers == 1);
    assert(stats.stealthGauge == total && stats.displayedGauge == start);
    int duration = symbols ? (pal ? 100 : 120) + (symbols - 1) * 10 : 60;
    for (int frame = 0; frame < duration; ++frame) {
        tick();
        int displayed = start + (frame + 1) / 7;
        assert(stats.displayedGauge == (displayed < total ? displayed : total));
        if (!symbols) {
            assert(!drawQueue.count);
        } else if (!frame) {
            assert(drawQueue.count == (symbols == 1 ? 11 : 3));
            assert(drawQueue.commands[0].texture == (start >= 32 ? 2 : 9));
            if (symbols == 1) {
                for (int i = 1; i <= 8; ++i) {
                    DrawCommand &cmd = drawQueue.commands[i];
                    assert(cmd.type == Triangle && cmd.texture == 2);
                    assert(cmd.textured[0].x == 200 && cmd.textured[0].y == 240);
                }
            }
        }
        assert(actorPauses() && !demos);
    }
    tick();
    assert(!actorPauses() && !suspendActors && !timerFlags && !eventBlockers);
    assert(notes == (symbols ? symbols : 1) && shakes == notes);
    assert(demos == (total == MaxStealthGauge && !activeSkills[0]));
    tick();
    assert(taskCount == 2);
}

static void checkLoss()
{
    MissionStats &stats = missionStats[0];
    stats.displayedGauge = stats.stealthGauge = 9;
    lowerGauge(6, 0);
    assert(stats.stealthGauge == 3 && stats.displayedGauge == 9);
    for (int frame = 0; frame < 70; ++frame) {
        tick();
        if (frame == 0) {
            assert(drawQueue.count == 30);
            assert(drawQueue.commands[0].texture == 6);
            assert(drawQueue.commands[0].blend != drawQueue.commands[15].blend);
        }
        if (frame == 7)
            assert(drawQueue.count == 60);
        if (frame == 28)
            assert(drawQueue.count == 90);
    }
    assert(stats.displayedGauge == 3 && taskCount == 2);
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    viewports[0].scaleY = 0.5f;
    gameSave.controls[0][1] = 1;
    currentStage = 3;
    checkAward(false, 0, 2, 2, 0);
    checkAward(false, 3, 1, 4, 1);
    checkAward(true, 3, 6, 9, 2);
    checkAward(true, 32, 6, 36, 1);
    activeSkills[0] = currentSkill(0);
    checkAward(false, 32, 6, 36, 1);
    checkLoss();
    currentStage = 20;
    addStealthGauge(4, 0);
    assert(taskCount == 2 && !lowerGauge(1, 0));
    currentStage = 17;
    checkAward(false, 0, 6, 0, 0);
    currentStage = 3;
    addStealthGauge(6, 0);
    releasedButtons[0] = ButtonB;
    tick();
    assert(!actorPauses() && !eventBlockers && !timerFlags);
    releasedButtons[0] = 0;
    for (int i = 0; i < 45; ++i)
        tick();
    assert(taskCount == 2 && missionStats[0].displayedGauge == 6);
}
