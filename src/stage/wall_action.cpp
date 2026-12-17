#include "wall_cling.h"
#include "camera_control.h"
#include "character.h"
#include "continue.h"
#include "item_manager.h"
#include "item_use.h"
#include "model.h"
#include "stage_control.h"

enum WallState {
    OnWall, SlideFirst, SlideSecond, PeekFirst, PeekSecond,
    EnterPassage, WaitForBlend, WaitForPassage, FaceOtherSide,
    StartCall = 20, PlayCall, FinishCall, ResumeAfterCall,
    RaiseCloth = 30, Hide, StayHidden, LowerCloth, FoldCloth, LeaveCover, ResumeAfterCover
};

// The same transitions are inlined at each edge and camera change.
#define FACE_CENTER()                 \
    work->direction = 0;              \
    work->animation = 146;            \
    work->turn = 3.1415927f;          \
    work->viewDelay = 30

#define FACE_FIRST()                  \
    work->direction = 1;              \
    work->turn = -1.5707964f;         \
    work->animation = 147;            \
    work->viewDelay = 30

#define FACE_SECOND()                 \
    work->direction = 2;              \
    work->animation = 148;            \
    work->turn = 1.5707964f;          \
    work->viewDelay = 30

#define TURN_FROM_CAMERA()                                  \
    switch (actor->cameraMode) {                            \
    case 22: case 23: case 27: case 28: case 32: case 33:    \
        FACE_CENTER();                                      \
        break;                                              \
    case 24: case 29: case 34:                              \
        FACE_FIRST();                                       \
        break;                                              \
    case 25: case 30: case 35:                              \
        FACE_SECOND();                                      \
    }                                                       \
    actor->cameraMode = settings->centerCamera

#define TEST_STICK(angle)                                                   \
    heading = wrapAngle(actor->lighting.rotation.y + settings->angle);       \
    inputDelta = wrapAngle(actor->stickHeading - heading);                   \
    heading = !actor->stickSpeed ? 3.1415927f : absoluteValue(inputDelta)

#define SLIDE_ALONG_WALL(camera, angle, edge, events)                       \
    if (!work->ahead && work->missingFrames >= 3) {                         \
        actor->cameraMode = settings->camera;                               \
        work->ahead = 1;                                                    \
    }                                                                       \
    if (work->edgeDelay >= 3) {                                             \
        if (actor->animation == 150)                                        \
            playActorAnimation(actor, 148, 8);                              \
        else                                                                \
            playActorAnimation(actor, 147, 8);                              \
        actor->cameraMode = settings->camera;                               \
        work->state = edge;                                                 \
        break;                                                              \
    }                                                                       \
    TEST_STICK(angle);                                                      \
    if (heading > 1.2217305f) {                                             \
        switch (actor->cameraMode) {                                        \
        case 22: case 27: case 32:                                          \
            playActorAnimation(actor, 148, 8);                              \
            break;                                                          \
        case 23: case 28: case 33:                                          \
            playActorAnimation(actor, 147, 8);                              \
            break;                                                          \
        default:                                                            \
            playActorAnimation(actor, work->animation, 8);                  \
        }                                                                   \
        work->state = OnWall;                                               \
        break;                                                              \
    }                                                                       \
    playFrameEvents(actor, events);                                         \
    heading = wrapAngle(actor->lighting.rotation.y + settings->angle);       \
    addActorMovement(actor, heading, 1.5f)

#define CLOTH_EVENTS(first, second)                                         \
    switch (actor->type->character) {                                        \
    default: actor->events = first; break;                                  \
    case Ayame: actor->events = second;                                     \
    }

#define REVEAL_ACTOR()                                                      \
    playFrameEvents(actor, actor->events);                                  \
    if (actor->lighting.frame > 6)                                          \
        actor->stateFlags &= ~StateWallCamouflage;                          \
    if (actor->type->character == Ayame) {                                  \
        if (actor->lighting.frame > 8) {                                    \
            actor->lighting.instance->setCloth(0);                          \
            actor->lighting.renderFlags &= ~0x80000000;                     \
        }                                                                   \
    } else {                                                                \
        if (actor->lighting.frame > 10) {                                   \
            actor->lighting.instance->setCloth(0);                          \
            actor->lighting.renderFlags &= ~0x80000000;                     \
        }                                                                   \
    }

