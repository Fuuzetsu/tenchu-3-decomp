#include "input.h"
#include "linkage.h"
#include "screen.h"

enum CodeContext {
    Disabled, Paused, PausedSolo, PausedSplit, Playing, PlayingSolo, PlayingSplit,
    Title, ItemSelection, ModeSeven, MissionSelection,
    EndOfCode = 0x80000000
};

struct CodeStep {
    unsigned context, pressed, held;
    int player;
};

struct CodeCursor {
    CodeStep *sequence;
    int index;
};

// Each disabled slot requests all 32 bits held on a 16-button pad.
DATA_SECTION CodeStep healPlayerOne[] = {
    {Paused, Up, 0, 0},
    {Paused, Down, 0, 0},
    {Paused, Up, 0, 0},
    {Paused, Down, 0, 0},
    {Paused, ButtonX, 0, 0},
    {Paused, ButtonX, 0, 0},
    {Paused | EndOfCode, ButtonX, 0, 0},
};

DATA_SECTION CodeStep healPlayerTwo[] = {
    {PausedSplit, Up, 0, 1},
    {PausedSplit, Down, 0, 1},
    {PausedSplit, Up, 0, 1},
    {PausedSplit, Down, 0, 1},
    {PausedSplit, ButtonX, 0, 1},
    {PausedSplit, ButtonX, 0, 1},
    {PausedSplit | EndOfCode, ButtonX, 0, 1},
};

DATA_SECTION CodeStep disabledCode2[] = {
    {Title, RightThumb, ~0u, 0},
};

DATA_SECTION CodeStep disabledCode3[] = {
    {Title, RightThumb, ~0u, 0},
};

DATA_SECTION CodeStep addGauge[] = {
    {PausedSolo, Left, 0, 0},
    {PausedSolo, Left, 0, 0},
    {PausedSolo, Left, 0, 0},
    {PausedSolo, Right, 0, 0},
    {PausedSolo | EndOfCode, ButtonX, 0, 0},
};

DATA_SECTION CodeStep fillGauge[] = {
    {PausedSolo, Left, LeftTrigger | RightTrigger, 0},
    {PausedSolo, Left, LeftTrigger | RightTrigger, 0},
    {PausedSolo, Left, LeftTrigger | RightTrigger, 0},
    {PausedSolo, Right, LeftTrigger | RightTrigger, 0},
    {PausedSolo | EndOfCode, ButtonX, LeftTrigger | RightTrigger, 0},
};

DATA_SECTION CodeStep playerOneMenu[] = {
    {Paused, Up, BlackButton | RightTrigger, 0},
    {Paused, Up, BlackButton | RightTrigger, 0},
    {Paused, Down, BlackButton | RightTrigger, 0},
    {Paused, Down, BlackButton | RightTrigger, 0},
    {Paused, ButtonX, 0, 0},
    {Paused, ButtonX, 0, 0},
    {Paused, LeftTrigger, 0, 0},
    {Paused | EndOfCode, RightTrigger, 0, 0},
};

DATA_SECTION CodeStep playerTwoMenu[] = {
    {Paused, Up, BlackButton | RightTrigger, 1},
    {Paused, Up, BlackButton | RightTrigger, 1},
    {Paused, Down, BlackButton | RightTrigger, 1},
    {Paused, Down, BlackButton | RightTrigger, 1},
    {Paused, ButtonX, 0, 1},
    {Paused, ButtonX, 0, 1},
    {Paused, LeftTrigger, 0, 1},
    {Paused | EndOfCode, RightTrigger, 0, 1},
};

DATA_SECTION CodeStep showScore[] = {
    {PausedSolo, Right, 0, 0},
    {PausedSolo, Right, 0, 0},
    {PausedSolo, Right, 0, 0},
    {PausedSolo | EndOfCode, Left, 0, 0},
};

DATA_SECTION CodeStep addScoreBonus[] = {
    {PausedSolo, Right, BlackButton | WhiteButton, 0},
    {PausedSolo, Right, BlackButton | WhiteButton, 0},
    {PausedSolo, Right, BlackButton | WhiteButton, 0},
    {PausedSolo | EndOfCode, Left, BlackButton | WhiteButton, 0},
};

