            // Expand the two edges alternately. Clamp the outer control
            // points by repeating the first or last sample.
            s.t = float(s.index / 2) / ribbon->subdivisions;
            if (segment == 0) {
                if (s.index % 2 == 0)
                    SAMPLE_EDGE(tip, segment, segment + 2);
                else
                    SAMPLE_EDGE(inner, segment, segment + 2);
            } else if (segment == 6) {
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
