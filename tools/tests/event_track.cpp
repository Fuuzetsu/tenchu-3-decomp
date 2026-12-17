#include "actor_terrain.h"
#include "attachment.h"
#include "audio.h"
#include "cut_commands.h"
#include "enemy.h"
#include "event_props.h"
#include "model_channel.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage_props.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <vector>

int previousEventFrame;
unsigned missionFlags;
short currentStage;
unsigned short stageLayout;
unsigned char eventChannels[24], sceneFlags;
float eventOrigin[3] = {20, 30, 40};
float previousEventCamera[3] = {1, 2, 3};
CutCommand stageCutCommands[28];

static ModelChannel mouth;
static ActorAttachment attachment;
static EventProp props[4];
static EventPropLight light;
static int allocated, motion, animated, attached, placed, stageEffects, voice, weapon;
static unsigned char *motionData;
static bool deny;
static void normal(void *) {}
static void alternate(void *) {}
void drawAttachedProp(void *) {}
void drawLayeredProp(void *) {}
void drawActorProp(void *) {}
void drawEquippedProp(void *) {}
void updatePropLight(void *) {}
void resumeEventActor(void *) {}
void waitForMission(void *) {}

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    if (callback == updatePropLight) {
        assert(priority == 9400 && !strcmp(name, "BLHT") && size == sizeof(EventPropLight));
        light = {};
        return &light;
    }
    assert(!strcmp(name, "EvtO") && size == sizeof(EventProp));
    if (priority == 9390) {
        assert(callback == drawActorProp);
        ++placed;
    } else {
        assert(priority == 9400);
        if (deny)
            return nullptr;
        ++attached;
    }
    assert(allocated < 4);
    EventProp *prop = &props[allocated++];
    *prop = {};
    prop->update = callback;
    return prop;
}

void initMotionAtOffset(ModelLighting *, unsigned char *data, unsigned offset)
{
    assert(!offset);
    motionData = data;
    ++motion;
}
int advanceModelAnimation(ModelLighting *) { return ++animated; }
void playModelChannel(ModelLighting *, int channel, int, int blend)
{
    assert((channel == Eyes || channel == Mouth) && blend == 0);
}
int blendModelChannel(ModelLighting *, int channel, int, float duration)
{
    assert(channel == LeftHand || channel == RightHand);
    assert(duration == 1 || duration == 10);
    return 1;
}
int playOnChannel(unsigned short id, unsigned char channel)
{
    assert(channel && channel <= 15);
    return voice = id;
}
void setAttachmentVisibility(ModelLighting *, int visible, int alt) { assert(visible && !alt); }
float eventFloorHeight(Actor *actor, const Vec4 *position)
{
    assert(position == &actor->beforeEventPosition);
    return 17;
}
ActorAttachment *replaceAttachment(int id, int mode, ActorAttachment *)
{
    assert(mode == 5);
    weapon = id;
    return &attachment;
}
static void effect(Actor *, Vec4 *offset, unsigned short, int)
{
    assert(offset->w == 1);
    ++stageEffects;
}

static void exits()
{
    for (int mode = 0; mode < 4; ++mode) {
        for (int ending = 0; ending < 2; ++ending) {
            unsigned script[] = {0x40000000u | (unsigned)mode, 0x3f800000, 0, 0, 0x3f000000, 0x98000008};
            Actor actor = {};
            actor.enemyGroup = 1;
            actor.normalUpdate = normal;
            actor.normalAlternate = alternate;
            actor.beforeEventPosition.x = 90;
            actor.beforeEventRotation.y = 1;
            actor.eventScript = (unsigned char *)script;
            missionFlags = ending ? EndMissionAfterScene : SceneRunning;
            processActorTrack(&actor);
            assert(actor.nextCommand == 8);
            assert(!!(actor.eventFlags & ResumeStanding) == (mode == 2));
            assert(!!(actor.eventFlags & ResumeActor) == (mode != 1));
            assert(actor.lighting.position.x == (mode == 3 ? 90 : mode == 1 ? 1 : 21));
            assert(actor.lighting.position.y == (mode == 3 ? 17 : mode == 1 ? 0 : 30));
            assert(actor.lighting.rotation.y == (mode == 3 ? 1 : 0.5f));
            assert(actor.update == (!ending ? resumeEventActor : mode ? waitForMission : normal));
            assert(actor.alternate == (!ending ? resumeEventActor : mode ? waitForMission : alternate));
        }
    }
}

static void equipment()
{
    int ids[] = {17, 18, 0, 4, 0, 0, 6};
    for (int i = 0; i < 7; ++i) {
        Actor actor = {};
        unsigned script[] = {0x5b000020u + i, 0x98000001};
        actor.enemyGroup = 1;
        actor.bag.size = 1;
        actor.bag.slots[0].item = 32 + i;
        actor.eventScript = (unsigned char *)script;
        weapon = 0;
        processActorTrack(&actor);
        assert(weapon == ids[i] && actor.bag.size == !ids[i]);
        assert(actor.bag.equipped == (ids[i] ? ItemCodeBase + 32 + i : 0));
        assert(actor.attachment == (ids[i] ? &attachment : nullptr));
    }
}

