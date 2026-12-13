#include "effect_render.h"
#include "cut_actions.h"
#include "mission_event.h"
#include "screen_capture.h"
#include "stage_resources.h"
#include "screen.h"
#include "stage.h"
#include "view.h"
#include <cassert>

void setTestPositionActive(bool value);
extern int effectRoll;
extern float roll;

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
}

static void stop()
{
    stageSignals = EndStage;
    tick();
    tick();
    stageSignals = 0;
    assert(taskCount == 2);
}

static const EffectWord *packet(unsigned i)
{
    assert(i < effectCount[0]);
    return EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[i];
}

template <> void drawCaptureMesh<TriangleFan, InverseSourceAlpha>(int, unsigned) { assert(false); }

static int sounds;
void playPositionSound(unsigned short sound, const Vec4 *position)
{
    assert(sound == 3878 && position == &stagePortal->position);
    ++sounds;
}

static Vec4 origin = {0, 0, 500, 1};

static void checkRings()
{
    currentStage = 17;
    missionFlags = 0;
    portalSoundDelay = 0;
    auto *portal = createPortal(&origin, 0);
    assert(portal && portal == createPortal(&origin, 1) && taskCount == 4);
    assert(portal->light->axis.x == 100 && portal->light->spin == 0.03f);
    assert(portal->corners[0].y == -140 && portal->corners[3].y == 140);
    playerActors[0]->stagePosition = {2901, 0, -7501, 1};
    tick();
    assert(sounds == 1 && portalSoundDelay == 10);
    assert(portal->light->color == 0x060073c3 && portal->rings[0].scale[6] > 1);
    assert(effectCount[0] == 170 && !effectCount[1]);
    for (int set = 0; set < 3; ++set) {
        for (int triangle = 0; triangle < 54; ++triangle) {
            auto p = packet(set * 54 + triangle);
            if (triangle < 36) {
                assert(p[1].bits == EFFECT_ADDRESS((drawTextureMesh<TriangleFan, BlendOne>)));
                assert(p[3].bits == 2 && p[40].bits == 3);
                assert((p[25].bits & 0xffffff) == 0xc37300);
                assert(p[26].scalar == (triangle < 18 ? 176.0f : 240.0f) / 256);
            } else {
                assert(p[1].bits == EFFECT_ADDRESS((drawCaptureMesh<TriangleFan, InverseSourceAlpha>)));
                assert(p[39].bits == 3 && (p[24].bits & 0xffffff) == 0xffffff);
            }
        }
    }
    assert(packet(162)[25].bits == 0xd0301400);
    assert(packet(162)[22 + 17 * 24].bits == 17 && packet(166)[22 + 18 * 24].bits == 18);
    assert(packet(166)[25].bits == 0x02c37300);
    captureWidth = captureHeight = 16;
    effectRoll = 0;
    tick(1);
    assert(packet(36)[25].scalar == 0 && packet(36)[26].scalar == 0);
    effectRoll = 19;
    tick(1);
    assert(packet(36)[26].scalar == 16 && portalSoundDelay == 10);
    effectRoll = -1;
    portal->visible = 0;
    tick();
    assert(!portal->light->color && !effectCount[0] && portalSoundDelay == 9);
    assert(portal->trails.timer[0] == 8 && portal->trails.width[0][0] == 0.2f);
    assert(portal->trails.width[0][1] == 1 && portal->trails.width[0][17] == 0.2f);
    for (int i = 0; i < 9; ++i)
        tick();
    assert(!portalSoundDelay && !portal->trails.phase[0]);
    playerActors[0]->stagePosition.x = 2900;
    tick();
    assert(sounds == 1 && portal->trails.phase[0] == 1);
    stop();
    assert(!stagePortal);
}

static void checkCues()
{
    currentStage = 26;
    missionFlags = SceneRunning;
    eventCut = 3;
    auto *portal = createPortal(&origin, 1.5707964f);
    portal->visible = 0;
    Vec4 target = {100, 0, 800, 1};
    auto *beam = static_cast<PortalBeam *>(createPortalTrail(&origin, &target, eventCut));
    assert(beam->light->axis.z == -500);
    tick();
    assert(beam->light->axis.x == 1 && beam->light->axis.z == 3);
    for (int mode = 0; mode < 3; ++mode) {
        auto *cue = static_cast<PortalColorTask *>(changePortalColor(mode));
        int length = mode == 2 ? 60 : 40;
        for (int i = 0; i <= length; ++i)
            updatePortalColor(cue);
        assert(cue->frame == length);
        assert(portal->color == (mode == 0 ? 0xa087f3u : mode == 1 ? 0x3753u : 0x781917u));
        portal->color = 0;
        updatePortalColor(cue);
        assert(portal->color == (mode == 0 ? 0xa087f3u : 0));
        ++eventCut;
        tick();
    }
    releasePortalEffect();
    tick();
    assert(portal->radius == 19.5f);
    ++eventCut;
    tick();
    assert(!portal->radius);
    missionFlags = 0;
    tick();
    assert(!stagePortal);
    stop();
}

void checkPortal()
{
    static Actor player;
    auto *savedPlayer = playerActors[0];
    auto *savedCamera = primaryCamera;
    auto stage = currentStage;
    auto cut = eventCut;
    auto flags = missionFlags;
    auto delay = portalSoundDelay;
    auto width = captureWidth, height = captureHeight;
    auto view = firstViewMatrix, projection = firstProjection;
    auto unit = roll;
    auto random = effectRoll;
    auto active = positionIsActive(&origin);
    Camera camera = {};
    primaryCamera = &camera;
    playerActors[0] = &player;
    firstViewMatrix = firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    roll = 0.5f;
    effectRoll = -1;
    setTestPositionActive(false);
    checkRings();
    checkCues();
    setTestPositionActive(active);
    primaryCamera = savedCamera;
    playerActors[0] = savedPlayer;
    currentStage = stage;
    eventCut = cut;
    missionFlags = flags;
    portalSoundDelay = delay;
    captureWidth = width;
    captureHeight = height;
    firstViewMatrix = view;
    firstProjection = projection;
    roll = unit;
    effectRoll = random;
}