DATA_SECTION CodeStep enableItems[] = {
    {ItemSelection, Up, LeftTrigger | RightTrigger, 0},
    {ItemSelection, Down, LeftTrigger | RightTrigger, 0},
    {ItemSelection, Up, LeftTrigger | RightTrigger, 0},
    {ItemSelection, Down, LeftTrigger | RightTrigger, 0},
    {ItemSelection, ButtonX, LeftTrigger | RightTrigger, 0},
    {ItemSelection, ButtonX, LeftTrigger | RightTrigger, 0},
    {ItemSelection, ButtonX, LeftTrigger | RightTrigger, 0},
    {ItemSelection, Left, LeftTrigger | RightTrigger, 0},
    {ItemSelection, Right, LeftTrigger | RightTrigger, 0},
    {ItemSelection, Left, LeftTrigger | RightTrigger, 0},
    {ItemSelection, Right, LeftTrigger | RightTrigger, 0},
    {ItemSelection, ButtonX, LeftTrigger | RightTrigger, 0},
    {ItemSelection, ButtonX, LeftTrigger | RightTrigger, 0},
    {ItemSelection | EndOfCode, ButtonX, LeftTrigger | RightTrigger, 0},
};

DATA_SECTION CodeStep addItemsAndFunds[] = {
    {ItemSelection, Up, LeftTrigger | RightTrigger, 0},
    {ItemSelection, Left, LeftTrigger | RightTrigger, 0},
    {ItemSelection, Down, LeftTrigger | RightTrigger, 0},
    {ItemSelection, Right, LeftTrigger | RightTrigger, 0},
    {ItemSelection, ButtonX, LeftTrigger | RightTrigger, 0},
    {ItemSelection, ButtonX, LeftTrigger | RightTrigger, 0},
    {ItemSelection | EndOfCode, ButtonX, LeftTrigger | RightTrigger, 0},
};

DATA_SECTION CodeStep itemMenuCode[] = {
    {ItemSelection, Up, WhiteButton | LeftTrigger | RightTrigger, 0},
    {ItemSelection, Up, WhiteButton | LeftTrigger | RightTrigger, 0},
    {ItemSelection, Down, WhiteButton | LeftTrigger | RightTrigger, 0},
    {ItemSelection, Down, WhiteButton | LeftTrigger | RightTrigger, 0},
    {ItemSelection, Left, WhiteButton | LeftTrigger | RightTrigger, 0},
    {ItemSelection, Right, WhiteButton | LeftTrigger | RightTrigger, 0},
    {ItemSelection, Left, WhiteButton | LeftTrigger | RightTrigger, 0},
    {ItemSelection, Right, WhiteButton | LeftTrigger | RightTrigger, 0},
    {ItemSelection, ButtonX, LeftTrigger | RightTrigger, 0},
    {ItemSelection, ButtonX, LeftTrigger | RightTrigger, 0},
    {ItemSelection | EndOfCode, ButtonX, LeftTrigger | RightTrigger, 0},
};

DATA_SECTION CodeStep unlockCharacters[] = {
    {Title, Up, BlackButton | WhiteButton, 0},
    {Title, Right, BlackButton | WhiteButton, 0},
    {Title, Left, BlackButton | WhiteButton, 0},
    {Title, Down, BlackButton | WhiteButton, 0},
    {Title, LeftTrigger, 0, 0},
    {Title | EndOfCode, RightTrigger, 0, 0},
};

DATA_SECTION CodeStep unlockMissionsCode[] = {
    {MissionSelection, WhiteButton, 0, 0},
    {MissionSelection, WhiteButton, 0, 0},
    {MissionSelection, LeftTrigger, 0, 0},
    {MissionSelection, RightTrigger, 0, 0},
    {MissionSelection, Right, 0, 0},
    {MissionSelection, ButtonX, 0, 0},
    {MissionSelection, LeftThumb, 0, 0},
    {MissionSelection | EndOfCode, RightThumb, 0, 0},
};

DATA_SECTION CodeStep unlockLayouts[] = {
    {MissionSelection, RightThumb, 0, 0},
    {MissionSelection, LeftThumb, 0, 0},
    {MissionSelection, LeftTrigger, 0, 0},
    {MissionSelection, RightTrigger, 0, 0},
    {MissionSelection, WhiteButton, 0, 0},
    {MissionSelection | EndOfCode, BlackButton, 0, 0},
};

DATA_SECTION CodeStep disabledCode16[] = {
    {Title, RightThumb, ~0u, 0},
};

DATA_SECTION CodeStep toggleMode[] = {
    {Paused, WhiteButton, 0, 0},
    {Paused, WhiteButton, 0, 0},
    {Paused, LeftTrigger, 0, 0},
    {Paused, RightTrigger, 0, 0},
    {Paused, BlackButton, 0, 0},
    {Paused, LeftThumb, 0, 0},
    {Paused | EndOfCode, RightThumb, 0, 0},
};

