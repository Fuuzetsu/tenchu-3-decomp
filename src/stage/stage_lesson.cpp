#include "stage_lesson.h"
#include "camera_control.h"
#include "draw_queue.h"
#include "fade.h"
#include "linkage.h"
#include "packet_api.h"
#include "screen.h"
#include "stage.h"

struct LessonSpawn {
    Vec4 position;
    short degrees;
};

DATA_SECTION short stageLessonPages[] = {1, 3, 2, 5, 4};
DATA_SECTION SpriteLayout stageLessonArt[] = {
    {0, 0, 0xfff000, 0, 0, 640, 448, 30, 0x80808080, 0},
    {190, 416, 0xfff800, 0, 40, 128, 20, 26, 0x80808080, 64}
};
DATA_SECTION int stageLessonTextures[] = {116, 117, 120, 122, 127};
DATA_SECTION LessonSpawn lessonEnemies[] = {
    {{11580, -100, -6810, 1}, 180},
    {{11660, -100, -5360, 1}, 270},
    {{12950, -100, -6850, 1}, 0},
    {{13390, -400, -4060, 1}, 180},
    {{10660, -695, -4580, 1}, 315}
};

StageLesson *startStageLesson(int *done, short lesson)
{
    StageLesson *display = (StageLesson *)createTask(updateStageLesson, 151, sizeof(StageLesson), "lesson");
    display->phase = 0;
    display->finished = 0;
    display->lesson = lesson;
    display->page = 0;
    display->pages = stageLessonPages[lesson];
    display->done = done;
    display->visible = 0;
    display->alternate = idleTask;
    display->group = 0x80;
    return display;
}

void drawLessonBars()
{
    ScreenPoint bars[4];
    setPacketBlend(0, PacketTranslucent);
    bars[0].x = bars[2].x = 0;
    bars[1].x = bars[3].x = 640;
    bars[0].y = bars[1].y = 0;
    bars[2].y = bars[3].y = 16;
    bars[0].z = bars[1].z = bars[2].z = bars[3].z = 0.11111108f;
    bars[0].color = bars[1].color = bars[2].color = bars[3].color = 0xff000000;
    drawQueue.screenQuad(bars);
    bars[0].y = bars[1].y = 464;
    bars[2].y = bars[3].y = 480;
    drawQueue.screenQuad(bars);
}

#define RESTORE_LESSON_ACTOR(actor)                    \
    (actor)->update = (actor)->normalUpdate;           \
    (actor)->alternate = (actor)->normalAlternate

#define SYNC_LESSON_POSITION(actor)                                           \
    copyVector(&(actor)->lighting.origin, &(actor)->lighting.position);        \
    copyVector(&(actor)->previousPosition, &(actor)->lighting.position);       \
    copyVector(&(actor)->stagePosition, &(actor)->lighting.position);          \
    copyVector(&(actor)->position, &(actor)->lighting.position)

#define PLACE_LESSON_PLAYER(xPos, yPos, zPos, angle) \
    first->lighting.position.x = (xPos);             \
    first->lighting.position.y = (yPos);             \
    first->lighting.position.z = (zPos);             \
    first->lighting.rotation.y = wrapAngle(angle)

void updateStageLesson(void *data)
{
    StageLesson *display = (StageLesson *)data;
    Actor *first = 0, *enemy = 0;
    int index;
    SpritePacket *image;
    if (getGameMode() == 12) {
        setGameplaySuspension(0);
        missionFlags &= ~1;
        destroyTask(display);
        return;
    }

    switch (display->phase) {
    case 0:
        timerFlags |= 1;
        controlLocks |= 9;
        setGameplaySuspension(1);
        startFade(gameFlags & Timing50Hz ? 25 : 30, ToBlack);
        ++display->phase;
    case 1:
        if (!fadeComplete())
            break;
        buildSprite(&display->image, &stageLessonArt[0]);
        prepareSprite(&display->image, 2);
        display->image.texture = stageLessonTextures[display->lesson];
        startFade(gameFlags & Timing50Hz ? 50 : 60, FromBlack);
        ++display->phase;
    case 2:
        display->visible = 1;
        if (!fadeComplete())
            break;
        forceControllerCheck = 1;
        ++display->phase;
    case 3:
        if (pressedButtons[0] & Start)
            display->finished = 1;
        if (pressedButtons[0] & ButtonA) {
            ++display->page;
            if (display->page < display->pages)
                ++display->image.texture;
            else
                display->finished = 1;
        } else if (pressedButtons[0] & ButtonB) {
            if (display->page) {
                --display->page;
                --display->image.texture;
            }
        }
        if (display->finished) {
            startFade(gameFlags & Timing50Hz ? 25 : 30, ToBlack);
            forceControllerCheck = 0;
            ++display->phase;
        }
        break;
    case 4:
        if (!fadeComplete())
            break;
        display->visible = 0;
        first = playerActors[0];
        switch (display->lesson) {
        case 0:
            RESTORE_LESSON_ACTOR(first);
            break;
        case 1:
            PLACE_LESSON_PLAYER(10440, -695, -4110, 1.557258f);
            SYNC_LESSON_POSITION(first);
            RESTORE_LESSON_ACTOR(first);
            break;
        case 2:
            PLACE_LESSON_PLAYER(13392, -400, -3725, 0.125968f);
            SYNC_LESSON_POSITION(first);
            RESTORE_LESSON_ACTOR(first);
            break;
        case 3:
            PLACE_LESSON_PLAYER(13400, -1148.2f, -4880, 1.032156f);
            index = 0;
            do {
                enemy = stageActors.actors[index + 1];
                copyVector(&enemy->lighting.position, &lessonEnemies[index + 1].position);
                enemy->lighting.rotation.y = wrapAngle(lessonEnemies[index + 1].degrees * 0.017453292f);
            } while (++index < 4);
            SYNC_LESSON_POSITION(first);
            RESTORE_LESSON_ACTOR(first);
            index = 0;
            do {
                enemy = stageActors.actors[index + 1];
                SYNC_LESSON_POSITION(enemy);
                RESTORE_LESSON_ACTOR(enemy);
            } while (++index < 4);
            break;
        case 4:
            PLACE_LESSON_PLAYER(11609, -100, -6069, 0.080437f);
            enemy = stageActors.actors[0];
            copyVector(&enemy->lighting.position, &lessonEnemies[0].position);
            enemy->lighting.rotation.y = wrapAngle(lessonEnemies[0].degrees * 0.017453292f);
            SYNC_LESSON_POSITION(first);
            RESTORE_LESSON_ACTOR(first);
            enemy = stageActors.actors[0];
            RESTORE_LESSON_ACTOR(enemy);
            SYNC_LESSON_POSITION(enemy);
            missionFlags |= 2;
        }
        setActorAction(first, 0);
        playActorAnimation(first, 0, 0);
        resetCameraController(cameraControllers[0], &first->lighting.position, first->lighting.rotation.y, 0);
        ++stageEventIndex;
        missionFlags &= 2;
        timerFlags &= ~1;
        controlLocks &= ~9;
        startFade(gameFlags & Timing50Hz ? 50 : 60, FromBlack);
        ++display->phase;
    case 5:
        setGameplaySuspension(0);
        *display->done = display->finished;
        destroyTask(display);
        return;
    }

    if (display->visible) {
        packetCursor = resetPacketBlend(packetCursor);
        image = &display->image;
        packetCursor = setPacketTexture(packetCursor, image->texture);
        packetCursor = submitSprite(packetCursor, image);
        packetCursor = packetState(packetCursor, 0);
        drawLessonBars();
    }
}
