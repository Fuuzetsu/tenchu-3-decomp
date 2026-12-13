#include "effect_render.h"
#include "model_motion.h"
#include "paired_effect.h"
#include "screen.h"
#include <cassert>
#include <cmath>

extern int effectRoll;
static int glowDraws;
static float glowStrength;
void drawOverlayQuad(int, unsigned) { assert(false); }
void drawDirectionalEffect(int id, float strength, Vec4 *position, int fromCamera)
{
    assert(id == 9 && fromCamera == 1);
    assert(position->x == 20 && position->y == -250 && position->z == 800);
    glowStrength = strength;
    ++glowDraws;
}

void checkKaguraWolf()
{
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
        glowDraws = 0;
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
            assert(effectCount[0] == 1u + (frame < cutoff) + 3 * (frame > 180));
            if (frame > 180) {
                assert(mist->glowTime == frame - 180);
                assert(std::fabs(glowStrength - (frame < 300 ? (frame - 180) / 120.0f : 1.0f)) < 0.00001f);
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
        assert(glowDraws == cutoff - 180);
        resetEffectQueue();
        runTasks(1);
        assert(mist->frame == cutoff && effectCount[0] == 4);
        stageActors.jointSceneActive = 0;
        resetEffectQueue();
        runTasks(1);
        runTasks(0);
        assert(taskCount == 2 && !effectCount[0]);
    }
    gameFlags = 0;
    effectRoll = savedRoll;
}
