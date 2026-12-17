#include "audio.h"
#include "camera_control.h"
#include "enemy.h"
#include "mission_event.h"
#include "model_channel.h"
#include "model_draw.h"
#include "pause.h"
#include "player_frame.h"
#include "screen.h"
#include "stage_control.h"
#include "view.h"
#include <cassert>
#include <cmath>
#include <initializer_list>

unsigned gameFlags, missionFlags;
short eventCut, eventCutCount;
unsigned char *eventScene;
int previousEventFrame, enemyShutdown;
float eventOrigin[3] = {10, 20, 30}, eventCamera[3] = {2, 3, 4};
static Camera camera;
Camera *primaryCamera = &camera;
static int stageTicks, timerTicks, scripts, models, drawMode, stopped, mouth, calls;
static int checkpoints, changes, released, equipped;

void setModelLights(ModelLighting *, unsigned short a, unsigned short b, unsigned short c,
                     unsigned short d, unsigned short ambient)
{
    assert(!a && !b && c == 1 && !d && !ambient);
}
void updateStage(Actor *) { ++stageTicks; }
int updateActorTimers(Actor *) { return ++timerTicks; }
void processActorTrack(Actor *) { ++scripts; }
int advanceModelAnimation(ModelLighting *) { return ++models; }
int drawActorModel(ModelLighting *, int mode) { return drawMode = mode; }
int stopChannel(unsigned char channel) { return stopped = channel; }
void playModelChannel(ModelLighting *, int channel, int key, int blend)
{
    assert(channel == Mouth && blend == (key == 2 ? 0 : 10));
    mouth = key;
    ++calls;
}
void setAttachmentVisibility(ModelLighting *, int visible, int alt)
{
    assert(visible == 1 && !alt);
    ++equipped;
}
void destroyEnemy(Actor *) { ++released; }
void playActorAnimation(Actor *actor, int animation, int blend)
{
    assert(actor->animation == 10000 && blend == 0);
    actor->animation = animation;
}
void changeCameraMode(int player, int mode, int param, const Vec4 *subject, float angle, int unused, int reset)
{
    assert(player == 0 && mode == 3 && !param && !unused && reset == 1);
    assert(subject->z == 40 && angle == 0.75f);
    ++changes;
}
void requestCheckpoint() { ++checkpoints; }
static void normal(void *) {}
static void alternate(void *) {}
static void standing(Actor *) {}

static void cameraTrack()
{
    float data[] = {0, 1, 2, 3, 4, 5, 90, 91, 92, 93, 94, 95, 10, 11, 12, 13, 14, 15};
    for (bool pal : {false, true}) {
        gameFlags = pal ? Timing50Hz : 0;
        EventManager manager = {};
        manager.cameraData = data;
        manager.cameraKeys = 3;
        manager.cameraDuration = 4;
        manager.focalLength = 123;
        assert(!moveEventCamera(&manager));
        assert(camera.focalLength == 123 && camera.eye.x == 12 && camera.target.y == 27);
        assert(!moveEventCamera(&manager));
        if (pal) {
            assert(std::abs(camera.eye.x - 18) < 0.01f);
            assert(std::abs(camera.target.y - 33) < 0.01f);
            assert(!moveEventCamera(&manager));
        } else {
            assert(camera.eye.x == 102 && camera.target.y == 117);
        }
        assert(!moveEventCamera(&manager));
        camera.eye.x = camera.target.y = 0;
        assert(moveEventCamera(&manager) == 1);
        assert(camera.eye.x == 22 && camera.target.y == 37);
        manager.cameraTime = 0;
        for (int i = 0; i < 5; ++i)
            advanceEventCamera(&manager);
        assert(manager.cameraTime == (pal ? 6 : 5));
        assert(eventTicks(60) == (pal ? 50 : 60));
    }
}

static void speech()
{
    Actor actor = {};
    ModelChannel channel = {};
    short track[] = {0x101, 12, 3, 0, -1, 3};
    actor.lighting.channels[Mouth] = &channel;
    actor.speechData = track;
    actor.speechFlags = SpeechActive;
    actor.speechFrame = 5;
    actor.speechCut = 3;
    previousEventFrame = 6;
    gameFlags = Timing50Hz;
    updateEventMouth(&actor);
    assert(!calls);
    actor.actorCut = 3;
    gameFlags = 0;
    updateEventMouth(&actor);
    assert(!calls);
    gameFlags = Timing50Hz;
    updateEventMouth(&actor);
    assert(calls == 1 && mouth == 0 && actor.speechFrame == 12 && actor.speechData == track + 3);
    actor.speechFlags |= SwitchMouthKey;
    actor.mouthKey = 1;
    updateEventMouth(&actor);
    assert(calls == 2 && mouth == 1 && actor.speechFlags == SpeechActive);
    previousEventFrame = 12;
    updateEventMouth(&actor);
    assert(!actor.speechFlags && (channel.flags & ChannelReset));
}

