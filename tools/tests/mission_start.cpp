#include "mission_selection.h"
#include "item_selection.h"
#include "character_menu.h"
#include "multiplayer_menu.h"
#include "mission_preview.h"
#include "area_loading.h"
#include "character.h"
#include "enemy_data.h"
#include "audio.h"
#include "body_list.h"
#include "draw_queue.h"
#include "enemy.h"
#include "environment.h"
#include "fade.h"
#include "item_manager.h"
#include "linkage.h"
#include "mission.h"
#include "movie.h"
#include "packet_api.h"
#include "save_task.h"
#include "session_packet.h"
#include "settings.h"
#include "stage_collision.h"
#include "stage_control.h"
#include "stage_props.h"
#include "stage_resources.h"
#include "texture_cache.h"
#include "view.h"
#include "weapon_effects.h"
#include <cassert>
#include <cstring>
#include <initializer_list>

static Mission proc;
Mission *mission;
short currentStage, missionNumber, storyMoviePlaying;
signed char movieStopRequested, storyMovie;
unsigned stageSignals, displayFlags, screenEffects, frameBlend, controlLocks;
unsigned short commonResourcesReady, stageLayout, secondLayout;
int stageLoadStep, stageValue674, onlineEnabled, cableConnected, peerReady;
Task *activeSaveTask;
Actor *playerActors[2];
static Actor actors[2];
static Camera camera;
Camera *primaryCamera = &camera;
TextureCache textureCache;
DrawQueue drawQueue;
static int saves, resets, releases, regions, ratings, music, lightResets, soundStage, soundReady;
static int scene, loaded, collisions, props, players, effects, stageStarted, sessionResets;
static unsigned signals;
static signed char *ready;
static int *loading;

static TitleTask title;
static unsigned *selection;
static int track, playing, items, menuStage, loadCount, splitCount, active;
unsigned short releaseLanguage;
short enemyLayout;
int playerPort[2], ignoreSessionTimeout;
Camera cameras[4];
Loadout loadouts[2];

void updateJapaneseTitle(void *) {}
void updateLocalizedTitle(void *) {}
void updateSessionMenu(void *) {}
void clearActiveSkills() {}
void resetInventory(int) {}
int loadMusic(unsigned short id) { track = id; return 1; }
int playMusic(unsigned short id) { assert(track == id); playing = id; return 1; }
int fadeMusic(unsigned short rate) { assert(rate == 550); return 1; }
int loadLoopingMusic(unsigned short id) { track = id; return 1; }
void setLocalPlayers(int count) { splitCount = count; }
void loadPlayerSounds(int layout, int player)
{
    assert(player == 1 ? layout == stageLayout : layout == secondLayout);
    ++loadCount;
}
int playerSoundsReady() { return soundReady; }
int missionSlot(int, int stage) { return stage + 1; }
void setupLoadout(int player, int reset) { assert(reset); loadouts[player].size = 3; }
void giveStartingItems(int) { ++items; }
void setEnvironment(int stage) { assert(stage == 200); }
void setFog(float a, float b, int, int, int, int, float) { assert(a == 4000 && b == 5000); }
void setStageActive(int on) { active = on; }
int onlineSessionActive() { return onlineEnabled; }
void prepareMissionMenu() {}
ItemSelection *openItemSelection(unsigned *choice) { selection = choice; return 0; }
MultiplayerMenu *openMultiplayerMenu(unsigned *choice) { selection = choice; *selection = 0; return 0; }
CharacterMenu *openCharacterSelection(unsigned *choice, int mode) { assert(!mode); selection = choice; return 0; }
MissionSelection *openMissionSelection(unsigned *choice) { selection = choice; *selection = 0; return 0; }
MissionPreview *openMissionPreview(unsigned *choice, int stage) { selection = choice; menuStage = stage; return nullptr; }

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    if (!std::strcmp(name, "Title")) {
        assert(size == sizeof(TitleTask) && priority == 30000);
        title.update = callback;
        return &title;
    }
    assert(!std::strcmp(name, "Procs") && size == sizeof(proc) && priority == -32766);
    proc = {};
    proc.update = callback;
    return &proc;
}

