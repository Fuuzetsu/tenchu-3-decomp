#include "clear_event.h"
#include "doors.h"
#include "linkage.h"
#include "mission_event.h"
#include "screen.h"
#include "stage.h"
#include "stage_transition.h"

extern DoorZone doorZones0[5], doorZones17[1];

DATA_SECTION StageBox stage3EventBox = {15555, 15870, -470, -700, -5050, -5235};

// Some triggers consume their bit. Others leave the signal set until
// the scene advances the event index or the stage clears the word.
#define CONSUME_EVENT(bit, action) \
    if (stageEventFlags & (bit)) { \
        stageEventFlags &= ~(bit); \
        return action; \
    }

#define PLAYER_POSITION mission->player->position

signed char rikimaruEvent0()
{
    switch (currentArea) {
    case 45:
        if (!stageEventIndex)
            return ImmediateEvent;
        break;
    case 35:
        if (stageEventIndex == 1)
            return FadeToEvent;
    }
    return NoEvent;
}

signed char ayameEvent0()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 54 && PLAYER_POSITION.y > -200.0f &&
            approachDoor(&PLAYER_POSITION, &doorZones0[4]))
            return FadeToEvent;
        break;
    case 1:
        CONSUME_EVENT(1, FadeToEvent)
        break;
    case 2:
        if (eventDelay == -1)
            eventDelay = gameFlags & Timing50Hz ? 250 : 300;
        else {
            if (!eventDelay) {
                eventDelay = -1;
                return FadeToEvent;
            }
            --eventDelay;
        }
        break;
    case 3:
        CONSUME_EVENT(2, FadeToEvent)
    }
    return NoEvent;
}

signed char tesshuEvent0()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 54 && PLAYER_POSITION.y > -200.0f &&
            approachDoor(&PLAYER_POSITION, &doorZones0[4]))
            return FadeToEvent;
        break;
    case 1:
        if (currentArea == 49 || (stageEventFlags & 0x2000))
            return FadeToEvent;
        break;
    case 2:
        CONSUME_EVENT(1, FadeToEvent)
    case 3:
        CONSUME_EVENT(2, FadeToEvent)
    case 4:
        CONSUME_EVENT(0x100, ImmediateEvent)
    }
    return NoEvent;
}

signed char rikimaruEvent1()
{
    switch (currentArea) {
    case 42:
        if (!stageEventIndex)
            return FadeToEvent;
        break;
    default:
        CONSUME_EVENT(0x20, ImmediateEvent)
        CONSUME_EVENT(0x40, ImmediateEvent)
    }
    return NoEvent;
}

signed char ayameEvent1()
{
    CONSUME_EVENT(0x20, ImmediateEvent)
    return NoEvent;
}

signed char rikimaruEvent2()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 42)
            return ImmediateEvent;
        break;
    case 1:
        if ((currentArea == 40 || (stageEventFlags & 0x400)) && !stage2DefeatPending()) {
            stageEventFlags |= 0x10;
            return FadeToEvent;
        }
        break;
    case 2:
        if (stageEventFlags & 0x100)
            return ImmediateEvent;
    }
    return NoEvent;
}

signed char ayameEvent2()
{
    if (!stageEventIndex && (stageEventFlags & 0x100))
        return ImmediateEvent;
    return NoEvent;
}

signed char tesshuEvent2()
{
    switch (stageEventIndex) {
    case 0:
        if (stageEventFlags & 0x100)
            return ImmediateEvent;
        break;
    case 1:
        if (stageEventFlags & 1)
            return ImmediateEvent;
    }
    return NoEvent;
}

signed char rikimaruEvent3()
{
    switch (currentArea) {
    case 50:
        if (!stageEventIndex)
            return ImmediateEvent;
        break;
    case 51:
        if (stageEventIndex == 1)
            return FadeToEvent;
        break;
    case 52:
        if (stageEventIndex == 2) {
            if (PLAYER_POSITION.y >= -500.0f)
                return FadeToEvent;
            return NoEvent;
        }
    }
    if (stageEventIndex == 3 && !stageEventFlags && eventDelay == -1) {
        eventDelay = 480;
        return NoEvent;
    }
    if (eventDelay >= 0) {
        if (!eventDelay) {
            eventDelay = -1;
            return FadeToEvent;
        }
        --eventDelay;
    }
    return NoEvent;
}

