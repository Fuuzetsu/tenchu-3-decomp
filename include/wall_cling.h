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
