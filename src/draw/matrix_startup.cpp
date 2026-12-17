#include "linkage.h"
#include "math_api.h"

// Only startup references these three addresses. The two default
// constructor targets fit the neighboring matrix and vector storage.
// The third initializer supplies all sixteen identity components.
DATA_SECTION ApiMatrix unusedTransform;
DATA_SECTION ApiVector4 unusedDirection;
DATA_SECTION ApiMatrix unusedIdentity(1, 0, 0, 0,
                                     0, 1, 0, 0,
                                     0, 0, 1, 0,
                                     0, 0, 0, 1);
