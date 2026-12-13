// The core opens, then shrinks as the rays grow. Only the rays
// remain during the final third. Phase changes take a separate tick.
        case 1:
            PULSE(core) += 0.25f;
            PULSE(rays) += 0.7f;
            if (PULSE(timer) > PULSE(interval) * 2)
                --PULSE(timer);
            else
                ++PULSE(phase);
            break;
        case 2:
            if (PULSE(core) >= 0.5f)
                PULSE(core) -= 0.5f;
            else
                PULSE(core) = 0;
            PULSE(rays) += 0.7f;
            if (PULSE(timer) > PULSE(interval))
                --PULSE(timer);
            else
                ++PULSE(phase);
            break;
        case 3:
            PULSE(core) = 0;
            if (PULSE(rays) >= 1.2f)
                PULSE(rays) -= 1.2f;
            else
                PULSE(rays) = 0;
            if (PULSE(timer))
                --PULSE(timer);
            else {
#ifdef GLISTEN_DELAY
                current->delay = (short)randomBelow(60);
#endif
                PULSE(phase) = 0;
            }
#undef GLISTEN_DELAY
#undef PULSE