signed char ayameEvent3()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 52 && PLAYER_POSITION.y >= -500.0f)
            return FadeToEvent;
        break;
    case 1:
        if ((stageEventFlags & 2) && eventDelay == -1) {
            eventDelay = 480;
            resetDoorLocks();
            return NoEvent;
        }
        break;
    case 2:
        if (currentArea == 51)
            return FadeToEvent;
        return NoEvent;
    }
    if (eventDelay >= 0) {
        if (!eventDelay) {
            eventDelay = -1;
            return FadeToEvent;
        }
        --eventDelay;
    }
    return NoEvent;
}

signed char tesshuEvent3()
{
    switch (stageEventIndex) {
    case 0:
        switch (currentArea) {
        case 53: case 74: case 75:
            if (!testPlayerBox(&stage3EventBox, 0))
                return FadeToEvent;
        }
        break;
    case 1:
        if (currentArea == 52 && PLAYER_POSITION.y >= -500.0f)
            return FadeToEvent;
    }
    return NoEvent;
}

signed char rikimaruEvent4()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 40) {
            stageEventFlags = 0;
            return FadeToEvent;
        }
        break;
    case 1:
        if (stageEventFlags & 1)
            return ImmediateEvent;
        break;
    case 2:
        if (stageEventFlags & 2)
            return ImmediateEvent;
    }
    return NoEvent;
}

signed char ayameEvent4()
{
    switch (stageEventIndex) {
    case 0:
        if (!currentArea)
            return ImmediateEvent;
        break;
    case 1:
        if (currentArea == 43)
            return FadeToEvent;
        break;
    case 2:
        if (currentArea == 44)
            return FadeToEvent;
        break;
    case 3:
        CONSUME_EVENT(1, FadeToEvent)
    }
    return NoEvent;
}

signed char tesshuEvent4()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 45)
            return FadeToEvent;
    }
    return NoEvent;
}

signed char rikimaruEvent5()
{
    switch (currentArea) {
    case 40:
        if (!stageEventIndex)
            return ImmediateEvent;
        break;
    case 41:
        if (stageEventIndex == 1)
            return ImmediateEvent;
        break;
    case 42:
        if (stageEventIndex == 2)
            beginAreaTransition(gameFlags & Timing50Hz ? 25 : 30, 0, 0);
    default:
        if (stageEventFlags & 0x40)
            return ImmediateEvent;
    }
    return NoEvent;
}

int stage5EventGate(int gate)
{
    switch (gate) {
    case 0:
        if (!(stageEventFlags & 0x100))
            return 1;
        return 0;
    case 1:
        if (!(stageEventFlags & 0xe00))
            return 1;
        return 0;
    case 2:
        if (!(stageEventFlags & 0x1000))
            return 1;
        return 0;
    case 3:
        if (stageEventFlags & 1)
            return 1;
        return 0;
    case 4:
        return 0;
    }
    return 0;
}

signed char ayameEvent5()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea != 46)
            return NoEvent;
        if (stage5EventGate(2))
            return FadeToEvent;
        return NoEvent;
    }
    return NoEvent;
}

signed char tesshuEvent5()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea != 48)
            return NoEvent;
        return FadeToEvent;
    }
    return NoEvent;
}

DATA_SECTION StageBox stage6EventBoxes[2] = {
    {3380, 3700, -5950, -5980, -1910, -2050},
    {2630, 2850, -5970, -5985, -1100, -2240}
};

signed char rikimaruEvent6()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 45 && PLAYER_POSITION.y == -4598.0f)
            return FadeToEvent;
        break;
    case 1:
        CONSUME_EVENT(1, FadeToEvent)
        break;
    case 2:
        CONSUME_EVENT(2, FadeToEvent)
    }
    return NoEvent;
}

signed char ayameEvent6()
{
    switch (stageEventIndex) {
    case 0:
        CONSUME_EVENT(1, FadeToEvent)
        break;
    case 1:
        if (currentArea == 45) {
            if (!testPlayerBox(&stage6EventBoxes[0], 0))
                return FadeToEvent;
            if (!testPlayerBox(&stage6EventBoxes[1], 0))
                return FadeToEvent;
        }
    }
    return NoEvent;
}

signed char tesshuEvent6()
{
    switch (stageEventIndex) {
    case 0:
        CONSUME_EVENT(1, FadeToEvent)
        break;
    case 1:
        if (currentArea == 47)
            return FadeToEvent;
    }
    return NoEvent;
}

signed char rikimaruEvent7()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 40)
            return FadeToEvent;
        break;
    default:
        CONSUME_EVENT(2, FadeToEvent)
    }
    return NoEvent;
}

