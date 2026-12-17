#include "player_camera.h"
#include "camera_control.h"
#include "linkage.h"

DATA_SECTION PlayerCamera *playerCameras[2] = {};
DATA_SECTION unsigned short stageView = 0;

void bindCameraSubject(short player, Actor *subject, int mode, int shot)
{
    PlayerCamera *binding = playerCameras[player];
    if (!binding)
        return;
    if (binding->subject == subject)
        return;
    binding->subject = subject;
    binding->action = subject->action;
    binding->mode = -1;
    binding->flags &= ~LockView;
    subject->cameraMode = mode;
    subject->shotId = shot;
    subject->shotTarget = subject;
    subject->shotSubject = binding->owner;
}

void restoreCameraSubject(short player)
{
    PlayerCamera *binding = playerCameras[player];
    if (!binding)
        return;
    if (binding->subject == binding->owner)
        return;
    binding->subject = binding->owner;
    binding->mode = -1;
    binding->subject->cameraMode = FollowCamera;
    binding->flags &= ~LockView;
}

void lockPlayerView(short player)
{
    if (player >= 2)
        return;
    PlayerCamera *binding = playerCameras[player];
    if (!binding)
        return;
    if (binding->subject != binding->owner)
        return;
    overrideCameraState(player, 2);
    binding->flags |= LockView;
    binding->flags &= ~(ManualLook | WaitWhiteRelease);
}

void unlockPlayerView(short player)
{
    if (player >= 2)
        return;
    PlayerCamera *binding = playerCameras[player];
    if (!binding)
        return;
    if (binding->subject != binding->owner)
        return;
    overrideCameraState(player, 0);
    binding->flags &= ~(LockView | ManualLook | WaitWhiteRelease);
}

unsigned short playerCameraFlags(short player)
{
    if (player >= 2)
        return 0;
    PlayerCamera *binding = playerCameras[player];
    if (!binding)
        return 0;
    return binding->flags;
}

void addPlayerCameraFlags(short player, unsigned short flags)
{
    if (player >= 2)
        return;
    PlayerCamera *binding = playerCameras[player];
    if (!binding)
        return;
    binding->flags |= flags;
}

void refreshPlayerCamera(short player)
{
    if (player >= 2)
        return;
    PlayerCamera *binding = playerCameras[player];
    if (!binding)
        return;
    binding->mode = -1;
}

void updatePlayerView(void *task)
{
    PlayerCamera *binding = (PlayerCamera *)task;
    int next;
    Vec4 start;
    Actor *target, *victim;

    if (missionFlags & 1)
        return;
    // A borrowed viewpoint lasts only for the action that requested it.
    if (binding->owner != binding->subject && binding->subject->action != binding->action) {
        binding->subject = binding->owner;
        binding->mode = -1;
    }

    if (stageView == 2) {
        binding->subject->viewType = 4;
    } else {
        if (stageView == 1)
            binding->subject->viewType = 2;
        else
            binding->subject->viewType = 0;
        if (actorMaterial(binding->subject) >= 13)
            binding->subject->viewType = 3;
    }

    next = (binding->flags & HoldCameraMode) ? binding->mode : binding->subject->cameraMode;
    if (binding->mode != next) {
        overrideCameraState(binding->owner->playerIndex, 0);
        binding->flags &= ~(LockView | ManualLook | WaitWhiteRelease);
    }
    if (binding->flags & ManualLook) {
        if (binding->owner->buttons & WhiteButton) {
            overrideCameraState(binding->owner->playerIndex, 0);
            binding->flags &= ~(LockView | ManualLook);
            binding->flags |= WaitWhiteRelease;
        } else if (binding->owner->stickAxes.axis[0] <= 0 || binding->owner->stickAxes.axis[0] >= 7) {
            overrideCameraState(binding->owner->playerIndex, 0);
            binding->flags &= ~(LockView | ManualLook);
            binding->subject->cameraMode = FollowCamera;
        }
    }
    if ((binding->flags & WaitWhiteRelease) && !(binding->owner->buttons & WhiteButton)) {
        binding->flags &= ~WaitWhiteRelease;
        binding->subject->cameraMode = FollowCamera;
    }

    copyVector(&start, &binding->subject->stagePosition);
    if (!(binding->flags & LockView)) {
        switch (binding->subject->cameraMode) {
        case ShotCamera:
            if (binding->mode != next) {
                switch (binding->subject->shotId) {
                case 8:
                case 9:
                    startCameraShot(binding->owner->playerIndex, binding->subject->shotId, 0,
                                    &binding->subject->position, &binding->subject->position,
                                    &binding->subject->rotation.y, &binding->subject->rotation.y,
                                    &binding->subject->lighting.position);
                    break;
                case 13:
                    target = binding->subject->shotTarget;
                    victim = binding->subject->shotSubject;
                    startCameraShot(binding->owner->playerIndex, binding->subject->shotId, 0,
                                    &target->lighting.position, &victim->lighting.position,
                                    &target->rotation.y, &victim->rotation.y, &target->lighting.position);
                    break;
                default:
                    startCameraShot(binding->owner->playerIndex, binding->subject->shotId, 0,
                                    &binding->subject->shotTarget->position, &binding->subject->shotSubject->position,
                                    &binding->subject->shotTarget->rotation.y, &binding->subject->shotSubject->rotation.y,
                                    &binding->subject->shotTarget->lighting.position);
                    break;
                }
            }
            break;
        default:
            if (binding->subject->flags & 0x2000000)
                start.y = binding->subject->viewHeight;
            if (binding->subject->stateFlags & StateLowStance) {
                start.x -= sine(binding->subject->lighting.rotation.y) * binding->subject->passage.viewDistance;
                start.z -= cosine(binding->subject->lighting.rotation.y) * binding->subject->passage.viewDistance;
                binding->subject->passage.viewX = start.x;
                binding->subject->passage.viewZ = start.z;
            }
            if (binding->mode != next)
                changeCameraMode(binding->owner->playerIndex, next, binding->subject->shotId,
                                 &start, binding->subject->viewHeading, binding->subject->viewType, 0);
            break;
        }
    }

    binding->mode = next;
    updatePlayerCamera(binding->owner->playerIndex, &start, binding->subject->viewHeading,
                       binding->subject->viewType);
}

PlayerCamera *createPlayerCamera(Actor *owner)
{
    PlayerCamera *binding = (PlayerCamera *)createTask(updatePlayerView, 110, sizeof(PlayerCamera), "PLCAM");
    if (binding) {
        binding->alternate = emptyTask;
        binding->group = 17;
        binding->owner = owner;
        binding->subject = binding->owner;
        binding->mode = -1;
        binding->action = 0;
        binding->flags = 0;
    }
    return binding;
}