void resetProcessEffects() { ++resets; }
void finishFade(FadeMode mode) { assert(mode == FromBlack); }
void beginAutoLoad() { ++saves; activeSaveTask = &proc; }
void applyRegionalEffects() { ++regions; }
StageLoad *startSceneLoad(unsigned short index, signed char *done)
{
    scene = index;
    ready = done;
    assert(!*ready);
    return nullptr;
}
int stageResourceIndex() { return currentStage + 4; }
void releaseScene(int index) { assert(index == currentStage + 4 || index == 18 || index == 19); ++releases; }
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
void TextureCache::releaseGroup(const char *name)
{
    assert(!std::strcmp(name, "ESRB.con") && ratings % 240 == 0);
    ++releases;
}
DrawQueue::DrawQueue() {}
void DrawQueue::screenSprite(const TexturedPoint *v)
{
    assert(v[0].x == 0 && v[0].y == 0 && v[3].x == 640 && v[3].y == 480);
    assert(v[1].u == 1 && v[2].v == 1 && v[3].color == 0x80808080);
    ++ratings;
}
PacketCursor *setPacketTexture(PacketCursor *c, int texture) { assert(texture == 73); return c; }
PacketCursor *setPacketBlend(PacketCursor *c, unsigned blend) { assert(blend == 0x44); return c; }
void runMission(void *) { assert(false); }

void loadStageSounds(int stage) { soundStage = stage; }
int stageSoundsReady() { return soundReady; }
void startFade(int frames, FadeMode mode)
{
    assert((frames == 5 && mode == ToBlack) || ((frames == 60 || frames == 20) && mode == FromBlack));
}
void resetLights() { ++lightResets; }
void startBodyContacts() {}
void beginCollisionLoad(short stage) { assert(stage == currentStage); }
void resetNoticeableItems() {}
void resetFallenActors() {}
LoadingScreen *openLoadingScreen(int *status, unsigned stage)
{
    assert(stage == currentStage && !*status);
    loading = status;
    return nullptr;
}
void resetStage() {}
int loadStage() { return loaded; }
int loadCollision() { return collisions; }
void createStageProps() { ++props; }
Actor *createPlayer(unsigned char player, short layout)
{
    assert(layout == (player ? secondLayout : stageLayout));
    ++players;
    return &actors[player];
}
void initWeaponEffects() { ++effects; }
void loadStageLighting(int stage) { assert(stage == currentStage); }
int startStageScene(int stage) { assert(stage == currentStage); return stageStarted; }
void queueSessionSignal(unsigned flags) { assert(flags == 1 || flags == 2); }
unsigned sessionSignals() { return signals; }
void clearSessionSignal(unsigned flags) { signals &= ~flags; }
void resetSessionFrames() { ++sessionResets; }
int musicState() { return music; }

static void tick() { proc.update(&proc); }

static void checkOpening(int skip)
{
    changeMissionProcess(&proc, playOpening);
    tick();
    assert(gameMode == TitleScreen && storyMovie == 1 && !movieStopRequested);
    for (int movie : {1, 4, 6}) {
        assert(storyMovie == movie);
        tick();
        assert(storyMovie == movie);
        storyMovie = 0;
        movieStopRequested = movie == skip;
        tick();
        if (movie != 6)
            tick();
        if (movieStopRequested)
            break;
    }
    assert(proc.phase == 50 && !proc.frames);
    int before = ratings;
    for (int i = 0; i < 240; ++i)
        tick();
    assert(ratings == before + 240 && proc.frames == 240);
    tick();
    tick();
    tick();
    assert(proc.update == updateTitle && !proc.frames && !proc.phase);
}

static void startSelection(bool split)
{
    returnToTitle(&proc);
    proc.skipIntro = 1;
    tick();
    tick();
    tick();
    assert(proc.phase == 13 && title.choice == &proc.menuChoice);
    if (split)
        gameFlags |= SplitScreen;
    *title.choice = 1;
    tick();
    tick();
    assert(proc.update == (split ? selectMultiplayerCharacters : selectCharacters));
    tick();
    if (!split) {
        assert(scene == 18 && proc.phase == 2 && cameras[2].nearMargin == 1);
        *ready = 1;
        tick();
        tick();
    }
    assert(track == 10 && selection == &proc.menuChoice);
}

