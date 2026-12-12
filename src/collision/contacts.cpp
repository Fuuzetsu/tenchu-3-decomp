#include "body_list.h"
#include "linkage.h"

void drawWorldLine(const Vec4 *a, const Vec4 *b, unsigned colorA, unsigned colorB, int blend);

DATA_SECTION int contactLineCount = 0;
DATA_SECTION Vec4 contactLineStarts[16] = {};
DATA_SECTION Vec4 contactLineEnds[16] = {};

enum { SegmentShape = 1, CylinderShape = 2, SphereShape = 3, CompoundCategory = 10008 };
enum { OneWayContact = 1, IgnorePlayerSegment = 2, ContactPriority = 4 };

#define VOLUME(body) &(body)->position, (body)->height, (body)->radius
#define SEGMENT(body) &(body)->segmentStart, &(body)->segmentEnd, (body)->segmentRadius
#define CYLINDERS(a, b) cylindersOverlap(VOLUME(a), VOLUME(b))
#define SPHERE(a, b) sphereOverlapsBody(VOLUME(a), VOLUME(b))
#define BOUNDS(a, b) segmentBoundsOverlap(VOLUME(a), SEGMENT(b))

#define SET_CONTACT(body, other) (body)->contact = (other); (body)->unknown8b = 0
#define SET_SOURCE(body, other, type) (body)->source = (other); (body)->contactType = (type)

#define TEST_PLAYER_SEGMENT(player, target)                                 \
    if ((target)->bodyType && !((target)->collisionFlags & IgnorePlayerSegment) && \
        BOUNDS(target, player)) {                                           \
        SET_CONTACT(player, target);                                        \
        SET_SOURCE(target, player, 1);                                      \
    }

#define RECORD_SOURCE(body, other)                                         \
    (body)->source = (other);                                              \
    if ((other)->collisionFlags & ContactPriority)                          \
        (body)->contactType = 1;                                           \
    else                                                                   \
        (body)->contactType = 2

#define TEST_VOLUME(target, origin, shapeValue, test)                        \
    if ((origin)->shape == (shapeValue) && (test)) {                         \
        RECORD_SOURCE(target, origin);                                       \
        if (!((origin)->collisionFlags & OneWayContact)) {                    \
            SET_CONTACT(origin, target);                                     \
            break;                                                           \
        }                                                                    \
    }

#define TEST_BODY_SEGMENT(target, origin)                                    \
    if ((origin)->shape == SegmentShape && BOUNDS(target, origin)) {          \
        RECORD_SOURCE(target, origin);                                       \
        if (!((origin)->collisionFlags & OneWayContact)) {                    \
            SET_CONTACT(origin, target);                                     \
        }                                                                    \
    }

#define EXCLUDED_TARGET(body) ((body)->category >= 10000 && (body)->category < 20000 && \
                               (body)->category != 10010)

#define TEST_INCOMING(actor, other)                                          \
    if ((actor)->contactType == 1 && (actor)->source)                        \
        continue;                                                            \
    if (EXCLUDED_TARGET(actor))                                              \
        continue;                                                            \
    if ((other)->category == CompoundCategory) {                              \
        if (CYLINDERS(actor, other))                                         \
            checkBodyParts(actor, (CompoundBody *)(other));                  \
        continue;                                                            \
    }                                                                        \
    TEST_VOLUME(actor, other, CylinderShape, CYLINDERS(actor, other));        \
    TEST_VOLUME(actor, other, SphereShape, SPHERE(actor, other))

