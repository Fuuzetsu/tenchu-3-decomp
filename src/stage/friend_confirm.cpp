#include "friend_menu.h"
#include "debug_text.h"
#include "input.h"
#include "packet_api.h"

// Both dialogs retain the user ID and look up its current list position
// before each draw. Only removal is cancelled when the menu loses input.
#define CONFIRM_TASK updateRemoveConfirmation
#define QUESTION RemovePrompt
#define REQUIRE_MENU_INPUT
#include "friend_confirm.inl"
#undef REQUIRE_MENU_INPUT

#define CONFIRM_TASK updateBlockConfirmation
#define QUESTION BlockPrompt
#include "friend_confirm.inl"
