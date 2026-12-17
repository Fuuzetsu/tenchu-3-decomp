#define READ_PLAYER_PAD()                                                                         \
    actor->buttons = remapButtons(stickButtons[actor->playerIndex], actor->playerIndex);             \
    actor->recentButtons = remapButtons(recentStickButtons[actor->playerIndex], actor->playerIndex); \
    actor->pressedButtons = remapButtons(stickPressed[actor->playerIndex], actor->playerIndex);      \
    actor->stickSpeed = stickSpeed[actor->playerIndex];                                             \
    actor->stickAxes.all = sticks[actor->playerIndex].all

#define CLEAR_PLAYER_PAD()                \
    actor->pressedButtons = 0;            \
    actor->recentButtons = 0;             \
    actor->buttons = 0;                   \
    actor->stickSpeed = 0;                \
    actor->stickAxes.all = 0x04040404

#define NEUTRAL_STICK 6.2831855f
