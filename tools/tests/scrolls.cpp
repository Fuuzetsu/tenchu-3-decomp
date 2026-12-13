#include "timed_flash.h"

static unsigned flashDraws, lastFlash;
void drawScreenQuad(int depth, unsigned color, int blend, int option)
{
    assert(depth == 0xffffff && (color & 0xffffff) == 0x808080 && blend == 1 && option == 1);
    lastFlash = color >> 24;
    ++flashDraws;
}

static void checkFlash(int hold, int fade)
{
    Task *task = taskHead->next;
    while (task && task->update != updateTimedFlash)
        task = task->next;
    assert(task && task->alternate == redrawTimedFlash);
    auto *flash = static_cast<TimedFlash *>(task);
    assert(flashDraws == 1 && lastFlash == 255 && !flash->phase);
    for (int i = 1; i < hold; ++i) {
        flash->update(flash);
        assert(lastFlash == 255 && flash->phase == 1);
    }
    for (int i = 1; i <= fade; ++i) {
        flash->update(flash);
        assert(flash->phase == 3 && flash->fade == fade - i);
        unsigned alpha = 255 - i * (255 / fade);
        assert(lastFlash == alpha);
        flash->alternate(flash);
        assert(lastFlash == alpha && flash->fade == fade - i);
    }
    if (fade || hold)
        assert(flashDraws == unsigned((hold ? hold : 1) + 2 * fade));
    flash->update(flash);
    assert(flash->phase == 4 && (flash->taskFlags & TaskActive));
    flash->alternate(flash);
    assert(!(flash->taskFlags & TaskActive));
    unlinkTask(flash);
}

static void checkScrolls()
{
    for (int model : {5, 6, 9}) {
        selectForUse(15, useKaryuScroll);
        actor.animations[218].modelId = model;
        scrollShakes = 0;
        assert(useActorItem(&actor) && actor.phase == 1);
        auto *scroll = actor.interactionItem;
        actor.lighting.frame = model == 6 ? 109 : 101;
        actor.updateAction(&actor);
        assert(!scrollShakes && actor.interactionItem == scroll);
        ++actor.lighting.frame;
        actor.updateAction(&actor);
        auto *body = static_cast<WorldItem *>(itemManager->first);
        assert(scrollShakes == 1 && !actor.interactionItem && (scroll->flags & RetireItem));
        assert(body != scroll && body->areaEffect.ring == &ring);
        actor.flags |= AnimationEnded;
        actor.updateAction(&actor);
        assert(actor.action == 3);
        releaseWorldItem(body);
        releaseWorldItem(scroll);

        for (int hz : {60, 50}) {
            for (int id : {17, 20, 29}) {
                bool disguise = id != 17;
                selectForUse(id, disguise ? useDisguise : useCamouflageScroll);
                actor.type->appearance = model;
                actor.animations[218].modelId = model;
                gameFlags = hz == 50 ? Timing50Hz : 0;
                currentStage = 2;
                stageEventIndex = id == 29 ? 2 : 0;
                flashDraws = appearanceId = revivalChanges = 0;
                assert(useActorItem(&actor));
                scroll = actor.interactionItem;
                assert(actor.phase == 1 && actor.animation == 218 && scroll->category == id + ItemCodeBase);
                assert(actor.events[0].frame == (model == 6 ? 10 : model == 9 ? 24 : 36));
                actor.flags |= AnimationEnded;
                actor.updateAction(&actor);
                assert(eventList == actor.events && revivalChanges == 1);
                assert(!actor.interactionItem && (scroll->flags & RetireItem));
                checkFlash(hz == 50 ? 3 : 4, hz == 50 ? 8 : 10);
                if (disguise) {
                    assert(!appearanceId);
                    actor.updateAction(&actor);
                    int expected = model == 6 ? 36 : model == 9 ? 35 : id == 29 ? 36 : 35;
                    assert(appearanceId == expected && actor.appearanceTimer == hz * 20);
                    assert(actor.statusFlags & 32);
                } else {
                    assert(actor.fadeTimer == hz * 15 && (actor.statusFlags & 8));
                    assert(actor.lighting.flags & 0x20000);
                }
                assert(actor.scrollDelay == hz/2);
                for (int i = 0; i <= hz/2; ++i)
                    actor.updateAction(&actor);
                assert(actor.action == 3 && !(actor.lighting.motionFlags & 1));
                if (disguise) {
                    actor.appearanceTimer = 0;
                    updateActorTimers(&actor);
                    assert(revivalChanges == 2 && appearanceId != model && actor.appearanceTimer == -1);
                    updateActorTimers(&actor);
                    assert(!(actor.statusFlags & 32) && appearanceId == model);
                } else {
                    actor.fadeTimer = 0;
                    updateActorTimers(&actor);
                    assert(revivalChanges == 2 && !(actor.lighting.flags & 0x20000) && !(actor.statusFlags & 8));
                }
                releaseWorldItem(scroll);
            }
        }
    }
    stageEventIndex = gameFlags = currentStage = 0;
    flashDraws = 0;
    assert(!startTimedFlash(0, 0));
    checkFlash(0, 0);
}
