                if (gameFlags & SplitScreen)
                    s.views = 2.0f;
                else
                    s.views = 1.0f;
                s.divisor = FLOAT_COMPONENT(s.views);
                RIBBON_HALF = effectViewIndex;
                if (onlineSessionActive()) {
                    s.divisor = 1.0f;
                    RIBBON_HALF = 0;
                }
#ifndef POINT_ASSIGNED
                point.x = s.vertex.x = FLOAT_COMPONENT(s.point.x);
                point.y = s.vertex.y = -s.point.y;
                point.z = s.vertex.z = FLOAT_COMPONENT(s.point.z);
                point.w = 1;
#endif
                apiTransform4(&point, &point, &world);
                apiTransform4(&point, &point, &view);
                apiTransform4(&point, &point, &projection);
                if (point.w != 0.0f) {
                    point.x /= point.w;
                    point.y /= point.w;
                }
                point.x = captureWidth / 4.0f * point.x + captureWidth / 4.0f + RIBBON_HALF * (captureWidth / 2.0f);
                point.y = -(captureHeight / 2.0f) * point.y + captureHeight / 2.0f;
#ifdef CURRENT_SAMPLE
                s.vertex.u = point.x * 2.0f / s.divisor;
                s.vertex.v = FLOAT_COMPONENT(point.y);
#else
                // Each edge samples the preceding vertex's screen position.
                if (segment == 0 && s.index < 2) {
                    s.vertex.u = point.x * 2.0f / s.divisor;
                    s.vertex.v = FLOAT_COMPONENT(point.y);
                    lastU[s.index] = FLOAT_COMPONENT(s.vertex.u);
                    lastV[s.index] = FLOAT_COMPONENT(s.vertex.v);
                } else {
                    s.vertex.u = FLOAT_COMPONENT(lastU[s.index % 2]);
                    s.vertex.v = FLOAT_COMPONENT(lastV[s.index % 2]);
                    lastU[s.index % 2] = point.x * 2.0f / s.divisor;
                    lastV[s.index % 2] = FLOAT_COMPONENT(point.y);
                }
#endif
