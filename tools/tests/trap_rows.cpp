LegacyModel legacyEquipment[36];
LegacyModel::LegacyModel() {}
LegacyModel::~LegacyModel() {}
ViewState primaryView;
PacketCursor *packetCursor;
IntVec4 clipMin = {-1000000}, clipMax = {1000000};
static int loaded, highlighted, freed, drawn, trails, shakes, impacts, blasts, quads, resets;
static Vec4 blastPoint;

int randomBelow(int limit)
{
    assert(limit == 3 || limit == 10 || limit == 30);
    return limit == 3 ? 2 : 0;
}

void initSharedModel(ModelLighting *model, const int *offset, unsigned variant, LegacyModel *mesh, int mode)
{
    assert(!offset && !variant && !mode && mesh == &legacyEquipment[17]);
    assert(model == &master.models[loaded++]);
}

void highlightModel(ModelLighting *model)
{
    assert(model->viewDetail[0] == 128 && model->viewDetail[1] == 128 && model->unknown166 == 30);
    ++highlighted;
}

void releaseLegacyModel(ModelLighting *model) { assert(model == &master.models[freed++]); }
void updateModelBounds(ModelLighting *model)
{
    model->worldMin = model->worldMax = model->position;
    model->worldMin.x -= 3;
    model->worldMax.x += 3;
}
int advanceModelAnimation(ModelLighting *) { return 0; }
int drawModel(ModelLighting *, int mode) { assert(mode == 0x1002); return ++drawn; }

void initMotionTrail(MotionTrail *trail, const Vec4 *left, const Vec4 *right,
                     const Vec4 *start, const Vec4 *end)
{
    assert(trail && left->x == -2 && right->x == 2 && start->w == 128 && !end->w);
}

void drawMotionTrail(MotionTrail *trail, const Matrix4 *)
{
    assert(trail >= master.trails && trail < master.trails + 4);
    ++trails;
}

int playItemSound(CollisionBody *body, unsigned short id, short channel, short delay)
{
    assert(body->category == 10032 && id == 18 && channel == 3 && delay == 10);
    return 1;
}
void createItemLight(Vec4 *) { ++impacts; }
void shakeCamera(int view, int index, int type, const Vec4 *)
{
    assert(view == -1 && !index && !type);
    ++shakes;
}
void startItemExplosion(CollisionBody *source, Vec4 *point)
{
    assert(source->category == 13002);
    blastPoint = *point;
    ++blasts;
}

PacketCursor *resetPacketBlend(PacketCursor *cursor) { ++resets; return cursor; }
PacketCursor *packetState(PacketCursor *cursor, unsigned value) { assert(value == 0); return cursor; }
PacketCursor *submitSolidQuad(PacketCursor *cursor, const SolidPacket *packet)
{
    assert(packet->flags == EnableBlend && packet->color.rgba == 0x20000000);
    assert(packet->position[0].x < packet->position[3].x);
    ++quads;
    return cursor;
}

static void tickTraps(int frames)
{
    for (int i = 0; i < frames; ++i)
        master.update(&master);
}

static void trapRows()
{
    primaryView.viewProjection = identity;
    stageSignals = stageEffectFlags = gameFlags = cannonCount = destroyed = 0;
    assert(!actorBodyCount && startStageTraps() == &master);
    tickTraps(12);
    assert(loaded == 12 && highlighted == 12 && master.phase == 1);
    tickTraps(2);
    assert(cannonCount == 3 && master.update == updateStageTraps && master.alternate == redrawStageTraps);
    assert(shadows.master == &master && shadows.alternate == drawTrapShadows);
    assert(magma.paths == magmaPaths && magma.bounds == magmaBounds && gas.position.x == gasVent.x);
    player.stagePosition = {1200, -3000, -4400, 1};
    tickTraps(1);
    assert(master.zone == 9 && master.timer == 0 && master.timerB == 20 && master.timerC == 40);
    assert(!actorBodyCount && drawn == 12);
    shadows.update(&shadows);
    assert(quads == 12 && resets == 1);
    tickTraps(1);
    assert(actorBodyCount == 4 && master.traps[0].travel == 60 && !master.traps[4].travel);
    registerTrap(&master.traps[0]);
    assert(actorBodyCount == 4 && master.traps[0].serial == actorSerial);
    tickTraps(21);
    assert(master.traps[4].travel == 60 && !master.traps[8].travel);
    tickTraps(20);
    assert(master.traps[8].travel == 60);
    player.stagePosition = {1800, -3800, -4400, 1};
    tickTraps(1);
    assert(master.zone == 4 && !actorBodyCount && !master.traps[8].shape && !master.traps[8].flags);
    tickTraps(1);
    assert(actorBodyCount == 4 && master.traps[1].radius == 90);
    TrapBody *first = master.traps;
    first->flags |= TrapDetonated;
    tickTraps(1);
    assert(blasts == 1 && first->bursts == 3 && blastPoint.z == -4100);
    tickTraps(33);
    assert(blasts == 4 && blastPoint.z == -4060 && !first->bursts);
    stageEffectFlags = 0x1000;
    tickTraps(1);
    assert(master.zone == 3 && master.timer == 30 && !actorBodyCount);
    tickTraps(244);
    assert(cannonCount == 7 && cannons[3].code == 10011 && cannons[4].position.z == -5218);
    assert(cannons[5].code == 10009 && cannons[6].position.z == -4884 && master.timer == 360);
    stageEffectFlags = 0;
    player.stagePosition = {2500, -800, -1020, 1};
    tickTraps(2);
    assert(master.zone == 2 && actorBodyCount == 4 && first->model->position.y == -990);
    player.stagePosition = {1100, -300, -1800, 1};
    tickTraps(2);
    assert(master.zone == 7 && actorBodyCount == 3 && first->model->position.x == 920);
    player.stagePosition = {2000, -800, -2800, 1};
    tickTraps(1);
    assert(master.zone == 1 && !actorBodyCount && first->range == 839);
    stageEffectFlags = 0x400;
    tickTraps(2);
    assert(master.next == 1 && first->phase == 3 && master.traps[1].phase == 2);
    tickTraps(6);
    assert(master.next == 2 && first->phase == 4 && master.traps[1].phase == 3);
    int before = shakes;
    tickTraps(31);
    assert(actorBodyCount >= 1 && trails > 0);
    int traces = trails;
    master.alternate(&master);
    assert(trails > traces);
    tickTraps(40);
    assert(impacts == 4 && shakes == before + 2 && first->phase == 7 && !actorBodyCount);
    assert(std::fabs(distanceSquared(&first->model->position, first->end) - 36100) < 1);
    tickTraps(140);
    assert(master.phase == 4 && (first->flags & TrapReset));
    playerActors[0] = nullptr;
    tickTraps(1);
    assert(!master.zone);
    stageSignals = EndStage;
    shadows.update(&shadows);
    master.alternate(&master);
    assert(!master.alternate && master.update == releaseStageTraps && destroyed == 1);
    tickTraps(2);
    assert(freed == 12 && destroyed == 2 && !actorBodyCount);
}
