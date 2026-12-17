#include "../../src/results/result_task.h"
#include "enemy_data.h"
#include "audio.h"
#include "character.h"
#include "credits.h"
#include "environment.h"
#include "fade.h"
#include "mission.h"
#include "lobby_results.h"
#include "movie.h"
#include "packet_api.h"
#include "save_task.h"
#include "stage_resources.h"
#include "texture_cache.h"
#include "view.h"
#include <cassert>
#include <cstring>

static Credits staff;
static Mission flow;
static int released, stopped, music, active, lastFade, panels, bars, texture, online, items;
static unsigned visible;
unsigned pressedButtons[2], frameBlend, screenEffects, stageSignals;
int stageValue674, stageValue1d8, sessionInterrupted, returningToLobby;
float projectionDepthMax;
short currentStage, storyMoviePlaying;
signed char storyMovie, movieStopRequested;
unsigned short stageLayout;
static Camera camera;
Camera *primaryCamera = &camera;
DrawQueue drawQueue;
TextureCache textureCache;
PacketCursor *packetCursor;
Task *activeSaveTask;
SaveBuffer gameSave;
GameProgress progress;
short enemyLayout, missionNumber;
int titleReturn;
static int titles;
static ResultTask results;

Task *createTask(TaskCallback callback, short priority, unsigned bytes, const char *name)
{
    if (!std::strcmp(name, "rslt ")) {
        assert(priority == 30000 && bytes == sizeof(results));
        results.update = callback;
        return &results;
    }
    assert(!std::strcmp(name, "Staff") && callback == updateCredits);
    assert(priority == 32690 && bytes == sizeof(Credits));
    staff = {};
    staff.update = callback;
    return &staff;
}
void destroyTask(Task *task) { assert(task == &staff); ++stopped; }
void resetMissionProcess(Mission *state) { state->phase = state->frames = 0; }
void resetMissionDisplay() {}
void releaseMissionScene(int stage) { assert(stage == currentStage); }
void releaseScene(int index) { assert(index == 1); ++released; }
void changeMissionProcess(void *p, TaskCallback next) { ((Mission *)p)->update = next; }
void updateSessionMenu(void *) {}
void updateResults(void *) {}
void updateStage28Results(void *) {}
void loadMission(void *) {}
void returnToTitle(void *) { ++titles; }
void selectMultiplayerCharacters(void *) {}
void beginSave(signed char confirm) { assert(confirm); activeSaveTask = &flow; }
void resetEffects() {}
int checkEffectVolumes(unsigned short, unsigned short, unsigned short) { return 1; }
void prepareMissionMenu() {}
int onlineSessionActive() { return online; }
int sessionWasInterrupted() { return sessionInterrupted; }
void setSessionInterruption(int flag) { sessionInterrupted = flag; }
void setLocalPlayers(int count) { assert(count == 2); }
void setupLoadout(int, int) {}
void giveStartingItems(int) { ++items; }
LobbyUpdateTask *beginLobbyUpdate(int broadcast) { return nullptr; }

TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
int TextureCache::loadGroup(const char *path, int mode)
{
    assert(!std::strcmp(path, "staff_E.con") && mode == 0x200000);
    return 1;
}
void TextureCache::releaseGroup(const char *path)
{
    assert(!std::strcmp(path, "staff.con"));
    ++released;
}
DrawQueue::DrawQueue() {}
void DrawQueue::screenSprite(const TexturedPoint *p)
{
    assert(p == staff.pages[texture - 205] && p[0].x == 64 && p[3].x == 576);
    assert(p[0].y < 480 && p[3].y >= 0 && p[0].y == p[1].y && p[2].y == p[3].y);
    assert(p[0].v == 0 && p[1].u == 1 && p[3].color == 0x80808080);
    visible |= 1u << (texture - 205);
    ++panels;
}
PacketCursor *setPacketTexture(PacketCursor *c, int slot)
{
    assert(slot >= 205 && slot < 205 + CreditPages);
    texture = slot;
    return c;
}
PacketCursor *resetPacketBlend(PacketCursor *c) { return c; }
PacketCursor *packetState(PacketCursor *c, unsigned state) { assert(!state); return c; }
PacketCursor *submitRectangle(PacketCursor *c, const RectPacket *r)
{
    assert(r->rgba == 0x80000000 && r->corners[1].x - r->corners[0].x == 640 * 16);
    ++bars;
    return c;
}
int musicState() { return music; }
int playMusic(unsigned short track) { assert(track == 32); music = MusicPlaying; return 1; }
int loadLoopingMusic(unsigned short track) { assert(track == 32); return 1; }
int fadeMusic(unsigned short rate) { assert(rate == 850); music = MusicFading; return 1; }
int closeMusic() { music = MusicIdle; return 1; }
void startFade(int frames, FadeMode mode)
{
    assert(mode == (frames < 100 ? FromBlack : ToBlack));
    lastFade = frames;
}
int fadeComplete() { return 1; }
void setFog(float, float, int, int, int, int, float) {}

void showMissionPreview(void *) {}
void selectMission(void *) {}
void selectMissionItems(void *) {}
void loadPlayerSounds(int, int) {}
int playerSoundsReady() { return 1; }
int loadMusic(unsigned short track) { assert(track == 4); return 1; }
void finishFade(FadeMode mode) { assert(mode == FromBlack); }

