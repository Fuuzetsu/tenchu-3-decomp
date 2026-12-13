    current->scroll += RIVER_SPEED;
    if (current->scroll > 1)
        current->scroll -= 1;
    current->fastScroll += RIVER_SPEED * 2;
    if (current->fastScroll > 1)
        current->fastScroll -= 1;
    if (current->delay++ > 1) {
        current->delay = 0;
        if (!current->descending) {
            ++current->intensity;
            if (current->intensity > high)
                current->descending = 1;
        } else {
            --current->intensity;
            if (current->intensity < low)
                current->descending = 0;
        }
    }
#undef RIVER_SPEED
