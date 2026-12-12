#include "doors.h"
#include "model_draw.h"
#include "stage.h"

#define SETTING manager->definitions[current->definition]
#define PLAYER mission->player->position

// A closed door tests approach direction and height. A moving one
// only checks that the player remains inside the activation zone.
#define CHECK_APPROACH(slide)                                             \
    if (current->slide == 0.0f) {                                          \
        if (!approachDoor(&PLAYER, SETTING.zone))                          \
            goto closing;                                                  \
        if (current->first.position.y + -100.0f > PLAYER.y)               \
            goto closing;                                                  \
    } else {                                                               \
        if (!insideDoorZone(&PLAYER, SETTING.zone))                        \
            goto closing;                                                  \
    }

#define OPEN_POSITIVE(slide)                                               \
    CHECK_APPROACH(slide)                                                  \
    if (current->slide < SETTING.travel) {                                 \
        current->slide += 15.0f;                                           \
        if (current->slide > SETTING.travel)                               \
            current->slide = SETTING.travel;                               \
    }

#define OPEN_NEGATIVE(slide)                                               \
    CHECK_APPROACH(slide)                                                  \
    if (current->slide > SETTING.travel) {                                 \
        current->slide -= 15.0f;                                           \
        if (current->slide < SETTING.travel)                               \
            current->slide = SETTING.travel;                               \
    }

#define CLOSE_POSITIVE(slide)                                              \
    if (current->slide > 0.0f) {                                           \
        current->slide -= 15.0f;                                           \
        if (current->slide < 0.0f)                                         \
            current->slide = 0.0f;                                         \
    }

#define CLOSE_NEGATIVE(slide)                                              \
    if (current->slide < 0.0f) {                                           \
        current->slide += 15.0f;                                           \
        if (current->slide > 0.0f)                                         \
            current->slide = 0.0f;                                         \
    }

// The trailing panel starts moving halfway through the leading panel's travel.
#define HALF_TRAVEL (SETTING.travel / 2.0f)

#define STACKED
#include "door_slide.inl"
#undef STACKED
#include "door_slide.inl"
