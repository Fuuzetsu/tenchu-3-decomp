#include "grapple.h"
#include "hook_strip.h"

#define APPEND_GRAPPLE_VERTEX()                                                \
    if (i % 2)                                                                 \
        cursor = appendTrailVertex(cursor, &point, 49, 123, &written, &count);  \
    else                                                                       \
        cursor = appendTrailVertex(cursor, &point, 73, 123, &written, &count)

void drawCurvedGrapple(WorldItem *item, WorldItem *hook)
{
    PacketCursor *cursor = 0;
    ApiMatrix view, world;
    Vec4 last;
    if (hook->grapple.points > 1) {
        int split = gameFlags & SplitScreen ? 1 : 0;
        int lastView = split;
        for (int screen = 0; screen < lastView + 1; ++screen) {
            BEGIN_HOOK_STRIP(screen);
            int start = 0, count = 0;
            float side = 0.0f;
            float step = hook->grapple.duration / 2.0f * hook->grapple.sideDecay;
            float sag = 0.0f;
            float fall = hook->grapple.duration / 2.0f * hook->grapple.verticalDecay;
            Vec4 base, point;
            copyVector(&base, &hook->launchPosition);
            copyVector(&point, &hook->launchPosition);
            int written;
            for (int i = 0; i < hook->grapple.points; ++i) {
                copyVector(&last, &point);
                point.w = 1.0f;
                APPEND_GRAPPLE_VERTEX();
                addPosition(&base, &item->displacement);
                copyVector(&point, &base);
                if (written)
                    ++count;
                if (i != hook->grapple.points - 2)
                    offsetGrapplePoint(item, hook, &point, hook->grapple.waveFrame + i,
                                        &step, &side, &fall, &sag);
                else
                    copyVector(&point, &item->lighting.position);
            }
            appendEffectWord(count);
            endEffect();
        }
        RECORD_HOOK(&hook->launchPosition, &last)
        hook->grapple.waveFrame += 1;
    }
}

void drawTightGrapple(WorldItem *item, WorldItem *hook)
{
    PacketCursor *cursor = 0;
    ApiMatrix view, world;
    Vec4 point, difference, aim, step, last;
    jointPosition(&point, &item->owner->lighting, 9);
    copyVector(&hook->launchPosition, &point);
    subtractPosition(&difference, &hook->lighting.position, &point);
    aim.w = 0.0f;
    normalizedVector(&aim, &difference);
    scaleXYZ(&step, &aim, hook->grapple.speed);

    int links;
    if (step.y != 0.0f)
        links = truncateFloat(difference.y / step.y) + 1;
    else if (step.x != 0.0f)
        links = truncateFloat(difference.x / step.x) + 1;
    else if (step.z != 0.0f)
        links = truncateFloat(difference.z / step.z) + 1;
    else
        links = 0;
    if (!links)
        return;

    int split = gameFlags & SplitScreen ? 1 : 0;
    int lastView = split;
    for (int screen = 0; screen < lastView + 1; ++screen) {
        BEGIN_HOOK_STRIP(screen);
        int start = 0, count = 0, written;
        for (int i = 0; i <= links; ++i) {
            copyVector(&last, &point);
            point.w = 1.0f;
            APPEND_GRAPPLE_VERTEX();
            if (written)
                ++count;
            // The endpoint replacement happens after this vertex is queued.
            if (i == links) {
                point.x = FLOAT_COMPONENT(hook->lighting.position.x);
                point.y = FLOAT_COMPONENT(hook->lighting.position.y);
                point.z = FLOAT_COMPONENT(hook->lighting.position.z);
                point.w = FLOAT_COMPONENT(hook->lighting.position.w);
            } else
                addPosition(&point, &step);
        }
        if (split)
            copyVector(&point, &hook->launchPosition);
        appendEffectWord(count);
        endEffect();
    }
    RECORD_HOOK(&hook->launchPosition, &last)
}

void drawLooseGrapple(WorldItem *item, WorldItem *hook)
{
    ApiMatrix view, world;
    Vec4 last;
    if (hook->grapple.points > 1) {
        int split = gameFlags & SplitScreen ? 1 : 0;
        int lastView = split;
        for (int screen = 0; screen < lastView + 1; ++screen) {
            BEGIN_HOOK_STRIP(screen);
            Vec4 base, point;
            copyVector(&base, &item->lighting.position);
            copyVector(&point, &item->lighting.position);
            int start = 0, count = 0, written;
            // The first cursor is uninitialized. appendTrailVertex ignores it.
            // The loose variant also counts only the final write.
            PacketCursor *cursor;
            for (int i = 0; hook->launchPosition.y >= base.y; ++i) {
                copyVector(&last, &point);
                APPEND_GRAPPLE_VERTEX();
                subtractPosition(&base, &base, &item->displacement);
                copyVector(&point, &base);
                rippleGrapplePoint(item, hook, &point, hook->grapple.waveFrame + i);
            }
            if (written)
                ++count;
            appendEffectWord(count);
            endEffect();
        }
        RECORD_HOOK(&item->lighting.position, &last)
        hook->grapple.waveFrame -= 3;
    }
}
