#include "attachment.h"
#include "model_draw.h"

extern "C" void *memcpy(void *dest, const void *source, unsigned size);

// Comparisons are ordered even when two coordinates are equal. The
// retail code also carries the homogeneous coordinate through the sweep.
#define LOWER_COMPONENT(out, a, b, axis)                 \
    if (b.axis > a.axis)                                 \
        out.axis = FLOAT_COMPONENT(a.axis);              \
    else                                                 \
        out.axis = FLOAT_COMPONENT(b.axis)
#define UPPER_COMPONENT(out, a, b, axis)                 \
    if (a.axis > b.axis)                                 \
        out.axis = FLOAT_COMPONENT(a.axis);              \
    else                                                 \
        out.axis = FLOAT_COMPONENT(b.axis)
#define EXTREME(operation, out, a, b) \
    operation(out, a, b, x);          \
    operation(out, a, b, y);          \
    operation(out, a, b, z);          \
    operation(out, a, b, w)

#define PAIRED_MODELS case 2: case 6: case 7: case 19: case 20: case 28
#define PRIMARY_BINDING (item->mode == 4 || item->mode == 5)

void updateAttackSegment(ActorAttachment *item)
{
#include "attack_segment.inl"
}

void updateTwinSegment(EquipmentAttachment *item)
{
#define TWIN_SEGMENT
#include "attack_segment.inl"
}
