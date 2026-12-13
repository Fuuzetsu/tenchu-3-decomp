// Included by fire_effects.cpp to share the activity and drawing fixtures.
static ViewState camera;
ViewState *activeView = &camera;

ApiMatrix *apiRotateY(ApiMatrix *out, float angle)
{
    apiIdentity(out);
    out->rows[0].x = out->rows[2].z = std::cos(angle);
    out->rows[2].x = std::sin(angle);
    out->rows[0].z = -out->rows[2].x;
    return out;
}

ApiMatrix *apiScaling(ApiMatrix *out, float x, float y, float z)
{
    apiIdentity(out);
    out->rows[0].x = x;
    out->rows[1].y = y;
    out->rows[2].z = z;
    return out;
}

static void checkKekkai()
{
    active = true;
    camera.eye = origin;
    camera.eye.y = -9000;
    createKekkai(&origin, 180);
    shield = static_cast<Kekkai *>(taskHead->next);
    assert(shield->priority == 20000 && shield->group == 17 && !shield->stop);
    assert(shield->alternate == drawKekkai && shield->radius == 400 && !shield->alpha);
    for (int frame = 1; frame <= 180; ++frame) {
        tick();
        assert(activityChecks == 1 && !effectCount[1] && shield->frame == frame);
        unsigned points = frame < 48 ? 0 : frame < 76 ? 2 * ((frame - 44) / 4) : 16;
        if (frame >= 79 && frame % 4 == 3)
            points -= 2;
        unsigned count = 31 + 2 * points;
        assert(effectCount[0] == count && effectWordCount[0] == 46 * count);
        auto *words = EFFECT_WORDS(0);
        for (unsigned i = 0; i < count; ++i) {
            auto *p = words + 46 * i;
            assert(p->bits == 46 && p[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
            assert(p[4].bits == WorldTextureFormat && p[5].bits == 24);
            if (i >= 7 + 2 * points) {
                assert(p[3].bits == 2 && p[25].bits == (unsigned(shield->opacity) << 24 | 0xff8000));
                assert(p[18].scalar == origin.x && p[19].scalar == -origin.y && p[20].scalar == origin.z);
            }
        }
        if (frame <= 41) {
            assert(shield->radius == (frame == 41 ? 0 : 400 - frame * 10));
            assert(shield->phase == (frame == 41) && shield->alpha == 2 * frame);
        } else if (frame <= 46) {
            assert(shield->phase == 1 && shield->radius == 40 * (frame - 41));
        } else {
            assert(shield->phase == 2 && shield->radius == 200 && shield->alpha == 82);
            assert(shield->opacity == (frame < 175 ? frame - 47 : 128));
            assert(shield->scale <= 1 && (shield->scale == 1) == (frame >= 81));
        }
        if (frame == 48) {
            assert(shield->nextPoint == 2 && shield->brightness[0] == 247 && shield->height[1] == 295);
            auto &a = shield->position[0];
            auto &b = shield->position[1];
            assert(std::fabs(a.x + b.x - 2 * origin.x) < 0.001f && a.y == origin.y - 25);
            assert(std::fabs(a.z + b.z - 2 * origin.z) < 0.001f && a.z > b.z);
            assert(words[3].bits == 6 && words[25].bits == 0x52402000);
            assert(words[46+25].bits == 0x52ff8000 && words[5*46+25].bits == 0x52ffffff);
            auto *strip = words + 7 * 46;
            assert(strip[3].bits == 2 && strip[22].scalar == -16 && strip[23].scalar == 295);
            assert(strip[25].bits == 0xf7402000 && strip[2*46+3].bits == 6);
            auto *spiral = words + 11 * 46;
            assert(spiral[23].scalar == 120 && spiral[35].scalar == 20);
            assert(spiral[46+23].scalar == -80 && spiral[46+35].scalar == 20);
        }
        if (frame == 76) {
            assert(!shield->nextPoint && shield->brightness[0] == 23 && shield->height[0] == 155);
            for (int distance : {1499, 1500, 4000, 4001}) {
                camera.eye.x = origin.x + distance;
                tick(1);
                assert(shield->frame == 76 && effectCount[0] == (distance < 1500 ? 63 : distance > 4000 ? 0 : 47));
            }
            camera.eye = origin;
            active = false;
            tick(1);
            assert(!effectCount[0]);
            active = true;
            gameFlags = SplitScreen;
            tick(1);
            assert(effectCount[0] == 126 && !effectCount[1]);
            assert(!std::memcmp(words, words + 63*46, 63*46*sizeof(*words)));
            gameFlags = 0;
        }
        if (frame == 79)
            assert(!shield->brightness[0] && shield->height[0] == 140);
        if (frame == 80)
            assert(shield->nextPoint == 2 && shield->brightness[0] == 247);
    }
    tick();
    assert(shield->stop && taskCount == 3 && !effectCount[0]);
    tick();
    assert(taskCount == 3 && !(shield->taskFlags & TaskActive));
    tick();
    assert(taskCount == 2);
    createKekkai(&origin, 0);
    shield = static_cast<Kekkai *>(taskHead->next);
    tick();
    assert(!shield->stop);
    stageSignals = EndStage;
    tick();
    assert(taskCount == 3 && !(shield->taskFlags & TaskActive));
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
    shield = nullptr;
}