static void cues()
{
    currentStage = 1;
    stageLayout = 0;
    Actor actor = {};
    actor.enemyGroup = 1;
    actor.lighting.channels[Mouth] = &mouth;
    unsigned track[] = {
        0x11000004, 0, 0, 0, 0, 0x54000007, 0x00050004, 0x00060002,
        0x17110000, 0x17120001, 0x19000000, 0x98000001,
        0x18000000, 0x45020000, 0, 0, 0, 0, 0x46000002,
        0x75000708, 0, 0, 0, 0, 0, 0, 0x42a00000, 0x76000000, 0x98000002,
        0x77000000, 0x79000010, 9, 1, 0, 0xffff0002, 0x7b000000, 0x98000003,
        0x7c000000, 0x17050001, 0x99000007
    };
    actor.eventScript = (unsigned char *)track;
    processActorTrack(&actor);
    assert(actor.lighting.position.x == 21 && actor.lighting.position.y == 32);
    assert(motionData == (unsigned char *)&track[4] && actor.lighting.motionFlags == 1);
    assert(actor.lighting.nearest[1] == 5 && actor.lighting.nearest[2] == 2);
    assert(actor.lighting.ambientIndex == 7);
    assert(actor.firstProp == props && actor.secondProp == props + 1);
    assert(props[0].state == PropActive && props[1].state == PropActive && props[1].joint == 18);
    previousEventFrame = 1;
    processActorTrack(&actor);
    assert(!actor.firstProp && !actor.secondProp && props[0].state == PropFinished);
    assert(props[2].placement.z == 3 && props[2].group == 17 && actor.propState[2] == PropActive);
    assert(actor.propLight == &light && light.index == 8 && light.joint == 7);
    assert(light.radius == 80 && light.state == PropActive && light.group == 2);
    previousEventFrame = 2;
    processActorTrack(&actor);
    assert(light.state == PropFinished && voice == 4010 && actor.mouthKey == 1);
    assert(actor.speechData[0] == 1 && actor.speechFlags == (SpeechActive | SwitchMouthKey));
    previousEventFrame = 3;
    deny = true;
    processActorTrack(&actor);
    assert(actor.relativeDelay == 7 && !actor.firstProp);
    assert(actor.nextCommand == 3);
    assert(!actor.speechFlags && (mouth.flags & ChannelReset));
}

// The host runs each actor independently. Model, sound, prop and stage
// effects record calls while the interpreter advances the original script.
static void discTracks()
{
    unsigned header[6], count = 0, schedules = 0, speech = 0;
    for (auto &callback : stageCutCommands)
        callback = effect;
    while (fread(header, sizeof(header), 1, stdin) == 1) {
        currentStage = (short)header[0];
        stageLayout = (unsigned short)header[1];
        assert(currentStage >= 0 && currentStage < 31 && stageLayout < 3);
        assert(header[3] > 0 && header[3] <= 15 && header[4] && header[5] <= 1024 * 1024);
        Actor actor = {};
        actor.actorCut = (short)header[2];
        actor.enemyGroup = (short)header[3];
        actor.lighting.channels[Mouth] = &mouth;
        std::vector<unsigned> data(header[5]);
        assert(fread(data.data(), 4, data.size(), stdin) == data.size());
        actor.eventScript = (unsigned char *)data.data();
        auto *end = (unsigned char *)(data.data() + data.size());
        allocated = 0;
        missionFlags = SceneRunning;
        while (actor.nextCommand < (int)header[4]) {
            previousEventFrame = actor.nextCommand;
            unsigned char *before = actor.eventScript;
            short *previousSpeech = actor.speechData;
            processActorTrack(&actor);
            assert(actor.eventScript > before && actor.eventScript <= end);
            assert(actor.nextCommand > previousEventFrame && actor.nextCommand <= (int)header[4]);
            assert(((unsigned *)actor.eventScript)[-1] == (0x98000000u | actor.nextCommand));
            if (actor.speechData != previousSpeech)
                ++speech;
            ++schedules;
        }
        assert(actor.eventScript == end || *(unsigned *)actor.eventScript == 0xffffffff);
        ++count;
    }
    assert(feof(stdin) && count == 56520 && schedules == 61840);
    assert(motion == 5739 && animated == 20 && stageEffects == 392);
    assert(attached == 681 && placed == 480 && speech == 1531);
}

int main(int argc, char **)
{
    if (argc > 1) {
        discTracks();
        return 0;
    }
    exits();
    equipment();
    cues();
}
