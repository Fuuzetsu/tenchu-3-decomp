// Run the real allocator, scheduler, scoring, skill lookup and draw queue.
// Simulate input, audio, the camera, stand-in actor and platform transforms.
#include "skill_demo.h"
#include "xray.h"
#include "poem.h"
#include "effect_render.h"
#include "clear_event.h"
#include "player_camera.h"
#include "scene_actor.h"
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
SaveBuffer gameSave;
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
static Actor standIn;
static PlayerCamera camera;
static Camera perspective;
Camera *primaryCamera = &perspective;
PlayerCamera *playerCameras[2] = {&camera};
static ClearEvent stageClear;
static int environment, collisionOff, flashAlpha;
static bool animationComplete;
static int heard[4000], stopped[4000];
unsigned pressedButtons[2];
int forceControllerCheck;

int playEffect(unsigned short id, unsigned char source)
{
    assert(id < 4000 && !source);
    if (id == 43)
        ++notes;
    return ++heard[id];
}

int stopEffect(unsigned short id)
{
    assert(id < 4000);
    return ++stopped[id];
}

void setEnvironment(int stage) { environment = stage; }
Actor *createScenePlayer(short index, const Vec4 *position)
{
    assert(!index && position->y == player.stagePosition.y - 100000.0f);
    standIn = {};
    standIn.lighting.position = *position;
    ++demos;
    return &standIn;
}
int activateScenePlayer(Actor *actor) { return actor == &standIn; }
int scenePlayerFinished(Actor *) { return animationComplete; }
void removeScenePlayer(Actor *actor) { assert(actor == &standIn); }
void disableShotCollision(int index) { assert(!index); ++collisionOff; }
void startCameraShot(int index, int id, int, const Vec4 *first, const Vec4 *second,
                     const float *heading, const float *other, const Vec4 *last)
{
    assert(!index && id == 9 && first == &standIn.lighting.position);
    assert(second == first && last == first && heading == &standIn.lighting.rotation.y && other == heading);
}
void updatePlayerCamera(int index, Vec4 *subject, float, int)
{
    assert(!index && subject == &standIn.lighting.position);
}

void prepareSprite(SpritePacket *, int corners) { assert(corners == 4); }

// Exercise command generation with the stand-in centered in an unclipped view.
ApiMatrix::ApiMatrix() {}
ApiVector3::ApiVector3() {}
ApiVector3 *apiNormalize3(ApiVector3 *out, const ApiVector3 *in)
{
    assert(!in->x && !in->y && in->z == 1);
    return out;
}
ApiVector4 &ApiVector4::operator/=(float d)
{
    assert(d == 4);
    x /= d;
    y /= d;
    z /= d;
    w /= d;
    return *this;
}
ApiVector4::ApiVector4(float x, float y, float z, float w)
{
    *static_cast<Vec4 *>(this) = {x, y, z, w};
}
ApiMatrix *apiIdentity(ApiMatrix *out)
{
    *static_cast<Matrix4 *>(out) = {};
    for (int i = 0; i < 4; ++i)
        out->elements[i][i] = 1;
    return out;
}
ApiMatrix *apiInverse(ApiMatrix *out, float *, const ApiMatrix *in)
{
    assert(in->rows[3].x == 0 && in->rows[3].z == 0);
    apiIdentity(out);
    out->rows[3].y = -in->rows[3].y;
    return out;
}
ApiVector4 *apiTransform4(ApiVector4 *out, const ApiVector4 *in, const Matrix4 *m)
{
    out->x = in->x * m->rows[0].x + m->rows[3].x;
    out->y = in->y * m->rows[1].y + m->rows[3].y;
    out->z = in->z * m->rows[2].z + m->rows[3].z;
    out->w = 1.0f;
    return out;
}
int SetRenderState(RenderState, unsigned) { return 0; }
int SetStageState(unsigned, StageState, unsigned) { return 0; }
int SetTransform(TransformSlot, const Matrix4 *) { return 0; }
int SetVertexShader(unsigned) { return 0; }
int SetTexture(unsigned, Texture *) { return 0; }
int DrawPrimitiveUP(unsigned, unsigned, const void *, unsigned) { return 0; }
void bindScreenCapture() {}