static void transitions()
{
    // Two cut records, each with a separate track for actor 1.
    int scene[20] = {};
    scene[8] = 16;
    scene[10] = 28;
    scene[13] = scene[16] = 8;
    eventScene = (unsigned char *)scene;
    eventCut = 0;
    eventCutCount = 2;
    Actor actor = {};
    ActorType type = {};
    ActorAction actions[] = {nullptr, nullptr, nullptr, standing};
    type.actions = actions;
    actor.type = &type;
    actor.enemyGroup = 1;
    actor.lighting.position.x = 11;
    actor.lighting.rotation.y = 0.75f;
    actor.normalUpdate = normal;
    actor.normalAlternate = alternate;
    actor.statusFlags |= 32;
    missionFlags = SceneStarting;
    updateEventPlayer(&actor);
    assert(stageTicks == 1 && timerTicks == 1 && !actor.eventPhase);
    missionFlags = 0;
    updateEventPlayer(&actor);
    assert(actor.update == waitForMission && actor.alternate == waitForMission);
    missionFlags = SceneRunning | WaitForSceneData;
    actor.update(&actor);
    assert(actor.update == updateEventPlayer);
    actor.update(&actor);
    assert(actor.alternate == drawEventActor && actor.eventPhase == 1 && !scripts);
    assert(actor.eventScript == (unsigned char *)&scene[14] && actor.beforeEventPosition.x == 11);
    assert(actor.beforeEventRotation.y == 0.75f && actor.wasDisguised && actor.eventEquipment == 1);
    actor.statusFlags &= ~32;
    actor.lighting.renderFlags = 0x80000000;
    actor.eventFlags = EventModelReady | ShowEventActor | HideEventShadow;
    missionFlags = SceneRunning;
    actor.update(&actor);
    assert(equipped == 1 && !actor.wasDisguised && !actor.lighting.renderFlags);
    assert(scripts == 1 && models == 1 && drawMode == 0x802 && (actor.lighting.flags & 0x80));
    actor.alternate(&actor);
    assert(drawMode == 2 && scripts == 1 && models == 1);
    actor.eventFlags = EventModelReady | ShowEventActor | FreezeEventMotion;
    missionFlags |= SceneChoice;
    actor.update(&actor);
    assert(scripts == 1 && models == 1 && !(actor.lighting.flags & 0x80));
    eventCut = 1;
    actor.speechFlags = SpeechActive;
    actor.update(&actor);
    assert(actor.eventScript == (unsigned char *)&scene[17] && scripts == 2 && stopped == 1);
    assert(!actor.speechFlags && mouth == 2);
    missionFlags = SceneRunning;
    eventCut = eventCutCount;
    actor.update(&actor);
    assert(actor.eventPhase == 2 && scripts == 3);
    actor.update = resumeEventActor;
    actor.eventFlags = ResumeActor | ResumeStanding;
    missionFlags = SceneEnding;
    actor.update(&actor);
    assert(actor.update == resumeEventActor);
    missionFlags = 0;
    actor.cameraMode = 3;
    actor.lighting.position.z = 40;
    actor.update(&actor);
    assert(actor.update == normal && actor.alternate == alternate && actor.previousPosition.z == 40);
    assert(actor.lighting.origin.z == 40 && actor.position.z == 40 && actor.stagePosition.z == 40);
    assert(actor.animation == 12 && actor.updateAction == standing && changes == 1 && checkpoints == 1);
    actor.enemyGroup = 2;
    actor.eventFlags = ResumeActor;
    resumeEventActor(&actor);
    assert(actor.animation == 0 && actor.action == 0 && (actor.combatFlags & 0x8000));
    assert(checkpoints == 1 && changes == 1);
    actor.eventFlags = 0;
    resumeEventActor(&actor);
    assert(actor.update == waitForMission);
    enemyShutdown = 1;
    actor.update(&actor);
    assert(released == 1);
}

int main()
{
    cameraTrack();
    speech();
    transitions();
}