DATA_SECTION CodeStep disabledCode18[] = {
    {Title, RightThumb, ~0u, 0},
};

DATA_SECTION CodeStep disabledCode19[] = {
    {Title, RightThumb, ~0u, 0},
};

DATA_SECTION CodeStep playerOneMultiplier[] = {
    {Paused, Up, WhiteButton | RightTrigger, 0},
    {Paused, Down, WhiteButton | RightTrigger, 0},
    {Paused, Up, WhiteButton | RightTrigger, 0},
    {Paused, Down, WhiteButton | RightTrigger, 0},
    {Paused, ButtonX, 0, 0},
    {Paused, ButtonX, 0, 0},
    {Paused | EndOfCode, ButtonX, 0, 0},
};

DATA_SECTION CodeStep playerTwoMultiplier[] = {
    {Paused, Up, WhiteButton | RightTrigger, 1},
    {Paused, Down, WhiteButton | RightTrigger, 1},
    {Paused, Up, WhiteButton | RightTrigger, 1},
    {Paused, Down, WhiteButton | RightTrigger, 1},
    {Paused, ButtonX, 0, 1},
    {Paused, ButtonX, 0, 1},
    {Paused | EndOfCode, ButtonX, 0, 1},
};

DATA_SECTION CodeStep disabledCode22[] = {
    {Title, RightThumb, ~0u, 0},
};

DATA_SECTION CodeStep toggleSaveOption[] = {
    {Title, Left, BlackButton | WhiteButton, 0},
    {Title, Right, BlackButton | WhiteButton, 0},
    {Title, Left, BlackButton | WhiteButton, 0},
    {Title, Right, BlackButton | WhiteButton, 0},
    {Title, Up, BlackButton | WhiteButton, 0},
    {Title, Down, BlackButton | WhiteButton, 0},
    {Title, Up, BlackButton | WhiteButton, 0},
    {Title | EndOfCode, Down, BlackButton | WhiteButton, 0},
};

DATA_SECTION CodeStep unlockEverything[] = {
    {Title, WhiteButton, 0, 0},
    {Title, Up, 0, 0},
    {Title, Left, 0, 0},
    {Title, Down, 0, 0},
    {Title, Right, 0, 0},
    {Title, LeftThumb, 0, 0},
    {Title, BlackButton, 0, 0},
    {Title, ButtonX, 0, 0},
    {Title, ButtonA, 0, 0},
    {Title, ButtonB, 0, 0},
    {Title, ButtonY, 0, 0},
    {Title, RightThumb, 0, 0},
    {Title, LeftTrigger, 0, 0},
    {Title | EndOfCode, RightTrigger, 0, 0},
};

DATA_SECTION CodeStep disabledCode25[] = {
    {Title, RightThumb, ~0u, 0},
};

DATA_SECTION CodeStep disabledCode26[] = {
    {Title, RightThumb, ~0u, 0},
};

DATA_SECTION CodeStep disabledCode27[] = {
    {Title, RightThumb, ~0u, 0},
};

DATA_SECTION CodeStep titleCode[] = {
    {Title, Up, 0, 0},
    {Title, Down, 0, 0},
    {Title, Right, 0, 0},
    {Title, Left, 0, 0},
    {Title, ButtonA, 0, 0},
    {Title, ButtonA, 0, 0},
    {Title | EndOfCode, ButtonA, 0, 0},
};

DATA_SECTION CodeStep unlockExtraMission[] = {
    {Title, WhiteButton, 0, 0},
    {Title, Up, 0, 0},
    {Title, BlackButton, 0, 0},
    {Title, Down, 0, 0},
    {Title, LeftTrigger, 0, 0},
    {Title, Right, 0, 0},
    {Title, RightTrigger, 0, 0},
    {Title | EndOfCode, Left, 0, 0},
};

DATA_SECTION CodeStep regionalCode[] = {
    {Title, Down, LeftTrigger | RightTrigger, 0},
    {Title, ButtonX, LeftTrigger | RightTrigger, 0},
    {Title, ButtonX, LeftTrigger | RightTrigger, 0},
    {Title, Up, LeftTrigger | RightTrigger, 0},
    {Title, ButtonX, LeftTrigger | RightTrigger, 0},
    {Title, ButtonX, LeftTrigger | RightTrigger, 0},
    {Title, Left, LeftTrigger | RightTrigger, 0},
    {Title, ButtonX, LeftTrigger | RightTrigger, 0},
    {Title, ButtonX, LeftTrigger | RightTrigger, 0},
    {Title, Right, LeftTrigger | RightTrigger, 0},
    {Title, ButtonX, LeftTrigger | RightTrigger, 0},
    {Title | EndOfCode, ButtonX, LeftTrigger | RightTrigger, 0},
};

