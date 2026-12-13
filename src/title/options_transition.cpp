#include "options.h"
#include "packet_api.h"
#include "save.h"
#include "settings.h"

extern SpritePacket *spriteBuffer;

enum { SlideDistance = 452 << 4, RowDistance = 240 << 4, TransitionSteps = 8 };

void enterOptionPage(void *data)
{
    OptionsTask *task = (OptionsTask *)data;
    OptionPage *screen = &(releaseLanguage == Japanese ? japaneseOptionPages : localizedOptionPages)[task->page];
    SpritePacket *out;
    OptionMove *step;
    unsigned base;
    signed char mark;
    int k;
    switch (task->phase) {
    case 0:
        task->count = screen->count;
        task->layout = screen->art;
        for (k = 0; k < task->count; ++k) {
            out = &task->art.sprites[k];
            step = &screen->incoming[k];
            buildSprite(out, &task->layout[k]);
            switch (step->type) {
            case OptionMove::ExpandX:
                out->corners[0].x += out->width / 2;
                out->corners[1].x -= out->width / 2;
                break;
            case OptionMove::ExpandY:
                out->corners[0].y += out->height / 2;
                out->corners[1].y -= out->height / 2;
                break;
            case OptionMove::Wipe:
                out->corners[0].x += SlideDistance;
                out->uv[0].u += SlideDistance;
                break;
            case OptionMove::Slide:
                out->corners[0].x += SlideDistance;
                out->corners[1].x = out->corners[0].x + out->width;
                break;
            case OptionMove::FadeIn:
                out->rgba &= 0xffffff;
                break;
            case OptionMove::Stagger:
            case OptionMove::IfUnlocked:
                out->corners[0].x += RowDistance;
                out->corners[1].x = out->corners[0].x + out->width;
                switch (task->page) {
                case 0: case 1: case 2: case 3: case 4:
                    mark = task->cursor;
                    break;
                case 7:
                    mark = 1;
                    break;
                default:
                    mark = task->row;
                    break;
                }
                // Sliding rows keep their target opacity in the unused height field.
                out->height = mark == step->delay ? 128 : out->rgba >> 24;
                out->delay = step->delay;
                out->rgba &= 0xffffff;
                break;
            case OptionMove::Cursor:
                out->corners[0].y += ((task->page < 5 ? task->cursor * 24 : task->row * 30) >> 1) << 4;
                out->corners[1].y = out->corners[0].y + out->height;
                out->rgba &= 0xffffff;
                out->delay = step->delay;
                break;
            case OptionMove::Slider:
                out->corners[0].x += ((step->delay ? gameSave.data.effectsVolume : gameSave.data.musicVolume) * 176 << 4) / 100;
                out->corners[1].x = out->corners[0].x + out->width;
                out->rgba &= 0xffffff;
                break;
            }
        }
        task->frames = screen->duration;
        ++task->phase;
        // Fall through.
    case 1:
        for (k = 0; k < task->count; ++k) {
            out = &task->art.sprites[k];
            step = &screen->incoming[k];
            switch (step->type) {
            case OptionMove::ExpandX:
                if (out->corners[0].x > ((task->layout[k].x + 1728) << 4)) {
                    out->corners[0].x -= out->width / 2 / TransitionSteps;
                    out->corners[1].x += out->width / 2 / TransitionSteps;
                }
                break;
            case OptionMove::ExpandY:
                if (out->corners[0].y > (((task->layout[k].y >> 1) + 1936) << 4)) {
                    out->corners[0].y -= out->height / 2 / TransitionSteps;
                    out->corners[1].y += out->height / 2 / TransitionSteps;
                }
                break;
            case OptionMove::Wipe:
                if (out->corners[0].x > ((task->layout[k].x + 1728) << 4)) {
                    out->corners[0].x -= SlideDistance / TransitionSteps;
                    out->uv[0].u -= SlideDistance / TransitionSteps;
                }
                break;
            case OptionMove::Slide:
                if (out->corners[0].x > ((task->layout[k].x + 1728) << 4)) {
                    out->corners[0].x -= SlideDistance / TransitionSteps;
                    out->corners[1].x = out->corners[0].x + out->width;
                }
                break;
            case OptionMove::FadeIn:
                base = task->layout[k].rgba;
                if (out->rgba < base)
                    out->rgba += (base & 0xff000000) / TransitionSteps;
                break;
            case OptionMove::IfUnlocked:
                if (!(progress.unlocks & 4))
                    break;
                // Fall through.
            case OptionMove::Stagger:
                if (out->delay)
                    --out->delay;
                else if ((int)(out->rgba >> 24) < out->height) {
                    out->corners[0].x -= RowDistance / TransitionSteps;
                    out->corners[1].x = out->corners[0].x + out->width;
                    out->rgba += ((unsigned)out->height << 24) / TransitionSteps;
                }
                break;
            case OptionMove::Cursor:
                if (out->delay)
                    --out->delay;
                else {
                    base = task->layout[k].rgba;
                    if (out->rgba < base)
                        out->rgba += (base & 0xff000000) / TransitionSteps;
                }
                break;
            }
        }
        if (--task->frames <= 0) {
            task->phase = 0;
            task->update = screen->run;
        }
        break;
    }
    out = spriteBuffer;
    packetCursor = resetPacketBlend(packetCursor);
    for (k = 0; k < task->count; ++k) {
        *out = task->art.sprites[k];
        prepareSprite(out, 2);
        packetCursor = setPacketTexture(packetCursor, out->texture);
        packetCursor = submitSprite(packetCursor, out);
    }
    packetCursor = packetState(packetCursor, 0);
}