float randomUnit() { return 0.5f; }
static bool spawnSmoke;
int randomBelow(int limit)
{
    if (!limit || (spawnSmoke && limit == 30))
        return 0;
    return limit - 1;
}

static int rings, panels, discs, smoke, lightPasses, symbolPasses, batches;
static unsigned batchWords;
static void checkEffects()
{
    rings = panels = discs = smoke = lightPasses = 0;
    symbolPasses = batches = 0;
    unsigned next = 0;
    for (unsigned i = 0; i < effectCount[0]; ++i) {
        assert(effectOffsets[i] == next);
        const EffectWord *command = &effectWords[next];
        next += command[0].bits;
        assert(next <= effectWordCount[0] && command[0].bits >= 3);
        unsigned draw = command[1].bits;
        if (draw == EFFECT_ADDRESS((drawTextureMesh<TriangleStrip, BlendOne>))) {
            assert(command[0].bits == 419 && command[418].bits == 66);
            assert(command[3].bits == 2 && command[5].bits == 24);
            assert(command[23].scalar == 0 && command[29].scalar > 0);
            assert((command[25].bits >> 24) == 100 && !(command[31].bits >> 24));
            ++rings;
        } else if (draw == EFFECT_ADDRESS((drawSolidFace<TriangleStrip, BlendOne>))) {
            assert(command[0].bits == 37 && command[3].bits == WorldColorFormat);
            assert(command[30].scalar == -40);
            ++panels;
        } else if (draw == EFFECT_ADDRESS(drawTextureQuad<BlendOne>)) {
            assert(command[0].bits == 46);
            if (command[3].bits == 6)
                ++smoke;
            else if (command[25].bits == 0xa0706860) {
                assert(command[22].scalar <= -50 && command[22].scalar >= -162);
                ++discs;
            } else {
                assert(command[3].bits == (symbolPasses % 9 == 8 ? 2 : 9));
                ++symbolPasses;
            }
        } else if (draw == EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>) ||
                   draw == EFFECT_ADDRESS(drawTextureQuads<BlendOne>)) {
            assert(command[3].bits == 6 && command[command[0].bits - 1].bits == 150);
            // A skipped quad shortens the payload, but never the trailer.
            assert(command[0].bits == 23 || command[0].bits == 23 + 150 * 24);
            batchWords = command[0].bits;
            ++batches;
        } else if (draw == EFFECT_ADDRESS(drawOrthoColor<BlendOne>)) {
            flashAlpha = command[25].bits >> 24;
        } else if (draw == EFFECT_ADDRESS(drawOrthoTexture<BlendOne>) ||
                   draw == EFFECT_ADDRESS(drawOrthoTexture<InverseSourceAlpha>)) {
            assert(command[3].bits == 2 || command[3].bits == 9);
            ++lightPasses;
        }
    }
    assert(next == effectWordCount[0] && !effectCount[1]);
}

static void tick()
{
    drawQueue.count = 0;
    drawQueue.first = nullptr;
    resetEffectQueue();
    runTasks(0);
    checkEffects();
    int linked = 0;
    for (DrawCommand *cmd = drawQueue.first; cmd; cmd = cmd->next) {
        assert(++linked <= drawQueue.count);
        if (cmd->next)
            assert(cmd->textured[0].z <= cmd->next->textured[0].z);
    }
    assert(linked == drawQueue.count);
}