enum { CodeCount = 31 };

// The position in this table determines the result bit.
DATA_SECTION CodeStep *codeSequences[CodeCount] = {
    healPlayerOne, healPlayerTwo, disabledCode2, disabledCode3,
    addGauge, fillGauge, playerOneMenu, playerTwoMenu,
    showScore, addScoreBonus, enableItems, addItemsAndFunds,
    itemMenuCode, unlockCharacters, unlockMissionsCode, unlockLayouts,
    disabledCode16, toggleMode, disabledCode18, disabledCode19,
    playerOneMultiplier, playerTwoMultiplier, disabledCode22, toggleSaveOption,
    unlockEverything, disabledCode25, disabledCode26, disabledCode27,
    titleCode, unlockExtraMission, regionalCode,
};

DATA_SECTION CodeCursor codeCursors[CodeCount] = {};

void resetInputCodes()
{
    int i;
    for (i = 0; i < CodeCount; ++i) {
        codeCursors[i].sequence = codeSequences[i];
        codeCursors[i].index = 0;
    }
    inputCodes = 0;
}

unsigned checkInputCodes()
{
    unsigned codes = 0;
    CodeCursor *nextCode = codeCursors;
    CodeCursor *current;
    CodeStep *command;
    int slotIndex;
    unsigned mask, newKeys;
    for (slotIndex = 0; slotIndex < CodeCount; ++slotIndex) {
        current = nextCode;
        command = &nextCode->sequence[nextCode->index];
        ++nextCode;
        switch (command->context & ~EndOfCode) {
        case Disabled:
            current->index = 0;
            continue;
        case Paused:
            if (!(gameFlags & GamePaused) || getGameMode() != InMission) {
                current->index = 0;
                continue;
            }
            break;
        case PausedSolo:
            if (!(gameFlags & GamePaused) || getGameMode() != InMission || (gameFlags & SplitScreen)) {
                current->index = 0;
                continue;
            }
            break;
        case PausedSplit:
            if (!(gameFlags & GamePaused) || getGameMode() != InMission || !(gameFlags & SplitScreen)) {
                current->index = 0;
                continue;
            }
            break;
        case Playing:
            if ((gameFlags & GamePaused) || getGameMode() != InMission) {
                current->index = 0;
                continue;
            }
            break;
        case PlayingSolo:
            if ((gameFlags & GamePaused) || getGameMode() != InMission || (gameFlags & SplitScreen)) {
                current->index = 0;
                continue;
            }
            break;
        case PlayingSplit:
            if ((gameFlags & GamePaused) || getGameMode() != InMission || !(gameFlags & SplitScreen)) {
                current->index = 0;
                continue;
            }
            break;
        case Title:
            if ((gameFlags & GamePaused) || getGameMode() != TitleScreen) {
                current->index = 0;
                continue;
            }
            break;
        case ItemSelection:
            if ((gameFlags & GamePaused) || getGameMode() != ItemScreen) {
                current->index = 0;
                continue;
            }
            break;
        case ModeSeven:
            if ((gameFlags & GamePaused) || getGameMode() != 7) {
                current->index = 0;
                continue;
            }
            break;
        case MissionSelection:
            if ((gameFlags & GamePaused) || getGameMode() != MissionScreen) {
                current->index = 0;
                continue;
            }
            break;
        }

        // The shared title-screen input is combined with itself in both paths.
        if (command->player == 2) {
            if (getGameMode() == TitleScreen) {
                newKeys = sharedPressed | sharedPressed;
                mask = sharedButtons | sharedButtons;
            } else {
                newKeys = pressedButtons[0] | pressedButtons[1];
                mask = heldButtons[0] | heldButtons[1];
            }
        } else {
            if (getGameMode() == TitleScreen) {
                newKeys = sharedPressed | sharedPressed;
                mask = sharedButtons | sharedButtons;
            } else {
                newKeys = pressedButtons[command->player];
                mask = heldButtons[command->player];
            }
        }

        if (!newKeys)
            continue;
        if (newKeys != command->pressed) {
            current->index = 0;
            continue;
        }
        if ((mask & command->held) != command->held) {
            current->index = 0;
            continue;
        }
        if (~(command->held + command->pressed) & mask) {
            current->index = 0;
            continue;
        }
        if (command->context & EndOfCode) {
            codes |= 1 << slotIndex;
            current->index = 0;
        } else {
            ++current->index;
        }
    }
    return codes;
}
