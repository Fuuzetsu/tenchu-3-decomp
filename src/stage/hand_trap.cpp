#include "trap_hands.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION Vec4 handZones[2] = {
    {7470, -300, -14986, 240}, {8693, -300, -14063, 150}
};

signed char handAreaActive()
{
    return areaIsActive(handZones, 0);
}

int triggerHandTrap(HandTrap *trap)
{
    Actor *player = playerActors[0];
    int i;
    if (trap->flags & TrapHolding)
        return 1;
    if (player->stateFlags & 0x1098e80)
        return 0;
    for (i = 0; i < 2; ++i) {
        float distance = horizontalDistanceSquared(&handZones[i], &player->stagePosition);
        if (handZones[i].w * handZones[i].w > distance)
            return 1;
    }
    return 0;
}

void releaseHandTrap(void *data)
{
    HandTrap *current = (HandTrap *)data;
    int i;
    TrapHand *hand;
    switch (current->phase) {
    case 0:
        current->alternate = 0;
        for (i = 0; i < 3; ++i) {
            hand = &current->hands[i];
            unregisterHand(hand);
        }
        ++current->phase;
        break;
    case 1:
        for (i = 0; i < 3; ++i) {
            hand = &current->hands[i];
            releaseActorModel(&hand->lighting);
        }
        destroyTask((Task *)data);
    }
}

void redrawHandTrap(void *data)
{
    HandTrap *current = (HandTrap *)data;
    int i;
    TrapHand *hand;
    for (i = 0; i < 3; ++i) {
        hand = &current->hands[i];
        if (hand->lighting.flags & 0x20000)
            drawActorModel(&hand->lighting, 0x3002);
        else
            drawActorModel(&hand->lighting, 2);
    }
}

void waitForHandTrap(void *data)
{
    HandTrap *manager = (HandTrap *)data;
    Actor *player = playerActors[0];
    if ((stageSignals & EndStage) || !player) {
        manager->update = releaseHandTrap;
        manager->phase = 0;
        releaseHandTrap(data);
        return;
    }
    if (handAreaActive())
        manager->update = updateHandTrap;
}

extern void prepareHandTrap();

void updateHandTrap(void *data)
{
    HandTrap *manager = (HandTrap *)data;
    Actor *player = playerActors[0];
    int index;
    TrapHand *arm;
    if ((stageSignals & EndStage) || !player) {
        manager->update = releaseHandTrap;
        manager->phase = 0;
        releaseHandTrap(data);
        return;
    }
    switch (manager->phase) {
    case 0:
        for (index = 0; index < 3; ++index) {
            arm = &manager->hands[index];
            if (!(arm->flags & HandLoaded))
                break;
        }
        if (index == 3) {
            manager->alternate = redrawHandTrap;
            manager->phase = 10;
        }
        break;
    case 10:
        if (!handAreaActive()) {
            for (index = 0; index < 3; ++index) {
                arm = &manager->hands[index];
                if (arm->flags & HandActive)
                    break;
            }
            if (index == 3) {
                manager->update = waitForHandTrap;
                return;
            }
        }
        prepareHandTrap();
        if (manager->flags & TrapCooling) {
            if (0 > manager->cooldown)
                manager->flags &= ~TrapCooling;
            else
                manager->cooldown -= gameFlags & Timing50Hz ? 1.2f : 1.0f;
        } else {
            switch (triggerHandTrap(manager)) {
            case 1:
                if (0 >= manager->delay) {
                    for (index = 0; index < 3; ++index) {
                        arm = &manager->hands[index];
                        if (!(arm->flags & HandActive)) {
                            if (manager->flags & TrapHolding) {
                                arm->update = joinGrip;
                                manager->delay = 8;
                            } else {
                                arm->update = reachForPlayer;
                                manager->delay = randomUnit() * 10 + 24;
                            }
                            arm->phase = 0;
                            arm->flags |= HandActive;
                            break;
                        }
                    }
                } else {
                    manager->delay -= gameFlags & Timing50Hz ? 1.2f : 1.0f;
                }
            }
        }
    }
    for (index = 0; index < 3; ++index) {
        arm = &manager->hands[index];
        arm->update(arm);
    }
}

HandTrap *startHandTrap()
{
    HandTrap *current;
    int i;
    TrapHand *hand;
    current = (HandTrap *)createTask(updateHandTrap, 9150, sizeof(HandTrap), "HANDS");
    if (current) {
        current->phase = 0;
        current->flags = 0;
        current->delay = 0;
        current->cooldown = 0;
        current->unknown714 = 0;
        current->grip = 0;
        current->unknown718 = 0;
        for (i = 0; i < 3; ++i) {
            hand = &current->hands[i];
            hand->update = loadHand;
            hand->flags = 0;
            hand->phase = 0;
            hand->trap = current;
            hand->index = (short)i;
        }
    }
    return current;
}
