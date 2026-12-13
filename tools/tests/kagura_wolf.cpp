#include "effect_render.h"
#include "model_motion.h"
#include "view.h"
#include "lens_flare.h"
#include "cut_actions.h"
#include "mission_event.h"
#include "paired_effect.h"
#include "screen.h"
#include <cassert>
#include <cmath>

extern int effectRoll;
extern int effectViewIndex;
void drawOverlayQuad(int, unsigned) { assert(false); }
void subtractOverlayQuad(int, unsigned) { assert(false); }

ApiMatrix *apiRotateX(ApiMatrix *out, float angle)
{
    apiIdentity(out);
    out->rows[1].y = out->rows[2].z = std::cos(angle);
    out->rows[1].z = std::sin(angle);
    out->rows[2].y = -out->rows[1].z;
    return out;
}

static void checkFlares()
{
    int savedView = effectViewIndex;
    Matrix4 savedSecond = secondViewMatrix;
    secondViewMatrix = identity;
    Vec4 angles = {};
    const unsigned lengths[] = {1, 13, 12, 3, 12, 12, 13, 13, 3, 12, 3};
    gameFlags = SplitScreen;
    for (int i = 0; i < 11; ++i) {
        resetEffectQueue();
        drawDirectionalEffect(i, 2, &angles, 0);
        for (int view = 0; view < 2; ++view) {
            assert(effectCount[view] == lengths[i]);
            const EffectWord *p = EFFECT_WORDS(view);
            assert(p[18].scalar == view * 30 && p[20].scalar == -500);
            if (i == 6 || i == 7) {
                assert(p[1].bits == EFFECT_ADDRESS(subtractOverlayQuad));
                assert(p[25].bits == 0xff1e1b1b);
                assert(p[3 * 46 + 1].bits == EFFECT_ADDRESS(drawOverlayQuad));
                assert(p[3 * 46 + 20].scalar == -340);
            } else {
                assert(p[1].bits == EFFECT_ADDRESS(drawOverlayQuad));
            }
        }
    }
    Vec4 source = {50, 0, 0, 1};
    resetEffectQueue();
    drawDirectionalEffect(9, 0.5f, &source, 1);
    // The second eye uses the same angle computed from the first eye.
    for (int view = 0; view < 2; ++view) {
        const EffectWord *p = EFFECT_WORDS(view);
        assert(std::fabs(p[18].scalar - (view * 30 + 500)) < 0.001f);
        assert(p[25].bits == 0x405c52a1);
        assert(p[26].scalar == 2056.0f / 4096 && p[32].scalar == 3064.0f / 4096);
    }
    secondViewMatrix = savedSecond;
    effectViewIndex = savedView;
    gameFlags = 0;
}

