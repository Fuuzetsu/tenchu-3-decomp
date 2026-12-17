#include "world_packet.h"
#include "scene_actor.h"

// Each field group has its own mask. Players occupy input indices 0
// and 1. The twelve enemy slots follow in the same order as stage actors.
#define CHECK(field) if (current->field != before->field) return 1

#define FIELDS CHECK(attachment)
#define REFRESH (worldSequence % 60 == 0)
#define NAME attachmentChanged
#include "frame_changes.inl"
#undef NAME
#undef FIELDS

#define FIELDS CHECK(health); CHECK(previousHealth)
#define NAME healthChanged
#include "frame_changes.inl"
#undef NAME
#undef FIELDS
#undef REFRESH

#define REFRESH (!worldSequence)
#define FIELDS CHECK(x); CHECK(y); CHECK(z); CHECK(pitch); CHECK(heading)
#define NAME poseChanged
#include "frame_changes.inl"
#undef NAME
#undef FIELDS

#define FIELDS CHECK(change.actorIndex); CHECK(change.blendFrames); CHECK(change.animation); \
               CHECK(change.unknownByte); CHECK(change.source); CHECK(change.alternate)
#define NAME animationChanged
#include "frame_changes.inl"
#undef NAME
#undef FIELDS
#undef REFRESH
