#include "enemy_behavior.h"
#include "item_manager.h"
#include "item_use.h"

int findNearbyFallen(Vec4 *out, Actor *actor)
{
    struct {
        Actor *fallen;
        float nearest;
        float *distances;
        int found;
        Actor **bodies;
        int count, selected, i;
    } s;
    s.fallen = 0;
    s.bodies = 0;
    s.found = 0;
    s.nearest = actor->type->sightRange * actor->type->sightRange;
    s.count = findFallenActors(&s.bodies, &s.distances, actor, s.nearest);
    s.selected = 0;
    for (s.i = 0; s.i < s.count; ++s.i) {
        int eligible = 0;
        s.fallen = *s.bodies++;
        // Type 67 only notices its own kind. The rejection mask shares
        // one bit between every 32 actor indices.
        if (!((1u << (s.fallen->actorIndex & 31)) & actor->noticedFallen)) {
            if (actor->type->character == 67) {
                if (s.fallen->type->character == 67)
                    eligible = 1;
                else
                    actor->noticedFallen |= 1u << (s.fallen->actorIndex & 31);
            } else {
                if (s.fallen->type->character != 67)
                    eligible = 1;
                else
                    actor->noticedFallen |= 1u << (s.fallen->actorIndex & 31);
            }
            if (eligible && 100.0f > absoluteValue(s.fallen->position.y - actor->position.y) &&
                s.nearest > *s.distances && facingObject(actor, s.fallen, 1.5707964f) &&
                canSeeObject(actor, s.fallen)) {
                copyVector(out, &s.fallen->position);
                s.selected = s.fallen->actorIndex & 31;
                s.nearest = *s.distances;
                s.found = 1;
            }
        }
        ++s.distances;
    }
    if (s.found)
        actor->noticedFallen |= 1u << s.selected;
    return s.found;
}

int useEnemyItem(Actor *actor)
{
    if (itemManager->usesThisFrame >= 6)
        return 0;
    if (consumeItem(actor->enemyItemCode, &actor->bag)) {
        if (startItemAction(actor, actor->enemyItemCode)) {
            ++itemManager->usesThisFrame;
            return 1;
        }
    }
    return 0;
}
