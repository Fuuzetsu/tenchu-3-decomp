#include "actor_commands.h"
#include "view.h"

unsigned matchActorInput(ActorInputHistory *history, Actor *actor, int player)
{
    struct {
        unsigned mask;
        int index;
        unsigned i;
        unsigned char **group;
        unsigned time;
        unsigned char *pattern;
    } s;
    history->matches = 0;
    history->bytes[history->index] = heldButtons[player];
    if (actor->stateFlags & 10) {
        s.group = &history->patterns[24];
        s.mask = 0x1000000;
    } else if (recentButtons[player] & ButtonX) {
        s.group = &history->patterns[8];
        s.mask = 1;
    } else if (recentButtons[player] & ButtonA) {
        s.group = &history->patterns[16];
        s.mask = 0x100;
    } else {
        s.group = history->patterns;
        s.mask = 0x10000;
    }
    for (s.i = 0; s.i < 8; ++s.i) {
        s.pattern = s.group[s.i];
        if (!s.pattern)
            break;
        s.time = *s.pattern;
        s.index = history->index;
        for (++s.pattern; s.time > 0; --s.time) {
            if (history->bytes[s.index] == *s.pattern) {
                ++s.pattern;
                if (*s.pattern == 255) {
                    history->matches |= s.mask << s.i;
                    break;
                }
            }
            if (--s.index < 0)
                s.index = 63;
        }
    }
    if (++history->index >= 64)
        history->index = 0;
    return history->matches;
}

float actorCameraHeading(Actor *actor)
{
    float x, dz, angle;
    x = (*actor->cameraSlot)->target.x - (*actor->cameraSlot)->eye.x;
    dz = (*actor->cameraSlot)->target.z - (*actor->cameraSlot)->eye.z;
    if (x == 0.0f && dz == 0.0f)
        angle = (*actor->cameraSlot)->angles.y;
    else
        angle = headingXZ(x, dz);
    return angle;
}

#define NEUTRAL_STICK 6.2831855f
#define IGNORED_STICK 12.566371f
#define END_SEQUENCE 18.849556f

void initDirections(DirectionHistory *history, float **patterns)
{
    int i;
    history->index = 0;
    for (i = 0; i < 60; ++i)
        history->headings[i] = NEUTRAL_STICK;
    history->patterns = patterns;
}

// Unlike the digital history the stick scan starts one frame back.
// Without a trigger prefix the first usable heading sets the reference.
unsigned matchDirections(DirectionHistory *history, Actor *actor, int player)
{
    struct {
        unsigned mask;
        float tolerance, view, difference;
        int index, i;
        float **group;
        float time, reference;
        float *pattern;
        float sample;
    } s;
    history->matches = 0;
    switch (actor->stickSpeed) {
    default:
        history->headings[history->index] = NEUTRAL_STICK;
        break;
    case 2:
        history->headings[history->index] = stickHeading[player];
    }
    if (actor->stateFlags & 10) {
        s.group = &history->patterns[24];
        s.mask = 0x1000000;
    } else if (actor->recentButtons & ButtonX) {
        s.group = &history->patterns[8];
        s.mask = 1;
    } else if (actor->recentButtons & ButtonA) {
        s.group = &history->patterns[16];
        s.mask = 0x100;
    } else {
        s.group = history->patterns;
        s.mask = 0x10000;
    }
    for (s.i = 0; s.i < 8; ++s.i) {
        s.pattern = s.group[s.i];
        if (!s.pattern)
            break;
        if (*s.pattern == -1.0f) {
            if (actor->buttons & RightTrigger) {
                s.view = actorCameraHeading(actor);
                ++s.pattern;
                s.time = *s.pattern;
                ++s.pattern;
                s.tolerance = *s.pattern;
                s.index = history->index;
                for (++s.pattern; s.time > 0.0f; --s.time) {
                    if (--s.index < 0)
                        s.index = 59;
                    s.sample = history->headings[s.index];
                    if (*s.pattern == NEUTRAL_STICK) {
                        if (s.sample == NEUTRAL_STICK) {
                            ++s.pattern;
                            if (*s.pattern == END_SEQUENCE) {
                                history->matches |= s.mask << s.i;
                                break;
                            }
                        }
                    } else if (s.sample != NEUTRAL_STICK && s.sample != IGNORED_STICK) {
                        s.difference = wrapAngle(s.view - s.sample);
                        s.difference = absoluteValue(wrapAngle(s.difference - actor->rotation.y));
                        s.difference = absoluteValue(wrapAngle(s.difference - *s.pattern));
                        if (s.difference < s.tolerance) {
                            ++s.pattern;
                            if (*s.pattern == END_SEQUENCE) {
                                history->matches |= s.mask << s.i;
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            s.reference = NEUTRAL_STICK;
            s.time = *s.pattern;
            ++s.pattern;
            s.tolerance = *s.pattern;
            s.index = history->index;
            for (++s.pattern; s.time > 0.0f; --s.time) {
                if (--s.index < 0)
                    s.index = 59;
                s.sample = history->headings[s.index];
                if (s.reference == NEUTRAL_STICK) {
                    if (s.sample != NEUTRAL_STICK && s.sample != IGNORED_STICK)
                        s.reference = s.sample;
                } else if (*s.pattern == NEUTRAL_STICK) {
                    if (s.sample == NEUTRAL_STICK) {
                        ++s.pattern;
                        if (*s.pattern == END_SEQUENCE) {
                            history->matches |= s.mask << s.i;
                            break;
                        }
                    }
                } else if (s.sample != NEUTRAL_STICK && s.sample != IGNORED_STICK) {
                    s.difference = wrapAngle(s.sample - s.reference);
                    s.difference = absoluteValue(wrapAngle(s.difference - *s.pattern));
                    if (s.difference < s.tolerance) {
                        ++s.pattern;
                        if (*s.pattern == END_SEQUENCE) {
                            history->matches |= s.mask << s.i;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (++history->index >= 60)
        history->index = 0;
    return history->matches;
}
