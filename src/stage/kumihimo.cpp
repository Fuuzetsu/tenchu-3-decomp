#include "hook_strip.h"
#include "kumihimo.h"

PacketCursor *appendCordVertex(PacketCursor *cursor, const Vec4 *point, int u, int v,
                               int *written, unsigned alpha, void *unused)
{
    TexturedPoint vertex;
    vertex.x = point->x;
    vertex.y = -point->y;
    vertex.z = point->z;
    vertex.color = (alpha << 24) | 0xffffff;
    vertex.u = u / 256.0f;
    vertex.v = v / 256.0f;
    appendEffectPosition(vertex.x, vertex.y, vertex.z);
    appendEffectWord(vertex.color);
    appendEffectUV(vertex.u, vertex.v);
    return cursor;
}

void drawCord(Kumihimo *cord)
{
    Actor *actor = cord->actor;
    ApiMatrix world, view;
    int screen = gameFlags & SplitScreen ? 1 : 0;
    do {
        BEGIN_HOOK_STRIP(screen);
        Vec4 point;
        jointPosition(&point, &actor->lighting, cord->joint);
        int alpha = 255;
        int fade = 128 / cord->points;
        int i, written;
        for (i = 0; i < cord->points; ++i) {
            point.w = 1.0f;
            if (i % 2)
                appendCordVertex(0, &point, 49, 123, &written, alpha, 0);
            else
                appendCordVertex(0, &point, 73, 123, &written, alpha, 0);
            addVectorInPlace(&point, &cord->step);
            alpha -= fade;
        }
        appendEffectWord(i);
        endEffect();
    } while (screen-- > 0);
}

void redrawCord(void *data)
{
    drawCord((Kumihimo *)data);
}

void updateVerticalCord(void *data)
{
    Kumihimo *cord = (Kumihimo *)data;
    Actor *actor = cord->actor;
    if ((stageSignals & EndStage) || actor->action != cord->action)
        cord->phase = 100;
    else if (cord->release)
        cord->phase = 50;

    switch (cord->phase) {
    case 0:
        cord->joint = 10;
        zeroVector(&cord->step);
        cord->step.y = -1.0f;
        scaleXYZInPlace(&cord->step, 20.0f);
        cord->alternate = redrawCord;
        ++cord->phase;
        break;
    case 50:
        if (++cord->timer < 16)
            break;
        cord->phase = 100;
    case 100:
        destroyTask((Task *)data);
        return;
    }
    drawCord(cord);
}

void updateAngledCord(void *data)
{
    Kumihimo *cord = (Kumihimo *)data;
    Actor *actor = cord->actor;
    Vec4 handPosition;
    if ((stageSignals & EndStage) || actor->action != cord->action)
        cord->phase = 100;
    else if (cord->release)
        cord->phase = 50;

    switch (cord->phase) {
    case 0:
        jointPosition(&cord->anchor, &actor->lighting, 24);
        cord->anchor.x -= sine(actor->lighting.rotation.y) * 25.0f;
        cord->anchor.z -= cosine(actor->lighting.rotation.y) * 25.0f;
        cord->anchor.y -= 800.0f;
        cord->joint = 7;
        cord->alternate = redrawCord;
        ++cord->phase;
    case 1:
        jointPosition(&handPosition, &actor->lighting, cord->joint);
        subtractVector(&cord->step, &cord->anchor, &handPosition);
        normalizeXYZ(&cord->step);
        scaleXYZInPlace(&cord->step, 20.0f);
        break;
    case 50:
        if (--cord->points > 1)
            break;
        cord->phase = 100;
    case 100:
        destroyTask((Task *)data);
        return;
    }
    drawCord(cord);
}

Kumihimo *createKumihimo(Actor *actor, short vertical)
{
    TaskCallback callback = vertical ? updateVerticalCord : updateAngledCord;
    Kumihimo *cord = (Kumihimo *)createTask(callback, 20000, sizeof(Kumihimo), "KUMIHIMO");
    if (cord) {
        cord->actor = actor;
        cord->action = actor->action;
        cord->vertical = vertical;
        cord->release = 0;
        cord->timer = 0;
        cord->points = 16;
        cord->phase = 0;
    }
    return cord;
}