void wallClingAction(Actor *actor)
{
    WallView *settings;
    WallCling *work = &actor->wall;
    float inputDelta, heading;
    short blendTime;
    ActionBlend *blends;

    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags &= ~2;
        actor->flags &= ~0x60;
        actor->flags |= 0x100;
        actor->lighting.motionFlags &= ~1;
        chooseWallAnimation(actor);
        playActorAnimation(actor, work->animation, 12);
        work->entryHeading = actor->lighting.rotation.y;
        actor->turnStep = wrapAngle(actor->lighting.rotation.y - work->heading) / 12;
        actor->alignTime = 12;
        actor->viewHeading = turnHeading(work->heading, work->turn);
        actor->cameraMode = wallViews[work->direction].centerCamera;
        work->edgeDelay = 0;
        ++actor->phase;
        actor->phaseFrame = 0;
        work->missingFrames = 0;
        work->alignmentTime = 0;
        work->state = OnWall;
        work->ahead = 1;
        work->viewDelay = 0;
        work->lastDirection = work->direction;
        return;
    case 1:
        if (actor->alignTime-- > 0) {
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, -actor->turnStep);
        } else {
            actor->lighting.rotation.y = work->heading;
            actor->stateFlags |= StateOnWall;
            ++actor->phase;
        }
        return;
    case 2:
        actor->viewHeading = turnHeading(work->heading, work->turn);
        settings = &wallViews[work->direction];
        if (work->state < EnterPassage && checkStageZone())
            work->state = EnterPassage;
        switch (work->state) {
        case OnWall:
            if (actor->stickSpeed > 0) {
                TEST_STICK(firstAngle);
                if (1.2217305f >= heading) {
                    playActorAnimation(actor, settings->firstMove, 8);
                    TURN_FROM_CAMERA();
                    work->missingFrames = 0;
                    work->state = SlideFirst;
                    break;
                }
                TEST_STICK(secondAngle);
                if (1.2217305f >= heading) {
                    playActorAnimation(actor, settings->secondMove, 8);
                    TURN_FROM_CAMERA();
                    work->missingFrames = 0;
                    work->state = SlideSecond;
                    break;
                }
            }
            if (work->direction != work->lastDirection) {
                work->lastDirection = work->direction;
                actor->cameraMode = settings->centerCamera;
                if (actor->animation != work->animation)
                    playActorAnimation(actor, work->animation, 8);
            }
            break;
        case SlideFirst:
            SLIDE_ALONG_WALL(firstCamera, firstAngle, PeekFirst, wallStepA);
            break;
        case SlideSecond:
            SLIDE_ALONG_WALL(secondCamera, secondAngle, PeekSecond, wallStepB);
            break;
        case PeekFirst:
            if (actor->stickSpeed > 0) {
                TEST_STICK(secondAngle);
                if (1.2217305f >= heading) {
                    playActorAnimation(actor, settings->secondMove, 8);
                    TURN_FROM_CAMERA();
                    work->edgeDelay = 0;
                    work->state = SlideSecond;
                    return;
                }
            }
            break;
        case PeekSecond:
            if (actor->stickSpeed > 0) {
                TEST_STICK(firstAngle);
                if (1.2217305f >= heading) {
                    playActorAnimation(actor, settings->firstMove, 8);
                    TURN_FROM_CAMERA();
                    work->edgeDelay = 0;
                    work->state = SlideFirst;
                    return;
                }
            }
            break;

        case EnterPassage:
            playActorAnimation(actor, 146, 8);
            FACE_CENTER();
            actor->flags |= ActorInEvent;
            actor->combatFlags |= 64;
            ++work->state;
            return;
        case WaitForBlend:
            if (!(actor->flags & AnimationBlending)) {
                stageEffectFlags |= 0x80000000;
                ++work->state;
            }
            return;
        case WaitForPassage:
            if (!(stageEffectFlags & 0x80000000)) {
                actor->flags &= ~ActorInEvent;
                actor->combatFlags &= ~64;
                work->entryHeading = actor->lighting.rotation.y;
                actor->turnStep = 0;
                changeCameraMode(0, 0, 0, &actor->lighting.position,
                                 wrapAngle(actor->lighting.rotation.y + 3.1415927f), 0, 1);
                work->heading = wrapAngle(work->heading + 3.1415927f);
                work->targetHeading = work->heading;
                actor->viewHeading = turnHeading(work->heading, work->turn);
                work->direction = 0;
                work->lastDirection = 0;
                ++work->state;
            }
            return;
        case FaceOtherSide:
            if (actor->buttons & LeftTrigger) {
                refreshPlayerCamera(actor->playerIndex);
                actor->cameraMode = 21;
            }
            work->state = OnWall;
            return;

        case StartCall:
            playActorAnimation(actor, 129, 4);
            ++work->state;
            return;
        case PlayCall:
            if (actor->lighting.frame > 32) {
                playItemAlert(actor, actor->playerIndex);
                ++work->state;
                return;
            }
            if (!(actor->buttons & LeftTrigger)) {
                work->state = ResumeAfterCall;
                return;
            }
        case FinishCall:
            if (actor->flags & AnimationEnded)
                work->state = ResumeAfterCall;
            return;
        case ResumeAfterCall:
            playActorAnimation(actor, actor->itemMotion.resumeAnimation, 4);
            work->state = actor->itemMotion.resumeState;
            return;

        case RaiseCloth:
            actor->usingCamouflage = 1;
            playActorAnimation(actor, 233, 4);
            CLOTH_EVENTS(rikimaruHide, ayameHide);
            ++work->state;
            return;
        case Hide:
            playFrameEvents(actor, actor->events);
            if (actor->type->character == Ayame) {
                if (actor->lighting.frame > 53) {
                    actor->lighting.instance->setCloth(1);
                    actor->lighting.renderFlags |= 0x80000000;
                    actor->fadeTimer = 0;
                }
            } else {
                if (actor->lighting.frame > 78) {
                    actor->lighting.instance->setCloth(1);
                    actor->lighting.renderFlags |= 0x80000000;
                    actor->fadeTimer = 0;
                }
            }
            if (actor->lighting.frame > 115)
                actor->stateFlags |= StateWallCamouflage;
            if (actor->flags & AnimationEnded) {
                playActorAnimation(actor, 234, 0);
                ++work->state;
            }
            return;
        case StayHidden:
            if (!(actor->buttons & LeftTrigger)) {
                playActorAnimation(actor, 235, 4);
                CLOTH_EVENTS(rikimaruReveal, ayameReveal);
                work->state = LeaveCover;
                return;
            }
            if (actor->pressedButtons & LeftThumb) {
                playActorAnimation(actor, 235, 4);
                CLOTH_EVENTS(rikimaruReveal, ayameReveal);
                work->state = LowerCloth;
                return;
            }
            break;
        case LowerCloth:
            REVEAL_ACTOR();
            if (actor->flags & AnimationEnded) {
                playActorAnimation(actor, 236, 4);
                work->state = FoldCloth;
            }
            return;
        case FoldCloth:
            if (actor->flags & AnimationEnded)
                work->state = ResumeAfterCover;
            return;
        case LeaveCover:
            REVEAL_ACTOR();
            if (actor->flags & AnimationEnded)
                work->state = ResumeAfterCover;
            return;
        case ResumeAfterCover:
            actor->usingCamouflage = 0;
            playActorAnimation(actor, actor->itemMotion.resumeAnimation, 4);
            work->state = actor->itemMotion.resumeState;
            return;
        }

        switch (actor->cameraMode) {
        case 25:
            if (actor->stickAxes.axis[0] <= 0)
                actor->cameraMode = 23;
            break;
        case 30:
            if (actor->stickAxes.axis[0] <= 0)
                actor->cameraMode = 28;
            break;
        case 32:
            if (actor->stickAxes.axis[0] <= 0)
                actor->cameraMode = 34;
            break;
        case 23:
            if (actor->stickAxes.axis[0] >= 7)
                actor->cameraMode = 25;
            break;
        case 28:
            if (actor->stickAxes.axis[0] >= 7)
                actor->cameraMode = 30;
            break;
        case 34:
            if (actor->stickAxes.axis[0] >= 7)
                actor->cameraMode = 32;
            break;
        case 22:
            if (actor->stickAxes.axis[0] <= 0)
                actor->cameraMode = 24;
            break;
        case 27:
            if (actor->stickAxes.axis[0] <= 0)
                actor->cameraMode = 29;
            break;
        case 35:
            if (actor->stickAxes.axis[0] <= 0)
                actor->cameraMode = 33;
            break;
        case 24:
            if (actor->stickAxes.axis[0] >= 7)
                actor->cameraMode = 22;
            break;
        case 29:
            if (actor->stickAxes.axis[0] >= 7)
                actor->cameraMode = 27;
            break;
        case 33:
            if (actor->stickAxes.axis[0] >= 7)
                actor->cameraMode = 35;
            break;
        default:
            if ((work->viewDelay <= 0 && work->state < PeekFirst) ||
                (work->viewDelay <= 0 && work->state == StayHidden)) {
                if (actor->stickAxes.axis[0] <= 0) {
                    switch (work->direction) {
                    case 0:
                        FACE_FIRST();
                        break;
                    case 2:
                        FACE_CENTER();
                    }
                } else if (actor->stickAxes.axis[0] >= 7) {
                    switch (work->direction) {
                    case 0:
                        FACE_SECOND();
                        break;
                    case 1:
                        FACE_CENTER();
                    }
                }
            } else {
                --work->viewDelay;
            }
        }
        if (work->state == StayHidden)
            return;
        break;
    case 3:
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, actor->turnStep);
        if (actor->alignTime++ >= 12) {
            actor->lighting.rotation.y = work->entryHeading;
            actor->stateFlags &= ~StateOnWall;
            actor->flags &= ~0x100;
            actor->cameraMode = 0;
            setActorAction(actor, actor->combatFlags & 0x8000 ? 0 : 3);
        }
        return;
    }

    if (!(actor->buttons & LeftTrigger)) {
        blends = &actor->actionBlends[55];
        blendTime = actor->combatFlags & 0x8000 ? blends->alternate : blends->normal;
        playActorAnimation(actor, 0, blendTime);
        actor->stateFlags &= ~StateOnWall;
        actor->phase = 3;
        return;
    }
    if (actor->recentButtons & ButtonA) {
        heading = actor->jumpHeading;
        if (heading > -0.7853982f && 0.7853982f > heading)
            setActorAction(actor, 65);
        else if (heading >= 0.7853982f && 2.3561945f > heading)
            setActorAction(actor, 67);
        else if (heading > -2.3561945f && -0.7853982f >= heading)
            setActorAction(actor, 66);
        else
            setActorAction(actor, 64);
        return;
    }
    if (actor->phase >= 2) {
        if (wantsWallCamouflage(actor)) {
            actor->itemMotion.resumeAnimation = actor->animation;
            actor->itemMotion.resumeState = work->state;
            work->state = RaiseCloth;
            return;
        }
        if (wantsAnimalCall(actor)) {
            actor->itemMotion.resumeAnimation = actor->animation;
            actor->itemMotion.resumeState = work->state;
            work->state = StartCall;
            return;
        }
        settings = &wallViews[work->direction];
        if (actor->cameraMode != settings->centerCamera && (actor->recentButtons & ButtonY)) {
            if (actor->cameraMode == settings->firstCamera) {
                actor->itemMotion.animation = settings->firstItem;
                actor->itemMotion.resumeAnimation = actor->animation;
                actor->itemMotion.side = settings->firstSide;
            } else {
                actor->itemMotion.animation = settings->secondItem;
                actor->itemMotion.resumeAnimation = actor->animation;
                actor->itemMotion.side = settings->secondSide;
            }
            actor->itemMotion.resumeAction = 63;
            actor->itemMotion.resumeState = 2;
            if (useActorItem(actor))
                return;
        }
        if (actor->stickSpeed > 0) {
            heading = wrapAngle(actor->lighting.rotation.y + settings->pushAngle);
            inputDelta = wrapAngle(actor->stickHeading - heading);
            heading = absoluteValue(inputDelta);
            if (0.69813174f > heading) {
                ++work->alignmentTime;
                if (work->alignmentTime > 20) {
                    addActorMovement(actor, actor->lighting.rotation.y, 20);
                    playActorAnimation(actor, 135, 4);
                    setActorAction(actor, 16);
                    actor->lighting.rotation.y = actor->viewHeading;
                    actor->flags &= ~0x100;
                    actor->stateFlags &= ~StateOnWall;
                }
            }
        }
    }
}