signed char ayameEvent7()
{
    if (!stage7EventCount && stageEventIndex == 2) {
        enableClearEvent();
        ++stage7EventCount;
    }
    switch (currentArea) {
    case 45:
        if (!stageEventIndex)
            return FadeToEvent;
        break;
    case 46:
        if (stageEventIndex == 2) {
            if (getGameMode() == InCutscene)
                return NoEvent;
            disableClearEvent();
            return FadeToEvent;
        }
        break;
    default:
        if (stageEventIndex == 1) {
            if (stageEventFlags & 2)
                return FadeToEvent;
        } else if (stageEventIndex == 3) {
            if (stageEventFlags & 4)
                return FadeToEvent;
        }
    }
    return NoEvent;
}

signed char stage8Event()
{
    switch (stageEventIndex) {
    case 0:
        CONSUME_EVENT(0x200, ImmediateEvent)
        break;
    case 1:
        CONSUME_EVENT(1, FadeToEvent)
    }
    return NoEvent;
}

signed char rikimaruEvent9()
{
    switch (stageEventIndex) {
    case 0:
        CONSUME_EVENT(0x200, ImmediateEvent)
        break;
    case 1:
        CONSUME_EVENT(1, FadeToEvent)
        break;
    case 2:
        CONSUME_EVENT(2, FadeToEvent)
        break;
    case 3:
        CONSUME_EVENT(4, FadeToEvent)
        break;
    default:
        CONSUME_EVENT(0x100, FadeToEvent)
    }
    return NoEvent;
}

signed char ayameEvent9()
{
    switch (stageEventIndex) {
    case 0:
        CONSUME_EVENT(0x200, ImmediateEvent)
        break;
    case 1:
        CONSUME_EVENT(1, FadeToEvent)
        break;
    case 2:
        CONSUME_EVENT(0x100, FadeToEvent)
        break;
    default:
        if (!(stageEventFlags & 0x100) && eventState == 2) {
            stageEventFlags |= 0x100;
            return ImmediateEvent;
        }
    }
    return NoEvent;
}

signed char rikimaruEvent16()
{
    switch (currentArea) {
    case 46:
        if (!stageEventIndex)
            return FadeToEvent;
        break;
    case 47:
        if (stageEventIndex == 1)
            return FadeToEvent;
        break;
    case 54:
        if (stageEventIndex == 2 && PLAYER_POSITION.y > -200.0f)
            return (signed char)approachDoor(&PLAYER_POSITION, &doorZones0[4]);
    }
    if (stageEventIndex == 3 && (stageEventFlags & 1))
        return FadeToEvent;
    return NoEvent;
}

signed char rikimaruEvent17()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 50 && approachDoor(&PLAYER_POSITION, doorZones17))
            return FadeToEvent;
        break;
    case 1:
        if (stageEventFlags & 1)
            return FadeToEvent;
    }
    return NoEvent;
}

signed char rikimaruEvent26()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 1)
            return ImmediateEvent;
        break;
    case 1:
        if (currentArea == 2)
            return FadeToEvent;
    }
    return NoEvent;
}

signed char ayameEvent26()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 2)
            return ImmediateEvent;
    }
    return NoEvent;
}

signed char rikimaruEvent29()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 46) {
            stageEventFlags &= ~1;
            return FadeToEvent;
        }
        break;
    case 1:
        if (currentArea == 47) {
            stageEventFlags &= ~1;
            return FadeToEvent;
        }
        break;
    case 2:
        CONSUME_EVENT(1, FadeToEvent)
    }
    return NoEvent;
}

signed char ayameEvent29()
{
    switch (stageEventIndex) {
    case 0:
        stageEventFlags &= ~1;
        return ImmediateEvent;
    case 1:
        if (currentArea == 47) {
            stageEventFlags &= ~1;
            return FadeToEvent;
        }
        break;
    case 2:
        CONSUME_EVENT(1, FadeToEvent)
    }
    return NoEvent;
}

signed char tesshuEvent29()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 49) {
            stageEventFlags &= ~1;
            return FadeToEvent;
        }
        break;
    case 1:
        CONSUME_EVENT(1, FadeToEvent)
    }
    return NoEvent;
}

signed char rikimaruEvent30()
{
    switch (stageEventIndex) {
    case 0:
        stageEventFlags &= ~1;
        return ImmediateEvent;
    }
    return NoEvent;
}

signed char alternateEvent30()
{
    switch (stageEventIndex) {
    case 0:
        if (currentArea == 46) {
            stageEventFlags &= ~1;
            return FadeToEvent;
        }
        break;
    case 1:
        CONSUME_EVENT(1, FadeToEvent)
    }
    return NoEvent;
}

#undef PLAYER_POSITION
#undef CONSUME_EVENT
