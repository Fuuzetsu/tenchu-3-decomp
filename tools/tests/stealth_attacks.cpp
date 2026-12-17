#include "model_draw.h"
#include "model_motion.h"

static int needleDraws, needleBounds, needleFrames, needleReleases;

void initLegacyItem(ModelLighting *model, const int *offset, unsigned variant, int file, signed char mode)
{
    assert(model == &needle.model && !offset && !variant && file == 6 && !mode);
}

void attachModel(ModelLighting *model, ModelLighting *parent, int joint, int mode)
{
    assert(model == &needle.model && parent == &player.lighting && joint == 5 && !mode);
    assert(model->position.x == 0 && model->position.y == 3 && model->position.z == -10);
}

void initBaseMotion(ModelLighting *model, unsigned offset)
{
    assert(model == &needle.model && !offset);
    assert(model->viewDetail[0] == 128 && model->viewDetail[1] == 128);
}

int advanceModelAnimation(ModelLighting *model)
{
    for (TrapHand &hand : hands.hands) {
        if (model == &hand.lighting) {
            ++handFrames;
            return 1;
        }
    }
    assert(model == &needle.model && needleDraws == needleFrames);
    return ++needleFrames;
}

void updateModelBounds(ModelLighting *model)
{
    assert(model == &needle.model && needleFrames == needleBounds + 1);
    ++needleBounds;
}

int drawModel(ModelLighting *model, int mode)
{
    assert(model == &needle.model && mode == 0x1002 && needleBounds == needleDraws + 1);
    return ++needleDraws;
}

void releaseLegacyModel(ModelLighting *model)
{
    assert(model == &needle.model);
    ++needleReleases;
}

static void needleLifetime(bool endStage)
{
    assert(needle.action == 40 && needle.actor == &player && needle.joint == 5 && !needle.phase);
    needleFrames = needleBounds = needleDraws = needleReleases = needlesDestroyed = 0;
    needle.update(&needle);
    assert(needle.phase == 2 && needle.alternate == updateStealthNeedle && needleDraws == 1);
    needle.alternate(&needle);
    assert(needleDraws == 2);
    if (endStage)
        stageSignals |= EndStage;
    else
        player.action = 3;
    needle.update(&needle);
    assert(needle.phase == 100 && !needle.alternate && needleDraws == 2);
    needle.update(&needle);
    assert(needle.phase == 101 && needleReleases == 1 && !needlesDestroyed);
    needle.update(&needle);
    assert(needlesDestroyed == 1);
    stageSignals = 0;
}

static void stealthAttacksTest()
{
    struct Approach {
        ActorAction action;
        int id, shot, animation, blend, release[3];
        float ayameTurn;
    };
    const Approach attacks[] = {
        {rearStealth, 38, 1, 87, 12, {140, 89, 236}, 153},
        {frontStealth, 40, 0, 85, 13, {100, 115, 165}, -36},
        {leftStealth, 42, 3, 89, 14, {80, 67, 231}, -60},
        {rightStealth, 44, 2, 91, 15, {163, 136, 229}, 57},
        {airStealth, 46, 4, 93, 16, {103, 120, 0}, 140}
    };
    auto saved = animations[0];
    animations[0] = {7, 3, 0};
    for (const auto &test : attacks) {
        for (int character : {Rikimaru, Ayame, Tesshu}) {
            if (!test.release[character])
                continue;
            lastEvent = 0;
            startStealthStep(test.action, character, test.id);
            assert(player.shotId == test.shot && player.landingBlend == test.blend);
            assert(player.animation == test.animation && player.events);
            int release = 0, rays = 0;
            for (auto *event = player.events; event->type != FrameEnd; ++event) {
                if (event->type == FrameUnpair)
                    release = event->frame;
                if (event->type == FrameXRay)
                    ++rays;
            }
            assert(release == test.release[character]);
            assert(rays == (character == Tesshu ? (test.id == 42 ? 3 : 1) : 0));
            if (test.action == airStealth) {
                assert(!lastEvent);
                player.stagePosition.y = 0;
                test.action(&player);
                assert(player.phase == 3 && !lastEvent);
                player.flags |= AnimationEnded;
                test.action(&player);
                assert(player.animation == 94 && player.phase == 4);
            }
            assert(lastEvent == player.events[0].type);
            if (character == Tesshu && test.id == 40) {
                assert(stealthBlends == 1);
                needleLifetime(true);
            }
            float turn = character == Ayame ? test.ayameTurn * pi / 180 : 0;
            float expected = wrapAngle(player.viewHeading + turn);
            player.flags |= AnimationEnded;
            test.action(&player);
            test.action(&player);
            assert(player.action == 3 && !player.partner);
            assert(std::fabs(wrapAngle(player.lighting.rotation.y - expected)) < 0.00001f);
        }
    }
    startStealthStep(frontStealth, Tesshu, 40);
    needleLifetime(false);
    rejectNeedle = true;
    assert(!createStealthNeedle(&player, 5));
    rejectNeedle = false;
    animations[0] = saved;
    missionStats[0].stealthKills = 0;
}

