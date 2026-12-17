#include "linkage.h"

// Only startup and shutdown reference these two framework objects.
// Their platform constructor and destructor remain external.
struct PlatformFont {
    unsigned char storage[0x9c];

    PlatformFont();
    ~PlatformFont();
};

DATA_SECTION PlatformFont firstFont;
DATA_SECTION PlatformFont secondFont;
