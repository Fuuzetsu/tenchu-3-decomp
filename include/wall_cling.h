#pragma once

#include "actor_movement.h"

enum WallSource { NoWall, TerrainWall, TriangleWall };

int checkStageAlignment(Actor *actor);
void chooseWallAnimation(Actor *actor);
int reachesTerrain(const Vec4 *start, const Vec4 *direction, float distance, Vec4 *point);
int findTerrainWall(Actor *actor, const Vec4 *direction, Vec4 *point, Vec4 *normal, float distance);
int probeWallDistance(Actor *actor, CollisionResult *hit, Vec4 *point, const Vec4 *direction,
                      float distance, float *travel);
int crossesTerrainWall(Actor *actor, Vec4 *point, const Vec4 *direction, float distance);
int probeWallNormal(Actor *actor, CollisionResult *hit, Vec4 *point, Vec4 *normal,
                    const Vec4 *direction, float distance);
int clipActorStep(Actor *actor, const Vec4 *start, Vec4 *delta);

struct WallView {
    float left, right, facing;
    int firstMove, secondMove;
    float firstAngle, secondAngle, pushAngle;
    int centerCamera, firstCamera, secondCamera;
    int firstItem, secondItem, firstSide, secondSide;
};

extern WallView wallViews[3];
extern ActorFrameEvent wallStepA[], wallStepB[];
extern ActorFrameEvent rikimaruHide[], ayameHide[], rikimaruReveal[], ayameReveal[];
int wantsAnimalCall(Actor *actor);
int wantsWallCamouflage(Actor *actor);
void wallClingAction(Actor *actor);

extern ActorFrameEvent wallJumpEvents[], wallJumpBackEvents[], wallJumpLeftEvents[], wallJumpRightEvents[];
void advanceWallJump(Actor *actor, int animation);
void wallJumpAction(Actor *actor);
void wallJumpBackAction(Actor *actor);
void wallJumpLeftAction(Actor *actor);
void wallJumpRightAction(Actor *actor);
