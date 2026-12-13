#include "joint_flames.h"
#include "linkage.h"

DATA_SECTION short burningJoints[11] = {20, 12, 14, 15, 16, 18, 19, 23, 24, 28, 29};
DATA_SECTION short warpJoints[11] = {20, 12, 14, 15, 16, 18, 19, 23, 24, 28, 29};

#define JOINTS burningJoints
#define RESET resetBurningParticle
#define MOVE moveBurningParticle
#define UPDATE updateBurning
#define DRAW drawBurning
#include "joint_flames.inl"

#define WARP
#define JOINTS warpJoints
#define RESET resetWarpParticle
#define MOVE moveWarpParticle
#define UPDATE updateKWarp
#define DRAW drawKWarp
#include "joint_flames.inl"
