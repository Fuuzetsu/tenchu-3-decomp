#include "audio.h"
#include "block_pool.h"
#include "controller.h"
#include "fade.h"
#include "input.h"
#include "multiplayer_menu.h"
#include "packet_api.h"
#include "session_packet.h"
#include "texture_cache.h"
#include "view.h"
#include "wind.h"
#include <cassert>
#include <cstring>

unsigned repeatButtons[2];
int checkBothPads, sessionClosing, holdFade;
static Camera camera;
Camera *primaryCamera = &camera;
static SpritePacket output;
SpritePacket *spriteBuffer = &output;
PacketCursor *packetCursor;
static int texture, loads, draws;
static bool musicReady;

TextureCache textureCache;
TextureIndex::TextureIndex() {}
TextureIndex::~TextureIndex() {}
TextureCache::TextureCache() {}
TextureCache::~TextureCache() {}
int TextureCache::loadGroup(const char *name, int mode)
{
    static const char *names[] = {"multi_back_E.con", "multi_chara_E.con", "multi_mission_E.con"};
    assert(mode == -1 && loads < 3 && !strcmp(name, names[loads]));
    ++loads;
    return 1;
}
int playMusic(unsigned short track) { assert(track == 10); return musicReady; }
void finishFade(FadeMode mode) { assert(mode == ToBlack); }
Wind *startWind(float x, float y, int ticks) { assert(x == .1f && !y && ticks == 3000); return 0; }
MenuSmoke *startMenuSmoke(int depth) { assert(depth == 0xff200); return 0; }
void selectVersusRoster(void *) { assert(false); }
void selectCoopRoster(void *) { assert(false); }
void prepareSprite(SpritePacket *, int corners) { assert(corners == 2); }
void uploadResultPage(void *, int mode) { assert(mode == 0); }
PacketCursor *resetPacketBlend(PacketCursor *p) { return p; }
PacketCursor *setPacketBlend(PacketCursor *p, unsigned mode) { assert(mode == 68); return p; }
PacketCursor *clearPacketTexture(PacketCursor *p) { texture = -1; return p; }
PacketCursor *setPacketTexture(PacketCursor *p, int slot) { texture = slot; return p; }
PacketCursor *packetState(PacketCursor *p, unsigned mode) { assert(mode == 0); return p; }
PacketCursor *submitSprite(PacketCursor *p, const SpritePacket *sprite)
{
    assert(texture == sprite->texture);
    ++draws;
    return p;
}

static void checkSetup(unsigned mode)
{
    unsigned result = mode;
    loads = draws = checkBothPads = 0;
    gameFlags = 0x5800000;
    musicReady = false;
    padDialogOpen = 1;
    MultiplayerMenu *menu = openMultiplayerMenu(&result);
    assert(result == 0 && menu->result == &result && menu->versus == mode);
    runTasks(0);
    assert(menu->phase == 3 && !padDialogOpen && loads == 3 && checkBothPads);
    assert(gameFlags == 0x1800000 && !draws && camera.focalLength == 800);
    assert(camera.eye.w == 1 && camera.target.w == 1 && camera.eye.z < camera.target.z);
    musicReady = true;
    runTasks(0);
    assert(loads == 3 && draws == 1 && texture == 80 && !gameFlags);
    assert(!menu->phase && menu->update == (mode ? selectVersusRoster : selectCoopRoster));

    FallingPanel *panel = (FallingPanel *)createTask(dropRosterPanel, 24000, sizeof(FallingPanel), "Panel");
    panel->menu = menu;
    panel->phase = 0;
    panel->delay = 1;
    panel->speed = 20;
    buildSprite(&panel->sprite, &versusArt[1]);
    int top = panel->sprite.corners[0].y;
    int height = panel->sprite.height;
    dropRosterPanel(panel);
    assert(panel->phase == 0 && !panel->delay);
    dropRosterPanel(panel);
    assert(panel->phase == 1 && panel->sprite.corners[0].y == top);
    dropRosterPanel(panel);
    assert(output.corners[0].y == top + 160 && output.height == height - 24);
    assert(output.corners[1].y == top + 160 + height && texture == 82);
    while (panel->taskFlags & TaskActive) {
        assert(draws < 64);
        dropRosterPanel(panel);
    }
    assert(!output.height && output.corners[0].y > 2192 * 16);
    result = 2;
    destroyTask(menu);
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    for (int mask = 0; mask < 8; ++mask) {
        setMenuRepeatBlock(mask & 1);
        sessionClosing = mask & 2;
        holdFade = mask & 4;
        assert(menuInputBlocked() == !!mask);
        assert(suppressMenuRepeat() == (mask & 1));
    }
    sessionClosing = holdFade = 0;
    setMenuRepeatBlock(0);
    checkSetup(0);
    checkSetup(1);
}
