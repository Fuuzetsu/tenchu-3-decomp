#include "actor_commands.h"
#include "character.h"
#include "enemy.h"
#include "item_use.h"
#include <cassert>
#include <initializer_list>

unsigned heldButtons[2], recentButtons[2], controlLocks;
unsigned short activeSkills[2];
float stickHeading[2];

static Actor actor;
static ActorAttachment attachment;
static ActorType type;
static ActorAction actions[100];
static DirectionHistory history;
static Camera view;
static Camera *camera = &view;
static int selections;

void standByAction(Actor *) {}
void setActorAction(Actor *owner, int action)
{
    assert(owner == &actor);
    actor.action = action;
    ++selections;
}

static void digital()
{
    const unsigned directions[] = {Up, Down, Left, Right};
    const int normal[] = {19, 20, 21, 22};
    const int wall[] = {64, 65, 66, 67};
    for (int i = 0; i < 4; ++i) {
        for (int state : {0, 2, 8}) {
            actor.stateFlags = state;
            actor.buttons = directions[i];
            initActorInput(&actor.inputHistory, enemyPatterns);
            actor.inputHistory.index = 62;
            heldButtons[0] = directions[i] | RightTrigger;
            heldButtons[1] = 0;
            assert(!readActorInput(&actor, 1));
            heldButtons[0] = 0;
            assert(!readActorInput(&actor, 1) && !actor.inputHistory.index);
            heldButtons[0] = directions[i];
            assert(readActorInput(&actor, 1) && actor.action == (state ? wall[i] : normal[i]));
        }
    }
    initActorInput(&actor.inputHistory, enemyPatterns);
    actor.stateFlags = 0;
    actor.buttons = Down;
    recentButtons[0] = ButtonX | ButtonA;
    heldButtons[0] = Down;
    actor.flags = 32;
    assert(!readActorInput(&actor, 1) && actor.queuedInput == 4);
    actor.flags = 0;
    assert(readActorInput(&actor, 1) && actor.action == 58);
    recentButtons[0] = ButtonA;
    heldButtons[0] = Up;
    actor.buttons = Up;
    assert(readActorInput(&actor, 0) && actor.action == 36);

    // A mismatch consumes time without rewinding the sequence.
    recentButtons[0] = 0;
    for (int gap : {11, 12}) {
        initActorInput(&actor.inputHistory, enemyPatterns);
        assert(!readActorInput(&actor, 0));
        heldButtons[0] = 0;
        assert(!readActorInput(&actor, 0));
        heldButtons[0] = Start;
        for (int i = 0; i < gap; ++i)
            assert(!readActorInput(&actor, 0));
        heldButtons[0] = Up;
        assert(readActorInput(&actor, 0) == (gap == 11));
    }
}

static void prepare(std::initializer_list<float> headings)
{
    initDirections(&history, alternateDirections);
    actor.stateFlags = actor.buttons = 0;
    actor.recentButtons = ButtonX;
    actor.stickHeading = 1.2f;
    actor.stickSpeed = 2;
    actor.lighting.rotation.y = -1;
    int i = 60;
    for (float heading : headings)
        history.headings[--i] = heading;
    selections = 0;
}

static void analogue()
{
    const float pi = 3.1415927f, neutral = 2 * pi;
    actor.playerIndex = 1;
    actor.type = &type;
    actor.attachment = &attachment;
    actor.directions = &history;
    actor.cameraSlot = &camera;
    type.actions = actions;
    prepare({0, pi / 2, pi, -pi / 2});
    assert(readDirectionInput(&actor, 1) && actor.queuedInput == 1);
    assert(selections == 2 && actor.action == 58 && actor.lighting.rotation.y == 1.2f);
    prepare({0, -pi / 2, pi, pi / 2});
    actor.buttons = RightTrigger;
    assert(readDirectionInput(&actor, 1) && actor.queuedInput == 2);
    assert(selections == 2 && actor.lighting.rotation.y == -1);
    prepare({0, pi / 2, pi, -pi / 2});
    attachment.id = 5;
    assert(!readDirectionInput(&actor, 1) && actor.queuedInput == 1);
    attachment.id = 0;
    prepare({0, neutral, 0});
    actions[59] = standByAction;
    assert(!readDirectionInput(&actor, 1) && actor.queuedInput == 4);
    actions[59] = 0;
    prepare({neutral, 0});
    history.index = 59;
    history.headings[59] = neutral;
    history.headings[58] = neutral;
    history.headings[57] = 0;
    stickHeading[1] = 0;
    stickHeading[0] = 1;
    assert(!readDirectionInput(&actor, 1) && !history.index);
    assert(readDirectionInput(&actor, 1) && actor.action == 59 && actor.queuedInput == 4);

    // The ordinary equipment group begins with a null entry and ends
    // the scan even though slot 10 still points at a valid pattern.
    prepare({0, neutral, 0});
    history.patterns = standardDirections;
    assert(!readDirectionInput(&actor, 1) && !actor.queuedInput);
    prepare({0, neutral, 0});
    actor.buttons = WhiteButton;
    assert(!readDirectionInput(&actor, 1) && actor.queuedInput == 4);
    controlLocks = 2;
    assert(!readDirectionInput(&actor, 1) && !actor.queuedInput && history.index == 1);
    controlLocks = 0;
    prepare({pi, neutral, 0, neutral});
    actor.buttons = RightTrigger;
    assert(!readDirectionInput(&actor, 1) && actor.queuedInput == 8);
    activeSkills[1] = NinjaMindControl;
    prepare({pi, neutral, 0, neutral});
    actor.buttons = RightTrigger;
    assert(readDirectionInput(&actor, 1) && actor.action == 56);
    prepare({0, neutral, 0, neutral});
    actor.buttons = RightTrigger;
    assert(readDirectionInput(&actor, 1) && actor.action == 59 && actor.queuedInput == 20);
    assert(actor.lighting.rotation.y == -1);
    view.angles.y = 1;
    assert(actorCameraHeading(&actor) == 1);
    view.target.x = 1;
    assert(actorCameraHeading(&actor) == pi / 2);
}

int main()
{
    digital();
    analogue();
}