void detectBodyContacts()
{
    struct {
        CollisionBody *other;
        int end;
        Vec4 delta;
        CollisionResult hit;
        int slot;
        CollisionBody *actor;
        float high, low;
        int j, start, i;
        CollisionBody *player;
    } pass;

    if (contactLineCount) {
        for (pass.i = 0; pass.i < contactLineCount; ++pass.i) {
            if (pass.i >= 16)
                break;
            drawWorldLine(&contactLineStarts[pass.i], &contactLineEnds[pass.i], 0x80000000, 0x801f1f1f, 0);
        }
    }

    pass.other = playerBodies[1];
    if (pass.other) {
        pass.player = playerBodies[0];
        if (pass.player) {
            if (!pass.player->contact && pass.player->shape) {
                TEST_PLAYER_SEGMENT(pass.player, pass.other);
            }
            if (!pass.other->contact && pass.other->shape) {
                TEST_PLAYER_SEGMENT(pass.other, pass.player);
            }
        }
    }

    for (pass.slot = 0; pass.slot < 2; ++pass.slot) {
        pass.player = playerBodies[pass.slot];
        if (!pass.player)
            continue;
        pass.low = pass.player->position.z - playerContactRange;
        pass.high = pass.player->position.z + playerContactRange;

        // A player segment checks the stage before the sorted actor list.
        if (!pass.player->contact && pass.player->shape) {
            copyVector(&stageContact.position, &pass.player->segmentStart);
            subtractPosition(&pass.delta, &pass.player->segmentEnd, &pass.player->segmentStart);
            stageContact.radius = length(&pass.delta);
            if (traceStageLine(&stageContact, &pass.delta, &pass.hit, 0xffffff, 0) && pass.hit.count) {
                copyVector(&stageContact.position, &pass.hit.point);
                SET_CONTACT(pass.player, &stageContact);
            }
        }

        bodySearchRange(&pass.start, &pass.end, pass.player->position.z);
        for (pass.j = pass.start; pass.j < pass.end; ++pass.j) {
            pass.other = actorBodies[pass.j];
            if (pass.other->position.z < pass.low)
                continue;
            if (pass.other->position.z > pass.high)
                break;
            if (!pass.player->contact && pass.player->shape) {
                TEST_PLAYER_SEGMENT(pass.player, pass.other);
            }
            if (!pass.player->source && pass.player->bodyType &&
                !(pass.player->collisionFlags & IgnorePlayerSegment) && pass.other->shape) {
                if (pass.other->category == CompoundCategory) {
                    if (CYLINDERS(pass.player, pass.other))
                        checkBodyParts(pass.player, (CompoundBody *)pass.other);
                    continue;
                }
                if (!pass.other->flags9c) {
                    if (pass.other->shape == SegmentShape) {
                        if (BOUNDS(pass.player, pass.other)) {
                            RECORD_SOURCE(pass.player, pass.other);
                            if (!(pass.other->collisionFlags & OneWayContact)) {
                                SET_CONTACT(pass.other, pass.player);
                            }
                        }
                    } else if (pass.other->shape == SphereShape) {
                        if (SPHERE(pass.player, pass.other)) {
                            SET_SOURCE(pass.player, pass.other, 1);
                            if (!(pass.other->collisionFlags & OneWayContact)) {
                                SET_CONTACT(pass.other, pass.player);
                            }
                        }
                    } else {
                        if (CYLINDERS(pass.player, pass.other)) {
                            SET_SOURCE(pass.player, pass.other, 1);
                            if (!(pass.other->collisionFlags & OneWayContact)) {
                                SET_CONTACT(pass.other, pass.player);
                            }
                        }
                    }
                }
            }
            if (pass.other->category != 20000 && !pass.player->source && !pass.other->source &&
                pass.player->bodyType && pass.other->bodyType && CYLINDERS(pass.player, pass.other)) {
                SET_SOURCE(pass.player, pass.other, 0);
                SET_SOURCE(pass.other, pass.player, 0);
            }
        }
        if (!pass.player->contact && pass.player->shape) {
            for (pass.j = 0; pass.j < secondaryBodyCount; ++pass.j) {
                pass.other = secondaryBodies[pass.j];
                if (pass.other->position.z < pass.low)
                    continue;
                if (pass.other->position.z > pass.high)
                    break;
                TEST_PLAYER_SEGMENT(pass.player, pass.other);
            }
        }
    }

    for (pass.i = 0; pass.i < actorBodyCount; ++pass.i) {
        pass.actor = actorBodies[pass.i];
        pass.low = pass.actor->position.z - actorContactRange;
        pass.high = pass.actor->position.z + actorContactRange;

        // First use this actor's active shape as the source.
        if (pass.actor->shape) {
            for (pass.j = 0; pass.j < actorBodyCount; ++pass.j) {
                pass.other = actorBodies[pass.j];
                if (pass.other != pass.actor &&
                    pass.other->position.z >= pass.low && pass.other->position.z <= pass.high &&
                    (!pass.other->shape || pass.other->bodyType)) {
                    if (EXCLUDED_TARGET(pass.other))
                        continue;
                    if (pass.other->contactType == 1 && pass.other->source)
                        continue;
                    if (pass.actor->category == CompoundCategory) {
                        if (CYLINDERS(pass.actor, pass.other))
                            checkBodyParts(pass.other, (CompoundBody *)pass.actor);
                        continue;
                    }
                    if (!(pass.actor->flags9a & 1)) {
                        TEST_VOLUME(pass.other, pass.actor, CylinderShape, CYLINDERS(pass.actor, pass.other));
                        TEST_VOLUME(pass.other, pass.actor, SphereShape, SPHERE(pass.other, pass.actor));
                        if (pass.actor->flags9c) {
                            TEST_BODY_SEGMENT(pass.other, pass.actor);
                        }
                    } else if (pass.other->flags9c) {
                        TEST_VOLUME(pass.other, pass.actor, CylinderShape, CYLINDERS(pass.actor, pass.other));
                        TEST_VOLUME(pass.other, pass.actor, SphereShape, SPHERE(pass.other, pass.actor));
                        TEST_BODY_SEGMENT(pass.other, pass.actor);
                    }
                }
            }
            for (pass.j = 0; pass.j < secondaryBodyCount; ++pass.j) {
                pass.other = secondaryBodies[pass.j];
                if (pass.other->position.z >= pass.low && pass.other->position.z <= pass.high) {
                    TEST_VOLUME(pass.other, pass.actor, CylinderShape, CYLINDERS(pass.actor, pass.other));
                    TEST_VOLUME(pass.other, pass.actor, SphereShape, SPHERE(pass.other, pass.actor));
                }
            }
        }

        // Now look for an incoming shape or a passive body overlap.
        for (pass.j = 0; pass.j < actorBodyCount; ++pass.j) {
            pass.other = actorBodies[pass.j];
            if (pass.other != pass.actor && !pass.other->source &&
                pass.other->position.z >= pass.low && pass.other->position.z <= pass.high) {
                if (pass.other->shape) {
                    if (!(pass.other->flags9a & 1)) {
                        TEST_INCOMING(pass.actor, pass.other);
                        if (pass.actor->flags9c) {
                            TEST_BODY_SEGMENT(pass.actor, pass.other);
                        }
                    } else {
                        if (pass.actor->flags9c) {
                            TEST_INCOMING(pass.actor, pass.other);
                            TEST_BODY_SEGMENT(pass.actor, pass.other);
                        }
                        continue;
                    }
                }
                if (!pass.actor->source && !pass.other->source) {
                    if (pass.actor->category >= 10000 && pass.actor->category < 29999 &&
                        pass.other->category >= 10000 && pass.other->category < 29999)
                        continue;
                    if (CYLINDERS(pass.actor, pass.other)) {
                        SET_SOURCE(pass.actor, pass.other, 0);
                        SET_SOURCE(pass.other, pass.actor, 0);
                    }
                }
            }
        }
    }
}