static void checkDemo(bool pal)
{
    const int transition = pal ? 665 : 795;
    const int duration = pal ? 1004 : 1195;
    const int voice = pal ? 3174 : 3877;
    bool skip = !pal;
    assert(gameMode == InCutscene && timerFlags == 1 && eventBlockers == 1);
    assert(!stageClear.enabled && !skillDisplay);
    camera.mode = 1;
    animationComplete = false;
    collisionOff = 0;
    tick();
    assert(demos == 1 && gameplaySuspended() && environment == 201);
    tick();
    assert(!skillDisplay && standIn.group == 128);
    spawnSmoke = false;
    standIn.flags = ActorReady;
    tick();
    assert(skillDisplay && skillDisplay->frame == duration && (demoFlags & 1));
    assert(discs == 1 && rings == 2 && panels == 22 && !smoke && !lightPasses);
    assert(symbolPasses == 18 && !batches);
    spawnSmoke = true;
    SkillDisplay *firstDisplay = skillDisplay;
    createSkillDisplay(nullptr, nullptr);
    assert(skillDisplay == firstDisplay);
    if (skip) {
        pressedButtons[0] = Start;
        tick();
        pressedButtons[0] = 0;
        assert(stopped[3172] && stopped[3173] && stopped[voice]);
    } else {
        for (int i = duration; i > transition; --i) {
            tick();
            assert(discs == 1 && rings == 2 && panels == 22);
            if (i == duration)
                assert(smoke == 17);
            int elapsed = duration - i + 1;
            assert(lightPasses == (elapsed > 112 && elapsed <= 265 ? 2 : 0));
            assert(skillDisplay->frame == i - 1 && !skillDisplay->reveal);
        }
        assert(heard[3172] == 1 && heard[3173] == 1 && heard[voice] == 1);
        spawnSmoke = false;
        animationComplete = true;
        tick();
    }
    assert(!rings && !panels && !discs && !smoke && !lightPasses);
    assert(!symbolPasses && batches == 2);
    assert(batchWords == (skip ? 23 : 3623));
    assert(forceControllerCheck && skillDisplay->reveal && flashAlpha == 255);
    for (int i = 0; i < 30; ++i) {
        tick();
        assert(skillDisplay->frame == transition && !(activeSkills[0] & currentSkill(0)));
        assert(drawQueue.count == 1 && drawQueue.commands[0].texture == 28);
    }
    assert(collisionOff >= 30);
    pressedButtons[0] = Start;
    tick();
    pressedButtons[0] = 0;
    assert(!batches);
    assert(!gameplaySuspended() && !timerFlags && !eventBlockers && !demoFlags);
    assert(camera.mode == -1 && !forceControllerCheck && stageClear.enabled);
    assert(environment == currentStage && gameMode == InMission);
    for (int i = 14; i >= 0; --i) {
        assert(skillDisplay->frame == i && !(activeSkills[0] & currentSkill(0)));
        tick();
    }
    assert(!skillDisplay && (activeSkills[0] & currentSkill(0)));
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
    assert(!actorPauses() && !suspendActors);
    assert(notes == (symbols ? symbols : 1) && shakes == notes);
    if (total == MaxStealthGauge && !(activeSkills[0] & currentSkill(0)))
        checkDemo(pal);
    else
        assert(!demos && !timerFlags && !eventBlockers);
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

static void checkXRay()
{
    gameFlags = SplitScreen;
    timerFlags = 8;
    assert(!createXRay(0) && !gameplaySuspended() && timerFlags == 8);
    gameFlags = 0;
    const int durations[] = {60, 20, 20, 30, 30, 30, 30};
    const int counts[] = {9, 8, 8, 3, 9, 6, 8};
    for (int type = 0; type < 7; ++type) {
        XRay *effect = (XRay *)createXRay(type);
        assert(effect && effect->group == 3 && effect->priority == 23000);
        assert(effect->life == durations[type]);
        for (int life = durations[type] - 1; life >= 0; --life) {
            tick();
            assert(gameplaySuspended() && timerFlags == 9 && effect->life == life);
            assert(drawQueue.count == counts[type]);
            const DrawCommand *batch = drawQueue.commands;
            assert(batch[0].type == SolidQuad && batch[0].solid[3].x == 640 && batch[0].solid[3].y == 480);
            const int background = type == 1 ? 2 : 1;
            const TextureVertex *v = batch[background].textured;
            assert(batch[background].texture == 16);
            assert(v[0].u * 256 == (xrayU[type] >> 4) + (type == 4 && life < 15 ? 64 : 0));
            assert(v[0].v * 256 == (xrayV[type] >> 4) + (type == 5 && life < 15 ? 64 : 0));
            if (type == 1)
                assert(batch[1].textured[0].v * 256 == 156);
            if (type == 4)
                assert(batch[3].textured[1].u < batch[3].textured[0].u);
            if (type != 3) {
                const DrawCommand *border = &batch[counts[type] - 4];
                for (int i = 0; i < 4; ++i)
                    assert(border[i].type == SolidQuad && border[i].solid[0].color == 0x80000000);
                assert(border[0].solid[0].x == 0 && border[1].solid[1].x == 640);
                assert(border[2].solid[0].y == 16 && border[3].solid[3].y == 464);
            }
            if (!type && life == 49)
                assert(effect->moving.scale == 1.06f);
        }
        if (type == 4) {
            assert(absoluteValue(effect->moving.x - 133) < 0.001f && absoluteValue(effect->moving.y + 56) < 0.001f);
            assert(absoluteValue(effect->second.x + 119) < 0.001f && absoluteValue(effect->second.y - 56) < 0.001f);
        }
        tick();
        assert(!gameplaySuspended() && timerFlags == 8 && !drawQueue.count);
        tick();
        assert(taskCount == 2);
    }
    for (int skip = 0; skip != 2; ++skip) {
        createXRay(4);
        tick();
        if (skip)
            releasedButtons[0] = ButtonB;
        else
            stageSignals = EndStage;
        tick();
        assert(!gameplaySuspended() && timerFlags == 8 && !drawQueue.count);
        stageSignals = releasedButtons[0] = 0;
        tick();
        assert(taskCount == 2);
    }
    timerFlags = 0;
}

static void checkPoem()
{
    Poem *poem = (Poem *)createPoem();
    assert(poem && poem->priority == 23000 && poem->group == 17 && poem->alternate == drawPoem);
    for (int frame = 1; frame <= 320; ++frame) {
        tick();
        assert(poem->frame == frame && poem->stop == (frame == 320));
        int strips = (frame > 20 && frame < 140) ? 5 : 0;
        assert(drawQueue.count == strips + (frame >= 44));
        for (int i = 0; i < drawQueue.count; ++i) {
            const DrawCommand &cmd = drawQueue.commands[i];
            assert(cmd.texture == 252 && cmd.type == Strip && cmd.vertexCount == 4);
            const TextureVertex *v = cmd.textured;
            assert(v[0].y == 45 && v[2].y == poem->bottom);
            assert(v[0].v == 0 && v[2].v == 1);
            if (i < strips) {
                assert(v[0].x == poem->edge[i] && v[1].x == poem->edge[i + 1]);
                assert(v[0].x <= v[1].x && v[0].u == (v[0].x - 319) / 256);
                assert((v[0].color >> 24) == unsigned(i * 128 / 5));
                assert((v[3].color >> 24) == unsigned((i + 1) * 128 / 5));
            } else {
                int columns = frame < 140 ? (frame - 20) / 24 : 5;
                assert(absoluteValue(v[0].u - (1 - columns * 0.2f)) < 0.00001f);
                assert(v[1].x == 575 && v[1].u == 1);
                if (frame < 250) {
                    assert(absoluteValue(v[0].x - (575 - columns * 51.2f)) < 0.0001f);
                    assert(v[2].y == 301);
                } else {
                    assert(v[0].x < 319 && v[2].y > 301);
                }
                float alpha = frame <= 200 ? 255 : (320 - frame) * 2.125f;
                assert(poem->alpha == alpha && (v[0].color >> 24) == unsigned(alpha / 2));
            }
        }
        if (frame == 63) {
            drawQueue.first = nullptr;
            drawQueue.count = 0;
            poem->alternate(poem);
            assert(drawQueue.count == 6 && poem->frame == frame);
        }
    }
    tick();
    assert(!drawQueue.count);
    tick();
    assert(taskCount == 2);
    createPoem();
    stageSignals = EndStage;
    tick();
    stageSignals = 0;
    tick();
    assert(taskCount == 2 && !drawQueue.count);
}

unsigned short stageLayout;

static void checkDisplay()
{
    for (currentStage = 0; currentStage <= 30; ++currentStage) {
        bool visible = currentStage != 17 && (currentStage < 10 || currentStage > 15) &&
                       (currentStage < 20 || currentStage > 27);
        stageLayout = 2;
        assert(!createStealthGauge(0));
        stageLayout = 0;
        gameFlags = SplitScreen;
        assert(!createStealthGauge(0));
        gameFlags = 0;
        auto *gauge = createStealthGauge(0);
        assert(bool(gauge) == visible);
        if (gauge) {
            stageSignals = EndStage;
            tick();
            tick();
            stageSignals = 0;
        }
        assert(taskCount == 2);
    }
    currentStage = 3;
    auto *gauge = createStealthGauge(1);
    assert(gauge && gauge->group == 3 && gauge->player == 1);
    for (int score = 0; score <= MaxStealthGauge; ++score) {
        missionStats[1].displayedGauge = score;
        for (int phase = 119; phase >= 0; --phase) {
            tick();
            assert(gauge->pulse == phase && drawQueue.count == 18);
            for (int i = 0; i < 9; ++i) {
                auto &back = drawQueue.commands[i];
                auto &fill = drawQueue.commands[i + 9];
                bool full = i < score / 4;
                bool partial = i == score / 4 && score % 4;
                int crop = partial ? 4 - score % 4 : 0;
                unsigned pulse = (phase < 60 ? phase : 120 - phase) * 2;
                unsigned alpha = full ? 40 + pulse : 32;
                assert(back.texture == 8 && fill.texture == 8);
                assert(back.blend == Translucent && fill.blend == Translucent);
                assert(back.shade == Flat && fill.shade == Gouraud);
                assert(back.textured[0].color == ((alpha << 24) | 0x4040c0));
                for (int corner = 0; corner < 4; ++corner) {
                    auto &v = fill.textured[corner];
                    int row = i == 8 ? 96 : 32;
                    assert(v.x == 24 + 20 * i + 24 * (corner % 2));
                    assert(v.y == (corner < 2 ? 352 + crop * 6 : 376));
                    assert(v.u * 256 == i % 8 * 32 + (corner % 2) * 31);
                    assert(v.v * 256 == row + (corner < 2 ? crop * 8 : 31));
                    int gleam = corner == 0 ? 57 : corner == 3 ? 61 : 59;
                    unsigned rgba = full ? 0x60808080 : partial ? 0x30606060 : 0;
                    if (full && (phase == gleam || phase == gleam + 1))
                        rgba = 0xffffff80;
                    assert(v.color == rgba);
                }
            }
        }
    }
    screenFadeAlpha = 128;
    tick();
    assert(!drawQueue.count);
    screenFadeAlpha = 0;
    missionFlags = 1;
    tick();
    assert(!drawQueue.count);
    missionFlags = 0;
    setGameplaySuspension(1);
    tick();
    assert(!drawQueue.count);
    setGameplaySuspension(0);
    drawQueue.count = 0;
    drawQueue.first = nullptr;
    auto pulse = gauge->pulse;
    runTasks(1);
    assert(gauge->pulse == pulse && drawQueue.count == 18);
    stageSignals = EndStage;
    tick();
    tick();
    stageSignals = 0;
    missionStats[1].displayedGauge = 0;
    assert(taskCount == 2);
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    perspective.target.z = 1;
    ApiMatrix view;
    apiIdentity(&view);
    firstViewMatrix = view;
    firstViewMatrix.rows[3].y = -100000;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    firstProjection.rows[3].z = 0.5f;
    viewports[0].scaleY = 0.5f;
    gameSave.data.controls[0][1] = 1;
    currentStage = 3;
    clearEvent = &stageClear;
    enableClearEvent();
    checkDisplay();
    checkXRay();
    checkPoem();
    checkAward(false, 0, 2, 2, 0);
    checkAward(false, 3, 1, 4, 1);
    checkAward(true, 3, 6, 9, 2);
    checkAward(true, 32, 6, 36, 1);
    assert(activeSkills[0] == OpeningCombo);
    missionStats[0].character = Ayame;
    checkAward(false, 32, 6, 36, 1);
    assert(activeSkills[0] == (OpeningCombo | Block));
    assert(heard[39] == 2);
    missionStats[0].character = Rikimaru;
    checkAward(false, 32, 6, 36, 1);
    checkLoss();
    currentStage = 28;
    assert(!startSkillDemo(0));
    currentStage = 29;
    short remaining = 1195;
    stageSignals = EndStage;
    createSkillDisplay(&player.stagePosition, &remaining);
    tick();
    assert(!skillDisplay && (activeSkills[0] & WallCamouflage));
    tick();
    stageSignals = 0;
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
