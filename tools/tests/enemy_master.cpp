#include "audio.h"
#include "camera_control.h"
#include "enemy.h"
#include "enemy_playback.h"
#include "model_motion.h"
#include "projection.h"
#include "save.h"
#include "screen.h"
#include "view.h"
#include <cassert>

static Camera camera;
Camera *primaryCamera = &camera;
Matrix4 identity;
unsigned inputCodes;
static int shotCount, sounds, lastSound;
static float contactRange;

void refreshActorModel(ModelLighting *) {}
void registerPlayer(Actor *, int) {}
void applyRotationY(Matrix4 *, const Matrix4 *, float) { assert(false); }
void setProjection(const Matrix4 *) { assert(false); }
void transformVector(Vec4 *, const Vec4 *) { assert(false); }
void startCameraShot(int player, int id, int, const Vec4 *, const Vec4 *,
                     const float *, const float *, const Vec4 *)
{
    assert(!player && id == 23);
    ++shotCount;
}
int playEffect(unsigned short id, unsigned char channel)
{
    assert(!channel);
    lastSound = id;
    return ++sounds;
}
void setContactRanges(float player, float actor)
{
    assert(!actor);
    contactRange = player;
}
int setLight(int slot, const Vec4 *position, const Vec4 *color, float radius, int enabled, unsigned mode)
{
    assert(slot == 30 && position == &camera.eye && color == &enemyLightColor);
    assert(radius == 800 && enabled == 1 && mode == 1);
    return 1;
}

void checkEnemyMaster()
{
    EnemyMaster task = {};
    static Actor players[2];
    Actor enemy = {};
    playerActors[0] = &players[0];
    playerActors[1] = &players[1];
    players[1].playerIndex = 1;
    players[1].position.x = 300;
    enemy.playerIndex = 2;
    enemy.enemyTarget = &players[0];
    enemy.type = actorTypes[0];
    enemy.flags = ActorReady;
    enemy.health = enemy.maxHealth = 100;
    enemy.playerDistance[0] = 400;
    enemy.playerDistance[1] = 200;
    enemy.alertState = 8;
    stageActors = {};
    stageActors.count = 1;
    stageActors.actors[0] = &enemy;
    stageActors.voiceCooldowns[7] = 3;
    for (auto &time : stageActors.noiseTime)
        time = -1;
    nearestEnemyDistance[0] = nearestEnemyDistance[1] = 5000;
    gameFlags = SplitScreen;
    currentStage = 2;
    recordNoise(&enemy.position, 200);
    updateEnemyMaster(&task);
    assert(playerAlert[0] == 8 && playerAlert[1] == 1 && stageActors.alertLevel == 8);
    assert(nearestEnemyDistance[0] == 300 && nearestEnemyDistance[1] == 200);
    assert(stageActors.voiceCooldowns[7] == 2 && stageActors.noiseTime[0] == 4);
    currentStage = 24;
    updateEnemyMaster(&task);
    assert(playerAlert[0] == 8 && playerAlert[1] == 8);
    currentStage = 2;
    enemy.alertState = 4;
    enemy.enemyTarget = &players[1];
    updateEnemyMaster(&task);
    assert(playerAlert[0] == 1 && playerAlert[1] == 4);
    enemy.alertState = 2;
    updateEnemyMaster(&task);
    assert(playerAlert[0] == 2 && playerAlert[1] == 2 && !stageActors.voiceCooldowns[7]);
    enemy.enemyTarget = &enemy;
    enemy.alertState = 8;
    updateEnemyMaster(&task);
    assert(stageActors.alertLevel == 1 && !stageActors.noiseTime[0] && stageActors.noiseActive[0]);
    updateEnemyMaster(&task);
    assert(!stageActors.noiseActive[0] && stageActors.noiseTime[0] == -1 && !stageActors.noiseIndex);
    for (int i = 0; i < PlaybackFrames; ++i) {
        recordingFrame = i;
        playerAlert[1] = 1 << (i & 3);
        nearestEnemyDistance[1] = i + 0.5f;
        recordPlayerAlert();
    }
    for (int i = 0; i < PlaybackFrames; ++i) {
        viewPlaybackFrame = i;
        playPlayerAlert();
        assert(playerAlert[1] == (1 << (i & 3)) && nearestEnemyDistance[1] == i + 0.5f);
    }

    inputCodes = ToggleMode | ReviveActors;
    enemy.alertState = 16;
    enemy.health = 0;
    enemy.flags |= ActorDetached;
    registerFallenActor(&enemy);
    updateEnemyMaster(&task);
    assert(!inputCodes && enemyMode == 2 && enemy.health == 100 && !fallenCount);
    assert(!enemy.alertState && !(enemy.flags & ActorDetached) && enemy.action == 3);
    inputCodes = ToggleMode;
    updateEnemyMaster(&task);
    assert(!enemyMode && contactRange == 450);

    gameFlags = 0;
    players[0].stateFlags = 0x8000;
    players[0].lastAttacker = &enemy;
    enemy.lighting.modelId = 20;
    updateEnemyMaster(&task);
    assert(players[0].requests == 1 && lastSound == 3506 && sounds == 1);
    updateEnemyMaster(&task);
    assert(sounds == 1);
    for (int pal = 0; pal < 2; ++pal) {
        missionFlags = 2;
        gameFlags = pal ? Timing50Hz : 0;
        gameSave.data.difficulty = 1;
        players[0].requests = 0;
        enemy.flags = ActorReady;
        pendingDefeatSource = &enemy;
        stageActors.playerEventFlags = 0;
        updateEnemyMaster(&task);
        assert(!players[0].requests && !enemy.behaviorPhase && contactRange == 500);
        updateEnemyMaster(&task);
        assert(enemy.behaviorPhase == 1 && shotCount == pal + 1 && !enemy.behaviorTimer);
        enemy.flags |= AnimationEnded;
        for (int i = 0; i < (pal ? 75 : 90); ++i) {
            updateEnemyMaster(&task);
            assert(!players[0].requests && enemy.behaviorPhase == 2 && enemy.behaviorTimer == i + 1);
        }
        updateEnemyMaster(&task);
        assert(players[0].requests == 1 && enemy.behaviorPhase == 3 && !pendingDefeatSource);
    }
    stageActors = {};
    playerActors[0] = playerActors[1] = nullptr;
    defeatSource = nullptr;
    gameFlags = missionFlags = 0;
}
