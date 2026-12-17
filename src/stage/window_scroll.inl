// The Xbox beam renderer uses fixed UVs. The callbacks still advance
// these offsets even when their drawing pass is skipped.
    window->u += 0.01f;
    if (window->u >= 64)
        window->u -= 64;
#if WINDOW_STAGE == 26
    window->v += 0.05f;
    if (window->v >= 64)
        window->v -= 64;
#else
    window->v -= 0.1f;
    if (window->v <= 0)
        window->v += 64;
#endif
