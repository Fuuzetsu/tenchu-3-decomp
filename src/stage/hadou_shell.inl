{
#ifdef OUTER_HALO
    enum { outer = 1, start = 10, brightness = 10, gain = 3, pulse = 10 };
#define SHELL_GROWTH 1.0f
#else
    enum { outer = 0, start = 6, brightness = 30, gain = 6, pulse = 0 };
#define SHELL_GROWTH 0.6f
#endif
    switch (shell->phase) {
    case 0:
        shell->radius = start;
        shell->alpha = brightness;
        shell->timer = 0;
        ++shell->phase;
        if (effect->life < 30)
            shell->phase = 3;
        break;
    case 1:
        shell->radius += SHELL_GROWTH;
        shell->alpha += gain;
        ++shell->timer;
        if (shell->timer >= 30) {
            shell->timer = pulse;
            ++shell->phase;
        }
        if (effect->life < 30)
            shell->phase = 3;
        break;
    case 2:
        ++shell->timer;
        if (shell->timer >= 20)
            shell->timer = 0;
        if (shell->timer < 10)
            shell->radius += 0.1f;
        else
            shell->radius -= 0.1f;
        if (effect->life < 30)
            shell->phase = 3;
        break;
    case 3:
        shell->radius += SHELL_GROWTH;
        if (shell->alpha >= gain * 2)
            shell->alpha -= gain * 2;
        break;
    }
    shell->size[0] = shell->radius * 0.968f;
    shell->size[1] = shell->radius * 0.866f;
    shell->size[2] = shell->radius * 0.661f;
    drawHadouShell(effect, shell, outer);
}
#undef OUTER_HALO
#undef SHELL_GROWTH
