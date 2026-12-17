#include "actor_events.h"
#include "damage_contact.h"
#include "em12_actions.h"
#include "grab_action.h"
#include "linkage.h"
#include "stealth.h"

// Types 10, 67 and 69 deliver hits through frame events.
#define GRAB em12Grab
#define HELD em12Held
#define HIT em12GrabHit
#define CHANCES em12EscapeChances
#include "em12_grab.inl"

// Type 68 applies its two hits directly and has its own escape table.
#define EM12_TYPE68
#define GRAB em12Type68Grab
#define HELD em12Type68Held
#define HIT em12Type68Hit
#define CHANCES em12Type68EscapeChances
#include "em12_grab.inl"
