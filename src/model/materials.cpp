#include "model.h"

extern "C" int strcmp(const char *left, const char *right);

void Model::setMaterialOption(const char *name, unsigned char value)
{
    int i, j;
    for (i = 0; i < groupCount; ++i) {
        for (j = 0; j < groups[i].materialCount; ++j) {
            if (!strcmp(groups[i].materials[j].name, name))
                groups[i].materials[j].option = value;
        }
    }
}

// A key of -1 is the wildcard. Retail tests the bit before the
// wildcard comparison, relying on the x86 five-bit shift count.
#if defined(_MSC_VER) && _MSC_VER == 1310 && defined(_M_IX86)
#define CHANNEL_BIT(key) (1u << (key))
#else
#define CHANNEL_BIT(key) (1u << ((key) & 31))
#endif

int Model::hasChannel(const char *name, int variant, int key)
{
    int i;
    for (i = 0; i < groupCount; ++i) {
        if (groups[i].materials[0].variant == variant || variant == -1) {
            if (!strcmp(groups[i].materials[0].name, name)) {
                if ((groups[i].materials[0].keys & CHANNEL_BIT(key)) || key == -1)
                    return 1;
            }
        }
    }
    return 0;
}

int Model::setChannel(const char *name, int from, int to, float weight, int unused)
{
    if (groups) {
        int i;
        for (i = 0; i < groupCount; ++i) {
            if (!strcmp(groups[i].materials[0].name, name) &&
                (CHANNEL_BIT(from) & groups[i].materials[0].keys) &&
                (CHANNEL_BIT(to) & groups[i].materials[0].keys)) {
                blends[i].from = from;
                blends[i].to = to;
                blends[i].weight = weight;
                break;
            }
        }
    }
    return 1;
}
