#include "enemy_data.h"
#include "stage.h"

// The script pointer skips the archive count. The scan stops on the
// end flag, including when a stored command count disagrees with it.
int nearestScriptPoint(Actor *actor)
{
    float closest = 3.40282e38f;
    EnemyCommand *command;
    int index;
    Vec4 destination;
    int bestIndex = 0;
    float dist;
    index = 0;
    do {
        command = &actor->enemyScripts[actor->scriptIndex][index];
        if (command->flags & HasPosition) {
            destination.x = command->x * 10.0f;
            destination.z = command->z * 10.0f;
            destination.y = 0.0f;
            destination.w = 1.0f;
            dist = horizontalDistanceSquared(&actor->position, &destination);
            if (dist < closest) {
                closest = dist;
                bestIndex = index;
            }
        }
        ++index;
    } while (!(command->flags & EndOfScript));
    return bestIndex;
}

// Callers pass the same surface filters as for triangle traces. This
// stage test ignores them and always passes zero to clipStageLine.
int clipActorPath(Actor *actor, const Vec4 *offset, Vec4 *hit, unsigned mask, unsigned flags)
{
    Vec4 goal, impact, face;
    addDisplacement(&goal, &actor->position, offset);
    goal.w = 1.0f;
    if (clipStageLine(&actor->position, &goal, &impact, &face, 0)) {
        if (hit)
            copyVector(hit, &impact);
        return 1;
    }
    return 0;
}
