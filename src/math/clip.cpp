#include "projection.h"
#include "linkage.h"

// Full width, first player, second player. The fourth word of each
// upper bound holds the single-precision bit pattern for 320000.
DATA_SECTION IntVec4 clipMinPresets[3] = {
    {21248, 24288, 0, 1},
    {21248, 24288, 0, 1},
    {27008, 24288, 0, 1},
};
DATA_SECTION IntVec4 clipMaxPresets[3] = {
    {44288, 41248, 0, 0x489c4000},
    {35328, 41248, 0, 0x489c4000},
    {44288, 41248, 0, 0x489c4000},
};

DATA_SECTION IntVec4 clipMin = {};
DATA_SECTION IntVec4 clipMax = {};

void selectClipBounds(int viewport)
{
    clipMin = clipMinPresets[viewport];
    clipMax = clipMaxPresets[viewport];
}

enum ClipEdge {
    Left = 1,
    Right = 2,
    Top = 4,
    Bottom = 8
};

int clipLine(ProjectedPoint *a, ProjectedPoint *b)
{
    int xClip, yClip;
    int aFlags = 0;
    if (a->x < clipMin.x)
        aFlags += Left;
    else if (a->x > clipMax.x)
        aFlags += Right;
    if (a->y < clipMin.y)
        aFlags += Top;
    else if (a->y > clipMax.y)
        aFlags += Bottom;

    int bFlags = 0;
    if (b->x < clipMin.x)
        bFlags += Left;
    else if (b->x > clipMax.x)
        bFlags += Right;
    if (b->y < clipMin.y)
        bFlags += Top;
    else if (b->y > clipMax.y)
        bFlags += Bottom;

    if (!aFlags && !bFlags)
        return 1;
    if (aFlags & bFlags)
        return 0;

    if (aFlags) {
        if (aFlags & Left) {
            yClip = (b->y - a->y) * (clipMin.x - a->x) / (b->x - a->x) + a->y;
            if (yClip >= clipMin.y && yClip <= clipMax.y) {
                a->x = clipMin.x;
                a->y = yClip;
                aFlags = 0;
            }
        } else if (aFlags & Right) {
            yClip = (b->y - a->y) * (clipMax.x - a->x) / (b->x - a->x) + a->y;
            if (yClip >= clipMin.y && yClip <= clipMax.y) {
                a->x = clipMax.x;
                a->y = yClip;
                aFlags = 0;
            }
        }
        if (aFlags & Top) {
            xClip = (b->x - a->x) * (clipMin.y - a->y) / (b->y - a->y) + a->x;
            if (xClip >= clipMin.x && xClip <= clipMax.x) {
                a->x = xClip;
                a->y = clipMin.y;
                aFlags = 0;
            }
        } else if (aFlags & Bottom) {
            xClip = (b->x - a->x) * (clipMax.y - a->y) / (b->y - a->y) + a->x;
            if (xClip >= clipMin.x && xClip <= clipMax.x) {
                a->x = xClip;
                a->y = clipMax.y;
                aFlags = 0;
            }
        }
        if (aFlags)
            return 0;
    }

    // Intersect from the updated first endpoint. Integer division here
    // makes the direction of interpolation observable.
    if (bFlags) {
        if (bFlags & Left) {
            yClip = (b->y - a->y) * (clipMin.x - a->x) / (b->x - a->x) + a->y;
            if (yClip >= clipMin.y && yClip <= clipMax.y) {
                b->x = clipMin.x;
                b->y = yClip;
                bFlags = 0;
            }
        } else if (bFlags & Right) {
            yClip = (b->y - a->y) * (clipMax.x - a->x) / (b->x - a->x) + a->y;
            if (yClip >= clipMin.y && yClip <= clipMax.y) {
                b->x = clipMax.x;
                b->y = yClip;
                bFlags = 0;
            }
        }
        if (bFlags & Top) {
            xClip = (b->x - a->x) * (clipMin.y - a->y) / (b->y - a->y) + a->x;
            if (xClip >= clipMin.x && xClip <= clipMax.x) {
                b->x = xClip;
                b->y = clipMin.y;
                bFlags = 0;
            }
        } else if (bFlags & Bottom) {
            xClip = (b->x - a->x) * (clipMax.y - a->y) / (b->y - a->y) + a->x;
            if (xClip >= clipMin.x && xClip <= clipMax.x) {
                b->x = xClip;
                b->y = clipMax.y;
                bFlags = 0;
            }
        }
        if (bFlags)
            return 0;
    }

    return 1;
}
