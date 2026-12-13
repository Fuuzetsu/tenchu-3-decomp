#include "audio.h"
#include "fade.h"
#include "options.h"
#include "packet_api.h"
#include "save.h"
#include "settings.h"
#include "texture_cache.h"

extern SpritePacket *spriteBuffer;

#define OPTION_MENU runLocalizedOptions
#define OPTION_ART localizedOptionArt
#define JAPANESE_MENU 0
#include "options_menu.inl"
#undef JAPANESE_MENU
#undef OPTION_ART
#undef OPTION_MENU

#define OPTION_MENU runJapaneseOptions
#define OPTION_ART japaneseOptionArt
#define JAPANESE_MENU 1
#include "options_menu.inl"
