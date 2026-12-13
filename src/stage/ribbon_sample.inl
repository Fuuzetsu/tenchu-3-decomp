#ifndef RIBBON_SUBDIVISIONS
#define RIBBON_SUBDIVISIONS ribbon->subdivisions
#endif
#ifndef LAST_SPAN
#define LAST_SPAN 6
#endif
            // Expand the two edges alternately. Clamp the outer control
            // points by repeating the first or last sample.
            s.t = float(s.index / 2) / RIBBON_SUBDIVISIONS;
            if (segment == 0) {
                if (s.index % 2 == 0)
                    SAMPLE_EDGE(tip, segment, segment + 2);
                else
                    SAMPLE_EDGE(inner, segment, segment + 2);
            } else if (segment == LAST_SPAN) {
                if (s.index % 2 == 0)
                    SAMPLE_EDGE(tip, segment - 1, segment + 1);
                else
                    SAMPLE_EDGE(inner, segment - 1, segment + 1);
            } else {
                if (s.index % 2 == 0)
                    SAMPLE_EDGE(tip, segment - 1, segment + 2);
                else
                    SAMPLE_EDGE(inner, segment - 1, segment + 2);
            }
#undef LAST_SPAN
#undef RIBBON_SUBDIVISIONS