static void stealthDrops()
{
    startStealthStep(ayameAirStealth, Ayame);
    assert(player.animation == 94 && player.shotId == 4);
    player.lighting.frame = 108;
    first.stagePosition.y = 30;
    first.previousPosition.y = 17;
    ayameAirStealth(&player);
    assert(player.movement.y == 13 && player.partner == &first && player.phase == 2);
    player.lighting.frame = 109;
    player.pressedButtons = ButtonB;
    ayameAirStealth(&player);
    assert(!player.partner && player.phase == 3 && !(player.stateFlags & 0x200));
    player.flags |= AnimationEnded;
    ayameAirStealth(&player);
    ayameAirStealth(&player);
    assert(player.action == 3);
    assert(std::fabs(wrapAngle(player.lighting.rotation.y - player.viewHeading - 140 * pi / 180)) < 0.00001f);

    for (int character : {Rikimaru, Ayame, Tesshu}) {
        startStealthStep(acrossStepStealth, character, 48);
        assert(player.animation == 96 && player.shotId == 5);
        assert(player.unpairFrame == (character == Tesshu ? 214 : 162));
        assert(player.events[character == Tesshu ? 2 : 1].frame == player.unpairFrame);
        player.lighting.frame = player.unpairFrame - 1;
        first.lighting.position.y = 25;
        acrossStepStealth(&player);
        assert(player.lighting.position.y == 25);
        first.lighting.position.y = 60;
        ++player.lighting.frame;
        acrossStepStealth(&player);
        assert(player.lighting.position.y == 25);
        player.flags |= AnimationEnded;
        acrossStepStealth(&player);
        assert(player.phase == 3 && !player.partner && player.movement.y == 9);
        assert(player.speedDecay == (character == Tesshu ? 7.2f : 0.0f));
        player.flags |= ActorLanded;
        player.landingPosition.y = 57;
        acrossStepStealth(&player);
        assert(player.phase == 4 && player.lighting.position.y == 57);
        assert(player.animation == (character == Tesshu ? 106 : 70));
        player.flags |= AnimationEnded;
        acrossStepStealth(&player);
        assert(lastEvent == FrameEffect && player.action == 3 && !(player.flags & AnchorsSet));
    }

    for (int phase : {2, 3}) {
        startStealthStep(acrossStepStealth, Rikimaru, 48);
        if (phase == 2)
            player.pressedButtons = ButtonB;
        else {
            player.flags |= AnimationEnded;
            player.buttons = ButtonA;
        }
        acrossStepStealth(&player);
        assert(!player.phase && player.updateAction == finishSkippedStealth);
    }
    missionStats[0].stealthKills = 0;
}

static void stealthVictims()
{
    struct Reaction {
        ActorAction action;
        int motion, changes[3];
    };
    const Reaction reactions[] = {
        {frontStealthVictim, 86, {100, 115, 165}},
        {rearStealthVictim, 88, {140, 89, 236}},
        {leftStealthVictim, 90, {80, 67, 231}},
        {rightStealthVictim, 92, {163, 136, 229}},
        {airStealthVictim, 95, {103, 120, 0}},
        {acrossStepVictim, 97, {162, 145, 214}}
    };
    for (const auto &test : reactions) {
        for (int index = 0; index < 3; ++index) {
            reset();
            ActorAttachment weapon = {}, child = {};
            first.attachment = &weapon;
            weapon.children[1] = &child;
            weapon.lighting.highlighted = child.lighting.highlighted = 1;
            first.stealth.other = &player;
            player.category = index + 2;
            first.sharedAnimations = animations;
            test.action(&first);
            assert(first.animation == test.motion && first.phase == 1 && first.alertState == 16);
            assert(first.flags & SharedAnimation);
            assert(first.stateFlags == 0x80000 && first.targetDistance == 10000000);
            int changeFrame = 0, count = 0;
            for (auto *event = first.events; event->type != FrameEnd; ++event) {
                if (event->type == FrameChange) {
                    if (count)
                        assert(changeFrame == 162);
                    changeFrame = event->frame;
                    ++count;
                }
            }
            assert(changeFrame == test.changes[index]);
            assert(count == (index == Tesshu && test.motion == 97 ? 2 : int(changeFrame != 0)));
            first.flags |= AnimationEnded;
            first.stateFlags |= 0x200;
            test.action(&first);
            assert(first.phase == 1 && first.movement.y == 5 && weapon.lighting.highlighted);
            first.flags |= ActorLanded;
            lastEvent = 0;
            test.action(&first);
            assert(first.lighting.viewDetail[0] && first.lighting.viewDetail[1]);
            assert(first.action == 24 && !child.lighting.highlighted && !weapon.lighting.highlighted);
            assert(lastEvent == first.events[0].type);
        }
    }
}
