#include "wall_cling.h"
#include "stage_control.h"
#include "screen.h"

void chooseWallAnimation(Actor *actor)
{
    WallCling *wall = &actor->wall;
    float angle = wrapAngle(actor->lighting.rotation.y + 3.1415927f - wall->heading);
    if (angle > -0.5235988f && 0.5235988f > angle) {
        wall->animation = 146;
        wall->direction = 0;
        wall->turn = 3.1415927f;
    } else if (angle > -2.6179938f && -0.5235988f >= angle) {
        wall->animation = 148;
        wall->direction = 2;
        wall->turn = 1.5707964f;
    } else if (angle >= 0.5235988f && 2.6179938f > angle) {
        wall->animation = 147;
        wall->direction = 1;
        wall->turn = -1.5707964f;
    } else {
        wall->animation = 146;
        wall->direction = 0;
        wall->turn = 3.1415927f;
    }
}

int checkStageAlignment(Actor *actor)
{
    struct {
        Vec4 center;
        WallCling *wall;
        float difference;
        float heading[8];
        float unused[4];
    } s;
    s.wall = &actor->wall;
    s.unused[0] = 3.1415927f;
    s.unused[1] = 0;
    s.unused[2] = -1.5707964f;
    s.unused[3] = 1.5707964f;
    s.heading[0] = -1.5707964f;
    s.heading[1] = 1.5707964f;
    s.heading[2] = 3.1415927f;
    s.heading[3] = 0;
    s.heading[4] = 0;
    s.heading[5] = 0;
    s.heading[6] = 3.1415927f;
    s.heading[7] = -1.5707964f;
    switch (currentStage) {
    case 0: case 1: case 2: case 3: case 4: case 6: case 16: case 17: case 28: case 29:
        switch (s.wall->alignmentPhase) {
        case 0:
            s.wall->alignmentTime = 0;
            ++s.wall->alignmentPhase;
        case 1:
            s.wall->box = queryStageBox(&s.center);
            if ((s.wall->box >= 2 && s.wall->box <= 5) || (s.wall->box >= 8 && s.wall->box <= 9)) {
                ++s.wall->alignmentPhase;
                return 1;
            }
            break;
        case 2:
            s.wall->box = queryStageBox(&s.center);
            if ((s.wall->box >= 2 && s.wall->box <= 5) || (s.wall->box >= 8 && s.wall->box <= 9)) {
                s.wall->heading = s.heading[s.wall->box - 2];
                s.difference = wrapAngle(actor->lighting.rotation.y - s.wall->heading);
                if (s.difference > -0.7853982f && 0.7853982f > s.difference) {
                    ++s.wall->alignmentTime;
                    if (s.wall->alignmentTime > (gameFlags & Timing50Hz ? 2 : 3)) {
                        actor->lighting.rotation.y = s.wall->heading;
                        actor->routeTarget.y = s.wall->heading;
                        s.wall->alignmentPhase = 3;
                        zeroVector(&actor->routeTarget);
                        if (actor->lighting.rotation.y == 0 || actor->lighting.rotation.y == 3.1415927f)
                            actor->routeTarget.x = s.center.x - actor->stagePosition.x;
                        if (actor->lighting.rotation.y == -1.5707964f || actor->lighting.rotation.y == 1.5707964f)
                            actor->routeTarget.z = s.center.z - actor->stagePosition.z;
                        return 2;
                    }
                }
                return 1;
            }
            s.wall->alignmentPhase = 0;
            break;
        case 3:
            return 2;
        }
    }
    return 0;
}
