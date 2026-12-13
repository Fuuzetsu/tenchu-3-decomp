#include "actor_animation.h"
#include "actor_events.h"
#include "block_pool.h"
#include "effect_render.h"
#include "enemy.h"
#include "fire_breath.h"
#include "gero.h"
#include "item_manager.h"
#include "kumihimo.h"
#include "model_pool.h"
#include "results.h"
#include "save.h"
#include "screen.h"
#include "stealth.h"
#include "test_view.h"
#include "test_vectors.h"
#include <cassert>
#include <initializer_list>

Actor *playerActors[2];
MissionStats missionStats[2];
SaveBuffer gameSave;
float healthBeforeChange[2], healthAfterChange[2];
unsigned gameFlags, missionFlags, stageSignals, repeatButtons[2];
int jointPlayback;
short currentStage;
signed char autoRevive[2];
AnimationChange actorAnimationChanges[128];
ApiQuaternion::ApiQuaternion() {}
Model::Model() {}
Model::~Model() {}
ModelAttachment::ModelAttachment() {}
ModelAttachment::~ModelAttachment() {}
ModelAttachment activeCloth[2];
static Model models[2];
static Actor players[2], enemy;
static ActorAttachment weapons[2];
static ActorType type;
static ActorAction behaviors[7], actions[64];
static ActorAnimation animations[256];
static int gaugeAmount, gaugePlayer, displayCount, knockdowns;
static ActorFrameEvent *lastEvents;

float randomUnit() { return 0.0f; }
int onlineSessionActive() { return 0; }
int isSessionHost() { return 0; }
void addStealthGauge(short amount, short player)
{
    gaugeAmount = amount;
    gaugePlayer = player;
}
int blendModelAnimation(ModelLighting *, int, unsigned, int frames) { return frames; }
int playFrameEvents(Actor *, ActorFrameEvent *events)
{
    lastEvents = events;
    return 0;
}
void displayActorHealth(Actor *target, Actor *source, int extended, unsigned)
{
    assert(target == &enemy && source == players && extended);
    ++displayCount;
}
void enemyKnockdown(Actor *actor) { assert(actor == &enemy); ++knockdowns; }
void playerKnockdown(Actor *) { assert(false); }

void jointPosition(Vec4 *out, ModelLighting *model, int joint)
{
    assert(joint == 24 || joint == 7 || joint == 10);
    *out = model->position;
    out->x += joint;
}
ApiMatrix *apiIdentity(ApiMatrix *matrix)
{
    static_cast<Matrix4 &>(*matrix) = identity;
    return matrix;
}
void drawTrailStrip(int, unsigned) { assert(false); }

static bool near(float a, float b) { return absoluteValue(a-b) < 0.0001f; }

static void resetCombat()
{
    gameFlags = stageSignals = stageActors.alertLevel = 0;
    gameSave.data.difficulty = 1;
    type.behaviors = behaviors;
    type.actions = actions;
    enemy = {};
    enemy.type = &type;
    enemy.animations = enemy.sharedAnimations = animations;
    enemy.category = 5101;
    enemy.lighting.modelId = 29;
    enemy.health = 100;
    enemy.funds = 123;
    enemy.playerIndex = 2;
    for (int i = 0; i < 2; ++i) {
        Actor &player = players[i];
        playerActors[i] = &player;
        player = {};
        player.attachment = &weapons[i];
        weapons[i].id = 17;
        player.animations = player.sharedAnimations = animations;
        player.type = &type;
        player.lighting.instance = &models[i];
        player.maxHealth = player.health = 100;
        player.playerIndex = i;
        autoRevive[i] = playerStatus[i] = 0;
        missionStats[i] = {};
    }
    gaugeAmount = gaugePlayer = -1;
}

