#include "audio.h"
#include "draw_queue.h"
#include "fade.h"
#include "mission_event.h"
#include "packet_api.h"
#include "screen.h"
#include "stage.h"
#include "stage_props.h"
#include "title.h"
#include <cassert>
#include <initializer_list>

unsigned gameFlags, missionFlags, pressedButtons[2], stickButtons[2];
int forceControllerCheck;
short currentStage;
unsigned short stageLayout;

static int sounds, fades;
static unsigned short lastSound;
int playOnChannel(unsigned short id, unsigned char channel)
{
    assert(channel < 24);
    lastSound = id;
    return ++sounds;
}
void startFade(int frames, FadeMode mode)
{
    if (mode == FromHalfBlack || mode == ToHalfBlack)
        assert(frames == 15);
    ++fades;
}
void selectPacketLayer(int, int enable) { assert(enable); }
void prepareResultQuad(TexturedPacket *, int vertices) { assert(vertices == 4); }
void prepareSprite(SpritePacket *, int vertices) { assert(vertices == 2); }

static void input(EventManager &manager, unsigned pad, unsigned stick, int choice)
{
    pressedButtons[0] = pad;
    stickButtons[0] = stick;
    drawQueue.first = nullptr;
    drawQueue.count = 0;
    updateEventChoice(&manager);
    assert(drawQueue.count == 4 && eventChoice == choice);
    const DrawCommand *commands = drawQueue.commands;
    for (int i = 0; i < 3; ++i)
        assert(commands[i].texture == 133);
    assert(commands[choice].textured[0].color != commands[1 - choice].textured[0].color);
    assert(commands[3].texture == 132 && drawQueue.first == &commands[3]);
    assert(commands[3].textured[0].x == choicePositions[choice].x - 32);
    assert(commands[3].textured[0].y == 2 * choicePositions[choice].y + 16);
}

void checkEventChoice()
{
    EventManager manager = {};
    manager.choiceA = 7;
    manager.choiceB = 8;
    manager.endA = 10;
    manager.endB = 11;
    currentStage = 5;
    stageLayout = 1;
    eventRoute[0] = 2;
    eventRoute[1] = 3;
    choicePositions[0] = {64, 30};
    choicePositions[1] = {80, 120};
    updateEventChoice(&manager);
    drawEventImage();
    assert(!drawQueue.count && !forceControllerCheck);
    missionFlags = SceneChoice | SceneRunning;
    input(manager, 0, Down, 1);
    assert(sounds == 1 && lastSound == 22 && forceControllerCheck);
    input(manager, Down, 0, 1);
    assert(sounds == 1);
    input(manager, Up, Down, 0);
    assert(sounds == 2);
    input(manager, ButtonA, 0, 0);
    assert(sounds == 3 && lastSound == 39 && fades == 1 && !forceControllerCheck);
    assert(missionFlags == (SceneRunning | ChangeCut) && manager.nextCut == 7 && manager.lastCut == 10);
    assert(eventRoute[1] == 35 && eventRoute[0] == 2);
    missionFlags = SceneChoice;
    input(manager, ButtonA | Down, 0, 1);
    assert(manager.nextCut == 8 && manager.lastCut == 11 && eventRoute[1] == 3);
    assert(sounds == 5 && lastSound == 39 && fades == 2);

    unsigned char texture = 45;
    eventImages[2] = &texture;
    eventImageIndex = 2;
    missionFlags = ShowSceneImage;
    for (bool pal : {false, true}) {
        gameFlags = pal ? Timing50Hz : 0;
        drawQueue.first = nullptr;
        drawQueue.count = 0;
        drawEventImage();
        assert(drawQueue.count == 1 && drawQueue.first->texture == 45);
        const TextureVertex *v = drawQueue.first->textured;
        assert(v[0].x == 0 && v[0].y == 16 && v[3].x == 640 && v[3].y == 464);
    }
}
