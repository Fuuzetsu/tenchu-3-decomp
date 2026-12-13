#include "controller.h"
#include "linkage.h"
#include "recorded_frame.h"

DATA_SECTION RecordedFrame effectFrames[PlaybackFrames] = {};
DATA_SECTION int effectWriteFrame = 0;
DATA_SECTION int effectReadFrame = 0;

void packRecordedFrame()
{
    if (onlineSessionActive() && isSessionHost()) {
        struct {
            int rotated, full;
            RecordedFrame *frame;
            int i, items, brief;
        } s;
        s.frame = &effectFrames[effectWriteFrame];
        s.rotated = rotatedItemCount;
        s.items = packedItemCount;
        s.full = longEffectCount;
        s.brief = shortEffectCount;
        // Offsets count records of the corresponding size. Place both
        // sixteen-byte streams first, then the two eight-byte streams.
        s.frame->rotatedStart = 0;
        s.frame->rotatedCount = (unsigned char)s.rotated;
        s.frame->longStart = s.frame->rotatedCount;
        s.frame->longCount = (unsigned char)s.full;
        s.frame->itemStart = (unsigned char)((s.frame->longStart + s.frame->longCount) * 2);
        s.frame->itemCount = (unsigned char)s.items;
        s.frame->shortStart = (unsigned char)(s.frame->itemStart + s.frame->itemCount);
        s.frame->shortCount = (unsigned char)s.brief;
        for (s.i = 0; s.i < s.rotated; ++s.i)
            s.frame->rotated[s.frame->rotatedStart + s.i] = rotatedItems[s.i];
        for (s.i = 0; s.i < s.items; ++s.i)
            s.frame->items[s.frame->itemStart + s.i] = packedItems[s.i];
        for (s.i = 0; s.i < s.full; ++s.i)
            s.frame->full[s.frame->longStart + s.i] = longEffects[s.i];
        for (s.i = 0; s.i < s.brief; ++s.i)
            s.frame->brief[s.frame->shortStart + s.i] = shortEffects[s.i];
    }
}