static void checkDamage()
{
    for (int difficulty : {0, 1, 2}) {
        resetCombat();
        gameSave.data.difficulty = difficulty;
        assert(!damageActor(&enemy, 10, nullptr));
        assert(near(enemy.health, 100 - 7 * (difficulty == 0 ? 1.3f : difficulty == 1 ? 1 : 0.8f)));
        assert(enemy.damageCategory == -1 && enemy.previousHealth == 100);
        Actor &player = players[1];
        player.lighting.instance->setCloth(1);
        player.lighting.renderFlags = 0x80000000;
        assert(!damageActor(&player, 10, nullptr));
        assert(near(player.health, 100 - 7 * (difficulty == 2 ? 1.3f : difficulty == 1 ? 1 : 0.8f)));
        assert(healthBeforeChange[1] == 100 && healthAfterChange[1] == player.health);
        assert(playerStatus[1] == 16 && !player.lighting.renderFlags && !player.lighting.instance->clothEnabled);
        autoRevive[1] = 1;
        player.effectFlags = 2;
        assert(!damageActor(&player, 1000, nullptr));
        assert(player.health == 100 && playerStatus[1] == 33);
        autoRevive[1] = 0;
        assert(damageActor(&player, 1000, nullptr) && !player.health);
    }
    for (int weapon : {17, 21, 4}) {
        resetCombat();
        weapons[1].id = weapon;
        healthAfterChange[1] = players[1].health = 20;
        assert(damageActor(&enemy, 1, &players[1]));
        assert(gaugePlayer == 1 && gaugeAmount == (weapon == 4 ? 3 : 2));
        assert(missionStats[1].stealthKills == 1 && enemy.funds == 123);
        assert(players[1].health == (weapon == 4 ? 58 : 20));
        assert(enemy.damageSource == &players[1] && enemy.lastAttacker == &players[1]);
        assert(damageActor(&enemy, 1, &players[1]) && !enemy.previousHealth);
        assert(missionStats[1].stealthKills == 1);
    }
    for (int category : {100, 999, 1000, 5101}) {
        resetCombat();
        enemy.category = category;
        enemy.health = 5;
        stageActors.alertLevel = 8;
        assert(damageActor(&enemy, 10, players));
        assert(gaugePlayer == -1 && !missionStats[0].stealthKills);
        assert(missionStats[0].innocentsKilled == (category < 1000));
        assert(missionStats[0].regularKills == (category >= 1000));
        assert(enemy.funds == (category < 1000 ? 123 : 0));
    }
    for (int id : {1, 5, 7, 55}) {
        resetCombat();
        WorldItem shot = {};
        shot.category = ItemCodeBase + id;
        shot.owner = players;
        assert(damageActor(&enemy, 1, &shot) == (id != 5));
        if (id == 5)
            assert(damageActor(&enemy, 1000, &shot));
        assert(gaugeAmount == (id == 5 ? 2 : 1) && gaugePlayer == 0);
    }
    resetCombat();
    enemy.combatFlags |= 2;
    assert(!damageActor(&enemy, 1000, players) && enemy.health == 100 && !(enemy.combatFlags & 2));
    assert(!damageActor(&enemy, 10, players, 0x20) && enemy.health == 93);
    enemy.category = 3000;
    assert(!damageActor(&enemy, 1000, players) && enemy.previousHealth == 93 && enemy.health == 93);
    resetCombat();
    AttackBody flame = {};
    flame.category = 13000;
    flame.owner = &players[1];
    stageActors.alertLevel = 8;
    assert(damageActor(&enemy, 1000, &flame));
    assert(missionStats[1].regularKills == 1 && !missionStats[0].regularKills);
}

static void runCords(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
}

static void checkCordPacket(int view, int points, int joint, float height)
{
    auto *words = EFFECT_WORDS(view);
    assert(effectCount[view] == 1 && words[0].bits == 23u + 6*points);
    assert(words[1].bits == EFFECT_ADDRESS(drawTrailStrip));
    assert(words[words[0].bits - 1].bits == (unsigned)points);
    for (int i = 0; i < points; ++i) {
        auto *v = words + 22 + 6*i;
        if (!i)
            assert(v[0].scalar == joint && v[1].scalar == -height);
        if (joint == 10)
            assert(v[1].scalar == 20*i - height);
        unsigned alpha = 255 - i*(128 / points);
        assert(v[3].bits == (alpha << 24 | 0xffffff));
        assert(v[4].scalar == (i%2 ? 49 : 73) / 256.0f && v[5].scalar == 123 / 256.0f);
    }
}