void leaveOptionPage(void *data)
{
    OptionsTask *task = (OptionsTask *)data;
    // The destination page describes the outgoing animation for the current sprites.
    // Both languages share these moves, so this pass always uses the localized table.
    OptionPage *screen = &localizedOptionPages[task->page];
    SpritePacket *out;
    OptionMove *step;
    unsigned base;
    int k;
    switch (task->phase) {
    case 0:
        task->frames = 9;
        ++task->phase;
        // Fall through.
    case 1:
        for (k = 0; k < task->count; ++k) {
            out = &task->art.sprites[k];
            step = &screen->outgoing[k];
            switch (step->type) {
            case OptionMove::ExpandX:
                if (out->corners[0].x < out->corners[1].x) {
                    out->corners[0].x += out->width / 2 / TransitionSteps;
                    out->corners[1].x -= out->width / 2 / TransitionSteps;
                }
                break;
            case OptionMove::ExpandY:
                if (out->corners[0].y < out->corners[1].y) {
                    out->corners[0].y += out->height / 2 / TransitionSteps;
                    out->corners[1].y -= out->height / 2 / TransitionSteps;
                }
                break;
            case OptionMove::Wipe:
                if (out->corners[0].x < ((task->layout[k].x + 1728 + 452) << 4)) {
                    out->corners[0].x += SlideDistance / TransitionSteps;
                    out->uv[0].u += SlideDistance / TransitionSteps;
                }
                break;
            case OptionMove::Slide:
                if (out->corners[0].x < ((task->layout[k].x + 1728 + 452) << 4)) {
                    out->corners[0].x += SlideDistance / TransitionSteps;
                    out->corners[1].x = out->corners[0].x + out->width;
                }
                break;
            case OptionMove::FadeIn:
                base = task->layout[k].rgba;
                if (out->rgba > (base & 0xffffff))
                    out->rgba -= (base & 0xff000000) / TransitionSteps;
                break;
            case OptionMove::IfUnlocked:
                if (!(progress.unlocks & 4))
                    break;
                // Fall through.
            case OptionMove::Stagger:
            case OptionMove::Cursor:
                base = task->layout[k].rgba;
                if (out->rgba > (base & 0xffffff)) {
                    out->corners[0].x -= (60 << 4) / TransitionSteps;
                    out->corners[1].x = out->corners[0].x + out->width;
                    out->rgba -= (base & 0xff000000) / TransitionSteps;
                }
                break;
            case OptionMove::Slider:
                out->rgba = task->layout[k].rgba & 0xffffff;
                break;
            }
        }
        if (--task->frames <= 0) {
            task->column = -1;
            task->phase = 0;
            task->update = enterOptionPage;
        }
        break;
    }
    out = spriteBuffer;
    packetCursor = resetPacketBlend(packetCursor);
    for (k = 0; k < task->count; ++k) {
        *out = task->art.sprites[k];
        prepareSprite(out, 2);
        packetCursor = setPacketTexture(packetCursor, out->texture);
        packetCursor = submitSprite(packetCursor, out);
    }
    packetCursor = packetState(packetCursor, 0);
}
