            PULSE(angle) = (randomUnit() + -0.5f) * 3.1415927f;
            PULSE(core) = randomUnit() * 3 + 3;
            PULSE(rays) = 3;
            PULSE(interval) = (short)(randomBelow(15) + 10);
            PULSE(timer) = (short)(PULSE(interval) * 3);
            ++PULSE(phase);
