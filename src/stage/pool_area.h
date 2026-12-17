#pragma once

// Most pools use a position check. Stage 4 can span several active areas.
#define CHECK_POOL_AREA(current) \
    if (current->areaMask) { \
        if (!effectMaskActive(current->areaMask)) \
            return; \
    } else if (!areaIsActive(&current->center, 0)) \
        return