static void checkEndingFlares()
{
    unsigned savedFlags = missionFlags;
    int savedEvent = stageEventIndex, savedCut = eventCut, savedFrame = eventFrame;
    missionFlags = SceneRunning;
    for (int alternate = 0; alternate < 2; ++alternate) {
        stageEventIndex = 4;
        eventCut = alternate ? 11 : 12;
        if (alternate)
            createEnding00bLensFlare();
        else
            createEnding00aLensFlare();
        assert(taskCount == 3);
        for (int frame = 1; frame <= 20; ++frame) {
            for (int redraw = 0; redraw < 2; ++redraw) {
                resetEffectQueue();
                runTasks(redraw);
                assert(effectCount[0] == (frame < 4 || frame > 19 ? 12u : 0u));
            }
        }
        ++eventCut;
        resetEffectQueue();
        runTasks(0);
        runTasks(0);
        assert(taskCount == 2 && !effectCount[0]);
    }
    for (int alternate = 0; alternate < 2; ++alternate) {
        stageEventIndex = alternate ? 2 : 3;
        eventCut = eventFrame = 0;
        if (alternate)
            createEnding01bLensFlare();
        else
            createEnding01aLensFlare();
        for (int cut = 0; cut < 12; ++cut) {
            eventCut = cut;
            resetEffectQueue();
            runTasks(0);
            bool active = cut == 6 || (!alternate && (cut == 2 || cut == 3 || cut == 11));
            assert(effectCount[0] == (active ? (alternate ? 12u : 3u) : 0u));
        }
        eventCut = alternate ? 24 : 12;
        int start = alternate ? 100 : 250;
        for (eventFrame = start; eventFrame <= 351; ++eventFrame) {
            resetEffectQueue();
            runTasks(0);
            if (eventFrame == start) {
                assert(!effectCount[0]);
                continue;
            }
            assert(effectCount[0] == 12);
            unsigned alpha = EFFECT_WORDS(0)[25].bits >> 24;
            if (!alternate)
                assert(alpha == 96);
            else if (eventFrame <= 330)
                assert(alpha == 128);
            else if (eventFrame == 335)
                assert(alpha == 64);
            else if (eventFrame >= 340)
                assert(!alpha);
        }
        if (alternate)
            missionFlags |= WaitForSceneData;
        else
            ++stageEventIndex;
        resetEffectQueue();
        runTasks(0);
        runTasks(0);
        assert(taskCount == 2 && !effectCount[0]);
    }
    stageEventIndex = savedEvent;
    eventCut = savedCut;
    eventFrame = savedFrame;
    missionFlags = savedFlags;
}

static int sunRays, obstruction;
int traceSunRay(CollisionBody *body, const Vec4 *delta, CollisionResult *hit)
{
    assert(!hit->count);
    assert(body->position.x == (sunRays % 2 ? 30 : 0));
    assert(std::fabs(std::sqrt(delta->x * delta->x + delta->y * delta->y + delta->z * delta->z) - 700) < 0.001f);
    ++sunRays;
    hit->count = obstruction == 2;
    return obstruction != 0;
}

static void checkStage26Flare()
{
    unsigned savedFlags = missionFlags;
    gameFlags = SplitScreen;
    Vec4 firstTarget = primaryCamera->target, secondTarget = secondaryCamera->target;
    Vec4 forward = {0, 0, -500, 1};
    Vec4 angles = {0.3268928f, 2.565634f, 0, 1};
    rotateFlareVector(&primaryCamera->target, &forward, &angles);
    angles.y += 0.2f;
    rotateFlareVector(&secondaryCamera->target, &forward, &angles);
    secondaryCamera->target.x += 30;
    missionFlags = SceneRunning;
    createStage26Flare();
    assert(taskCount == 3);
    resetEffectQueue();
    runTasks(0);
    assert(!sunRays && !effectCount[0] && !effectCount[1]);
    missionFlags = 0;
    for (obstruction = 0; obstruction < 3; ++obstruction) {
        resetEffectQueue();
        runTasks(obstruction == 1);
        assert(sunRays == 2 * (obstruction + 1));
        assert(!effectCount[1]);
        if (obstruction == 2) {
            assert(!effectCount[0]);
        } else {
            assert(effectCount[0] == 22);
            const EffectWord *p = EFFECT_WORDS(0);
            const EffectWord *second = p + 46 * 11;
            assert(p[25].bits == 0x7f808040 && second[25].bits == 0x3f808040);
            assert(std::fabs(second[18].scalar - p[18].scalar - 30) < 0.001f);
        }
    }
    obstruction = 0;
    primaryCamera->target = firstTarget;
    secondaryCamera->target = secondTarget;
    resetEffectQueue();
    runTasks(0);
    assert(sunRays == 8 && !effectCount[0] && !effectCount[1]);
    stageSignals = EndStage;
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2 && sunRays == 8);
    stageSignals = gameFlags = 0;
    missionFlags = savedFlags;
}

