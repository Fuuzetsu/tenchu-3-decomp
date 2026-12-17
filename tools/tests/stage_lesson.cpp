#include "audio.h"
#include "camera_control.h"
#include "draw_queue.h"
#include "packet_api.h"
#include "player_camera.h"

unsigned timerFlags, pressedButtons[2];
int forceControllerCheck;
CameraController *cameraControllers[2];
PacketCursor *packetCursor;
DrawQueue drawQueue;
static Actor trainees[5];
static int suspended, selectedTexture, bars, resets, shots, music, loaded;

void idleTask(void *) {}
void setGameplaySuspension(short value) { suspended = value; }
void prepareSprite(SpritePacket *packet, int corners)
{
    if (packet != &lesson.image) {
        assert(corners == 2 && packet->corners[1].x - packet->corners[0].x == 32 * 16);
        return;
    }
    assert(packet == &lesson.image && corners == 2);
}
DrawQueue::DrawQueue() {}
void DrawQueue::screenQuad(const ScreenPoint *p)
{
    assert(p[0].y == (bars % 2 ? 464 : 0) && p[2].y == p[0].y + 16);
    assert(p[0].x == 0 && p[3].x == 640 && p[1].color == 0xff000000);
    ++bars;
}
PacketCursor *setPacketBlend(PacketCursor *cursor, unsigned blend)
{
    assert(!cursor && blend == 68);
    return cursor;
}
PacketCursor *resetPacketBlend(PacketCursor *cursor) { return cursor; }
PacketCursor *setPacketTexture(PacketCursor *cursor, int slot)
{
    selectedTexture = slot;
    return cursor;
}
PacketCursor *submitSprite(PacketCursor *cursor, const SpritePacket *image)
{
    if (image != &lesson.image) {
        assert(selectedTexture == 3 && image->texture == 3 && image->rgba == 0x80808080);
        assert(image->uv[0].u == 128 * 16 && image->uv[1].u == 159 * 16);
        assert(image->corners[1].y - image->corners[0].y == 16 * 16);
        ++icons;
        return cursor;
    }
    assert(image == &lesson.image && image->width == (640 << 4) && image->height == (224 << 4));
    assert(selectedTexture == image->texture);
    return cursor;
}
PacketCursor *packetState(PacketCursor *cursor, unsigned state)
{
    assert(state <= 1);
    return cursor;
}
void resetCameraController(CameraController *, const Vec4 *pos, float heading, int option)
{
    assert(pos == &player.lighting.position && heading == player.lighting.rotation.y && !option);
    ++resets;
}
void bindCameraSubject(short slot, Actor *subject, int camera, int shot)
{
    assert(!slot && subject == stageActors.actors[0] && camera == ShotCamera && shot == 24);
    ++shots;
}
int loadLoopingMusic(unsigned short track)
{
    assert(track == 63);
    return loaded;
}
int playMusic(unsigned short track)
{
    assert(track == 63);
    return ++music;
}

static void readLesson(int index)
{
    const int textures[] = {116, 117, 120, 122, 127};
    const int pages[] = {1, 3, 2, 5, 4};
    assert(lesson.update == updateStageLesson && lesson.alternate == idleTask && lesson.group == 0x80);
    assert(lesson.lesson == index && !event.messageDone && lesson.pages == pages[index]);
    bars = 0;
    pressedButtons[0] = 0;
    fadeReady = 0;
    lesson.update(&lesson);
    assert(suspended && !lesson.visible && !bars && (timerFlags & 1));
    fadeReady = 1;
    lesson.update(&lesson);
    assert(lesson.visible && forceControllerCheck && bars == 2 && selectedTexture == textures[index]);
    pressedButtons[0] = ButtonB;
    lesson.update(&lesson);
    assert(!lesson.page);
    if (index == 1) {
        pressedButtons[0] = ButtonA;
        lesson.update(&lesson);
        assert(selectedTexture == 118);
        pressedButtons[0] = ButtonB;
        lesson.update(&lesson);
        assert(selectedTexture == 117);
    }
    for (int p = 0; p < pages[index]; ++p) {
        assert(selectedTexture == textures[index] + p);
        pressedButtons[0] = ButtonA;
        lesson.update(&lesson);
    }
    assert(lesson.phase == 4 && !forceControllerCheck);
    pressedButtons[0] = 0;
    lesson.update(&lesson);
    assert(event.messageDone && !lesson.update && !suspended && !(timerFlags & 1));
    assert(stageEventIndex == index + 1 && resets == index + 1 && player.update == idleTask);
    if (index) {
        assert(player.previousPosition.x == player.position.x && player.position.z == player.lighting.origin.z);
        assert(player.stagePosition.y == player.position.y);
    }
}

