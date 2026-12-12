#include "linkage.h"
#include "model.h"

extern "C" void *memset(void *out, int value, unsigned size);

DATA_SECTION LegacyModel legacyItems[72];
DATA_SECTION LegacyModel legacyEquipment[36];
DATA_SECTION LegacyModel stageProps[90];

LegacyModel::LegacyModel()
{
    memset(this, 0, sizeof(*this));
}

LegacyModel::~LegacyModel()
{
}