void checkKaguraWolf()
{
    Camera *savedFirst = primaryCamera, *savedSecond = secondaryCamera;
    Camera first = {}, second = {};
    primaryCamera = &first;
    secondaryCamera = &second;
    first.eye = {0, 0, 0, 1};
    first.target = {0, 0, -1, 1};
    second.eye = {30, 0, 0, 1};
    second.target = {30, 0, -1, 1};
    checkFlares();
    checkEndingFlares();
    checkStage26Flare();
    JointScene scene = {};
    Actor victim = {};
    JointPose joints[34] = {};
    scene.actors[2] = &victim;
    scene.position = {10, 10, 800, 1};
    victim.lighting.joints = joints;
    joints[8].world.rows[3] = {20, 50, 800, 1};
    int savedRoll = effectRoll;
    effectRoll = -1;
    stageSignals = 0;
    scene.firstShot = 43;
    startPairedEffect(&scene, 0);
    assert(taskCount == 2);
    scene.firstShot = 41;
    for (int pal = 0; pal <= 1; ++pal) {
        int cutoff = pal ? 460 : 552;
        gameFlags = pal ? Timing50Hz : 0;
        stageActors.jointSceneActive = 1;
        startPairedEffect(&scene, 0);
        assert(taskCount == 3);
        auto *mist = static_cast<KaguraWolfEffect *>(taskHead->next);
        assert(mist->update == updateKaguraWolfEffect && mist->alternate == drawKaguraWolfEffect);
        assert(mist->life[0] == 1 && mist->life[55] == 90);
        for (int frame = 1; frame <= cutoff; ++frame) {
            resetEffectQueue();
            runTasks(0);
            assert(mist->frame == frame);
            const EffectWord *words = EFFECT_WORDS(0);
            assert(effectCount[0] == 1u + (frame < cutoff) + 15 * (frame > 180));
            if (frame > 180) {
                assert(mist->glowTime == frame - 180);
                assert(mist->glow.x == 20 && mist->glow.y == -250 && mist->glow.z == 800);
                const EffectWord *flare = words + EFFECT_OFFSETS(0)[effectCount[0] - 12];
                unsigned alpha = frame < 300 ? unsigned((frame - 180) * (1.0f / 120) * 128) : 128;
                assert(flare[25].bits == ((alpha << 24) | 0x5c52a1));
                assert(words[1].bits == EFFECT_ADDRESS(drawOverlayQuad));
                assert(words[3].bits == 6 && words[49].bits == 8 && words[95].bits == 8);
                assert((words[25].bits & 0xffffff) == 0x604080);
                assert((words[25].bits >> 24) == unsigned(mist->alpha / 4));
                assert(words[46 + 25].bits == 0x20404080 && words[92 + 25].bits == 0x20404080);
                if (frame == 227)
                    assert(mist->alpha == 94);
                if (frame == 258)
                    assert(mist->alpha == 34);
                words += 3 * 46;
            }
            assert(words[1].bits == EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
            assert(words[1366].bits == 56 && words[26].scalar == 64.5f / 256);
            if (frame == 1) {
                assert(!mist->life[0] && mist->position[0].z == 796 && words[25].bits == 0x101010);
                assert(words[25 + 55 * 24].bits == 0x02101010);
            }
            if (frame == 2)
                assert(mist->life[0] == 90 && mist->position[0].z == 800);
            if (frame < cutoff) {
                words += 1367;
                assert(words[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
                assert(words[3].bits == 2 && words[25].bits == 0x20404080);
            }
        }
        resetEffectQueue();
        runTasks(1);
        assert(mist->frame == cutoff && effectCount[0] == 16);
        stageActors.jointSceneActive = 0;
        resetEffectQueue();
        runTasks(1);
        runTasks(0);
        assert(taskCount == 2 && !effectCount[0]);
    }
    gameFlags = 0;
    effectRoll = savedRoll;
    primaryCamera = savedFirst;
    secondaryCamera = savedSecond;
}