static void checkLessons()
{
    reset(clearStage28, 0);
    type.behaviors = actions;
    player.type = &type;
    player.normalUpdate = idleTask;
    stageActors.count = 5;
    for (int i = 0; i < 5; ++i) {
        trainees[i].normalUpdate = idleTask;
        stageActors.actors[i] = &trainees[i];
    }
    timeLimitFlags = missionFlags = gameFlags = 0;
    mode = 3;
    tick();
    tick();
    readLesson(0);
    tick();
    assert(event.phase == 20);
    player.position.z = -4000;
    player.position.x = 9870;
    tick();
    assert(event.phase == 20);
    player.position.x = 10000;
    player.stateFlags = 0x200;
    tick();
    assert(event.phase == 20);
    player.stateFlags = 0;
    tick();
    readLesson(1);
    assert(player.position.x == 10440);
    tick();
    player.position.x = 13500;
    tick();
    readLesson(2);
    assert(player.position.x == 13392);
    tick();
    player.position.z = -4800;
    tick();
    readLesson(3);
    tick();
    tick();
    assert(event.phase == 50);
    for (int i = 1; i <= 4; ++i) {
        assert(trainees[i].update == idleTask && trainees[i].position.z == trainees[i].stagePosition.z);
        tick();
        assert(event.phase == 50);
        trainees[i].stateFlags = TargetDefeated;
    }
    blockActorEvents();
    tick();
    assert(event.phase == 50);
    allowActorEvents();
    tick();
    readLesson(4);
    assert(player.position.x == 11609 && trainees[0].position.x == 11580 && missionFlags == 2);
    for (int i = 0; i < 4; ++i)
        tick();
    assert(event.phase == 54 && !music && trainees[4].removeRequested);
    loaded = 1;
    tick();
    tick();
    assert(music == 1 && event.phase == 60);
    trainees[0].stateFlags = TargetDefeated;
    gameSave.data.difficulty = 0;
    for (int i = 0; i < 4; ++i)
        tick();
    assert(event.phase == 64 && shots == 1 && recorded == 1 && player.requests == 0x402);

    startStageLesson(&event.messageDone, 1);
    pressedButtons[0] = Start;
    lesson.update(&lesson);
    assert(lesson.phase == 4 && !lesson.page);
    lesson.update(&lesson);
    assert(!suspended && !lesson.update);
    startStageLesson(&event.messageDone, 0);
    mode = 12;
    lesson.update(&lesson);
    assert(!lesson.update && !(missionFlags & 1));

    reset(clearStage16, 0);
    stageActors.actors[0] = &trainees[0];
    stageActors.actors[1] = &target;
    stageActors.actors[2] = &partner;
    stageActors.actors[10] = &extra;
    tick();
    assert(!event.phase);
    stageEventIndex = 3;
    tick();
    assert(extra.removeRequested && partner.alertState == 8);
    target.stateFlags = partner.stateFlags = TargetDefeated;
    tick();
    tick();
    assert(event.phase == 2 && (stageEventFlags & 1));
    stageEventIndex = 4;
    tick();
    tick();
    tick();
    assert(target.removeRequested && event.phase == 4 && shots == 1);
    trainees[0].stateFlags |= 0x80;
    tick();
    tick();
    assert(shots == 2 && player.requests == 2);
    for (auto test : {clearStage16, clearStage28}) {
        reset(test, 0);
        timeLimitFlags = 0x80;
        tick();
        assert(event.phase == 101);
        event.messageDone = 1;
        tick();
        assert(player.requests == 0x82);
    }
}