static void chooseResult(int stage, unsigned choice)
{
    currentStage = stage;
    flow = {};
    music = MusicIdle;
    showResults(&flow);
    showResults(&flow);
    showResults(&flow);
    assert(flow.phase == 500 && results.choice == &flow.menuChoice);
    assert(results.update == (stage == 28 ? updateStage28Results : updateResults));
    *results.choice = choice;
    showResults(&flow);
    showResults(&flow);
}

static void checkResults()
{
    titles = 0;
    flow = {};
    currentStage = 26;
    stageLayout = Rikimaru;
    missionNumber = 0;
    showResults(&flow);
    assert(currentStage == 3 && flow.update == selectMission && gameMode == MissionScreen);
    gameSave.data.settings[1] = 0;
    enemyLayout = 2;
    progress = {};
    progress.missions[0][1].rank[2] = -1;
    chooseResult(3, 1);
    showResults(&flow);
    showResults(&flow);
    assert(flow.update == showMissionPreview && missionNumber == 1);
    assert(currentStage == 2 && enemyLayout == 1);

    enemyLayout = 2;
    for (signed char &rank : progress.missions[0][2].rank)
        rank = -1;
    chooseResult(2, 1);
    showResults(&flow);
    showResults(&flow);
    assert(currentStage == 4 && !enemyLayout && !progress.missions[0][2].rank[0]);
    gameSave.data.settings[1] = 1;
    chooseResult(4, 2);
    assert(activeSaveTask && flow.phase == 503);
    activeSaveTask = nullptr;
    showResults(&flow);
    showResults(&flow);
    showResults(&flow);
    assert(flow.update == selectMissionItems && gameMode == ItemScreen);

    chooseResult(28, 1);
    assert(flow.phase == 600 && !activeSaveTask);
    showResults(&flow);
    showResults(&flow);
    assert(titleReturn && titles == 1);
    stageLayout = Tesshu;
    missionNumber = 7;
    gameSave.data.settings[1] = 0;
    chooseResult(0, 1);
    showResults(&flow);
    showResults(&flow);
    showResults(&flow);
    assert(titles == 2);
}
static void tickStaff()
{
    advanceTimers(0, 0, 0);
    staff.update(&staff);
}

static void scroll(bool skip)
{
    unsigned done = 0;
    int before = stopped;
    music = MusicPlaying;
    visible = 0;
    assert(startCredits(&done, skip) == &staff);
    assert(staff.eventMode == skip && staff.pages[16][3].y == 8640);
    for (int i = 0; i < 6; ++i)
        tickStaff();
    assert(staff.phase == 11 && lastFade == 60 && frameBlend == 56);
    tickStaff();
    assert(visible == 1);
    if (skip) {
        pressedButtons[0] = Start;
        tickStaff();
        pressedButtons[0] = 0;
        tickStaff();
        assert(staff.phase == 20 && lastFade == 180 && music == MusicFading);
        for (int i = 0; i < 180; ++i)
            tickStaff();
        assert(staff.phase == 20);
        tickStaff();
    } else {
        for (int i = 1; i < CreditScrollFrames; ++i)
            tickStaff();
        assert(visible == 0x1ffff && music == MusicPlaying);
        for (int i = 0; i < 481; ++i)
            tickStaff();
        assert(music == MusicIdle && staff.phase == 25);
        tickStaff();
        assert(lastFade == 300);
    }
    assert(staff.phase == 26 && !done);
    tickStaff();
    music = MusicIdle;
    tickStaff();
    assert(done && stopped == before + 1 && !frameBlend && !stageValue674);
}

int main()
{
    scroll(false);
    scroll(true);
    assert(released == 2 && panels > CreditScrollFrames && bars > CreditScrollFrames);
    for (currentStage = 0; currentStage <= 30; ++currentStage) {
        for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
            flow.update = finishMission;
            finishMission(&flow);
            if (currentStage == 19 || currentStage == 27)
                assert(flow.update == finishMission);
            else if (currentStage == 17)
                assert(flow.update == playEnding);
            else if ((currentStage == 0 && stageLayout == Tesshu) || (currentStage == 9 && stageLayout == Ayame))
                assert(flow.update == showCredits);
            else
                assert(flow.update == showResults);
        }
    }
    flow = {};
    for (int i = 0; i < 6; ++i)
        playEnding(&flow);
    assert(storyMovie == 3 && flow.phase == 3);
    storyMovie = 0;
    playEnding(&flow);
    playEnding(&flow);
    assert(flow.update == showResults);

    currentStage = 2;
    gameFlags = SplitScreen;
    finishMission(&flow);
    assert(flow.update == showCoopResults);
    flow.resultFlags = 8;
    for (int i = 0; i < 4; ++i)
        showCoopResults(&flow);
    assert(flow.update == loadMission && items == 2 && gameMode == 2);
    online = sessionInterrupted = 1;
    flow.phase = 10;
    flow.resultFlags = 32;
    showCoopResults(&flow);
    assert(!sessionInterrupted && returningToLobby && flow.update == updateSessionMenu);
    gameSave.data.settings[1] = 1;
    currentStage = 28;
    assert(!saveAfterMission(&flow));
    currentStage = 5;
    assert(saveAfterMission(&flow) && gameMode == 14 && !missionSaveFinished(&flow));
    activeSaveTask = nullptr;
    assert(missionSaveFinished(&flow) && gameMode == 2);
    checkResults();
}