static void checkTitle()
{
    releaseLanguage = English;
    gameFlags = SplitScreen;
    tick();
    assert(playerPort[0] == UnassignedPort && playerPort[1] == UnassignedPort);
    for (int i = 0; i < 17; ++i)
        tick();
    assert(proc.phase == 2);
    music = MusicIdle;
    tick();
    assert(storyMovie == 2 && proc.titleCycle == 1);
    storyMovie = 0;
    for (int i = 0; i < 8; ++i)
        tick();
    assert(proc.phase == 13 && track == 2 && playing == 2 && !(gameFlags & SplitScreen));
    assert(title.timeout == 1800 && title.update == updateLocalizedTitle);
    *title.choice = -1;
    tick();
    assert(proc.update == playOpening);

    releaseLanguage = Japanese;
    stageLayout = 0;
    startSelection(false);
    assert(title.update == updateJapaneseTitle);
    *selection = 2;
    tick();
    tick();
    tick();
    tick();
    assert(proc.update == selectMission && currentStage == 26);
    for (int i = 0; i < 5; ++i)
        tick();
    assert(proc.update == loadMission && !active);

    progress.flags[1] |= 2;
    currentStage = 3;
    startSelection(false);
    *selection = 2;
    for (int i = 0; i < 5; ++i)
        tick();
    assert(proc.update == selectMission && proc.phase == 1);
    *selection = 1;
    for (int i = 0; i < 6; ++i)
        tick();
    assert(scene == 19 && missionNumber == 4);
    *ready = 1;
    tick();
    assert(menuStage == 3);
    *selection = 1;
    tick();
    tick();
    assert(proc.update == selectMissionItems && track == 6 && active);
    *selection = 1;
    tick();
    assert(!active && (stageSignals & 1));
    tick();
    assert(proc.update == loadMission && gameMode == 2);

    startSelection(true);
    assert(splitCount == 2);
    *selection = 1;
    tick();
    tick();
    soundReady = 0;
    tick();
    assert(proc.phase == 51 && items == 2);
    onlineEnabled = soundReady = 1;
    tick();
    assert(proc.update == loadMission && ignoreSessionTimeout);
    startSelection(true);
    setSessionInterruption(1);
    assert(!sessionExitRequested());
    setSessionExit(1);
    assert(sessionExitRequested());
    setSessionExit(0);
    *selection = 2;
    tick();
    tick();
    assert(proc.update == updateSessionMenu && proc.phase == 11);
    assert(returningToLobby && !sessionWasInterrupted());
}

int main()
{
    resetSaveData();
    gameSave.data.progress.unlocks = 17;
    createMission(3, 9);
    assert(mission == &proc && proc.idleSeconds == 3 && proc.limitSeconds == 9 && proc.group == 1);
    assert(progress.unlocks == 17 && proc.update == beginStartup);
    tick();
    assert(!scene && ready == &proc.sceneReady && proc.update == loadStartupSave);
    tick();
    assert(!saves);
    *ready = 1;
    tick();
    tick();
    assert(saves == 1 && gameMode == 14 && !regions);
    gameSave.data.musicVolume = gameSave.data.effectsVolume = 19;
    activeSaveTask = nullptr;
    tick();
    assert(gameSave.data.musicVolume == 100 && gameSave.data.effectsVolume == 100 && regions == 1);
    tick();
    assert(proc.update == playOpening);
    checkOpening(0);
    checkOpening(1);
    checkOpening(4);
    assert(releases == 3);
    releaseMissionScene(currentStage);
    assert(releases == 4);
    setNextMode(3);
    assert(proc.nextMode == 3);

    changeMissionProcess(&proc, loadMission);
    currentStage = 2;
    stageLayout = 3;
    tick();
    assert(proc.phase == 10 && !soundStage);
    currentStage = 4;
    stageLayout = 1;
    secondLayout = 2;
    gameFlags = SplitScreen;
    resetMissionProcess(&proc);
    tick();
    assert(proc.phase == 1 && soundStage == 4);
    soundReady = 1;
    tick();
    tick();
    assert(lightResets == 1 && scene == 1 && proc.phase == 11);
    tick();
    assert(!loading);
    commonResourcesReady = 1;
    tick();
    assert(loading == &proc.loadingScreen && proc.phase == 12);
    *ready = 1;
    tick();
    assert(scene == 8 && !*ready && proc.phase == 13);
    *ready = 1;
    tick();
    tick();
    assert(!proc.loadProgress && proc.phase == 14);
    loaded = 1;
    tick();
    tick();
    assert(proc.loadProgress == 1 && !props);
    collisions = 1;
    tick();
    tick();
    assert(props == 1 && *loading == 1 && players == 2);
    assert(playerActors[0] == proc.player && playerActors[1] == proc.secondPlayer);
    tick();
    assert(!effects);
    *loading = -1;
    tick();
    tick();
    assert(effects == 1 && proc.phase == 18);
    onlineEnabled = cableConnected = stageStarted = peerReady = 1;
    tick();
    tick();
    assert(proc.phase == 19 && !sessionResets);
    signals = 3;
    tick();
    assert(!signals && !peerReady && sessionResets == 1 && proc.update == runMission);
    proc.update = loadMission;
    proc.phase = 18;
    onlineEnabled = 0;
    tick();
    assert(!proc.phase && proc.update == runMission && sessionResets == 1);
    proc.update = loadMission;
    proc.phase = 20;
    tick();
    assert(proc.phase == 20);
    music = MusicIdle;
    tick();
    assert(proc.update == updateTitle);
    checkTitle();
}