static void checkCordRelease()
{
    resetCombat();
    gameFlags = SplitScreen;
    Actor *actor = players;
    actor->action = 33;
    actor->lighting.position.y = 120;
    int before = taskCount;
    cordAttack(actor);
    assert(actor->animation == 197 && actor->phase == 1 && actor->cameraMode == 49);
    Kumihimo *cord = actor->cord;
    assert(cord && !cord->vertical && cord->points == 16);
    runCords();
    assert(cord->joint == 7 && cord->anchor.x == 24 && cord->anchor.z == -25);
    assert(cord->anchor.y == -680 && near(length(&cord->step), 20));
    assert(cord->step.y < 0 && cord->step.z < 0);
    actor->lighting.frame = 277;
    cordAttack(actor);
    assert(actor->phase == 1 && !cord->release && lastEvents == cordSounds);
    actor->lighting.frame = 278;
    cordAttack(actor);
    assert(actor->phase == 2 && cord->release);
    runCords(1);
    checkCordPacket(1, 16, 7, 120);
    for (int points = 15; points >= 2; --points) {
        runCords();
        for (int view = 0; view < 2; ++view)
            checkCordPacket(view, points, 7, 120);
    }
    runCords();
    assert(!(cord->taskFlags & TaskActive) && !effectCount[0]);
    runCords();
    assert(taskCount == before);
    actor->flags |= AnimationEnded;
    cordAttack(actor);
    assert(actor->action == 3 && !(actor->flags & AnchorsSet));
}

static void beginCordVictim()
{
    resetCombat();
    stageActors.alertLevel = 8;
    players[0].action = 33;
    enemy.lastAttacker = players;
    enemy.impact.source = players;
    enemy.lighting.position.y = -80;
    caughtByCord(&enemy);
    assert(enemy.phase == 1 && enemy.animation == 198 && enemy.viewHeight == -80);
    assert(enemy.cord && enemy.cord->vertical && enemy.cord->actor == &enemy);
    runCords();
    checkCordPacket(0, 16, 10, -80);
}

static void checkCordVictim()
{
    int before = taskCount;
    for (int hz : {60, 50}) {
        beginCordVictim();
        gameFlags = hz == 50 ? Timing50Hz : 0;
        if (hz == 50)
            enemy.health = 10;
        displayCount = knockdowns = 0;
        enemy.lighting.frame = 279;
        caughtByCord(&enemy);
        assert(enemy.phase == 1 && !displayCount && lastEvents == cordVictimEvents);
        enemy.lighting.frame = 280;
        caughtByCord(&enemy);
        assert(enemy.phase == 2 && displayCount == 1 && enemy.health == (hz == 50 ? 0 : 86));
        enemy.lighting.frame = 379;
        caughtByCord(&enemy);
        assert(!enemy.cord->release);
        enemy.lighting.frame = 380;
        caughtByCord(&enemy);
        assert(enemy.cord->release && enemy.phase == 3);
        for (int n = 1; n < 16; ++n) {
            runCords();
            assert(enemy.cord->timer == n);
            checkCordPacket(0, 16, 10, -80);
        }
        runCords();
        assert(!effectCount[0]);
        runCords();
        assert(taskCount == before);
        enemy.flags |= AnimationEnded;
        caughtByCord(&enemy);
        assert(enemy.phase == 4 && !enemy.releasePhase);
        caughtByCord(&enemy);
        assert(enemy.movement.y == 2 && near(enemy.dropSpeed, hz == 50 ? 2.24f : 2.2f));
        enemy.flags |= ActorLanded;
        enemy.landingPosition.y = 10;
        caughtByCord(&enemy);
        assert(enemy.phase == 5 && enemy.animation == 43 && enemy.lighting.position.y == -70);
        assert(enemy.stagePosition.y == 10 && !(enemy.flags & ActorLanded));
        assert(enemy.enemyDelay == (hz == 50 ? 16 : 20));
        caughtByCord(&enemy);
        if (hz == 50)
            assert(enemy.action == 24 && enemy.shotSubject == &enemy && !knockdowns);
        else
            assert(enemy.phase == 6 && knockdowns == 1);
    }

    beginCordVictim();
    players[0].action = 0;
    caughtByCord(&enemy);
    assert(enemy.phase == 10 && enemy.animation == 199 && enemy.cord->release);
    enemy.flags |= AnimationEnded | ActorLanded;
    caughtByCord(&enemy);
    assert(lastEvents == cordReleaseEvents && enemy.action == 3);
    runCords();
    runCords();
    assert(taskCount == before);

    beginCordVictim();
    stageSignals = EndStage;
    runCords();
    runCords();
    assert(taskCount == before);
    stageSignals = 0;
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    initView();
    checkDamage();
    checkCordRelease();
    checkCordVictim();
}
