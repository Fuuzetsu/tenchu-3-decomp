#include "model.h"

extern "C" void *memset(void *out, int value, unsigned size);

LegacyModel *acquireLegacyInstance()
{
    static LegacyModel instances[100];
    static signed char initialized = 0;
    if (!initialized) {
        memset(instances, 0, sizeof(instances));
        initialized = 1;
    }
    for (int i = 0; i < 100; ++i) {
        if (!instances[i].slot) {
            instances[i].slot = i + 1;
            return &instances[i];
        }
    }
    return 0;
}
