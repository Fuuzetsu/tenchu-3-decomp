#include "audio.h"
#include "movie.h"
#include "packet_api.h"
#include "settings.h"
#include "tutorial.h"

void showTutorialClip(void *data)
{
    TutorialMenu *current = (TutorialMenu *)data;
    int i;
    SpritePacket *part;
    // The old clip lookup survives even though the movie now opens by path.
    TutorialClip *range = &(releaseLanguage == Japanese ? japaneseClips : localizedClips)
        [current->category][current->lesson];
    (void)range;

    switch (current->phase) {
    case 0:
        for (i = 0; i < 6; ++i) {
            buildSprite(&current->art.frame[i], &tutorialFrame[i]);
            prepareSprite(&current->art.frame[i], 2);
        }
        buildSprite(&current->art.caption, &tutorialCaptions[current->category][current->lesson]);
        prepareSprite(&current->art.caption, 2);
        buildSprite(&current->art.diagram, &tutorialDiagram);
        prepareSprite(&current->art.diagram, 2);
        openMovie(tutorialMovies[current->category][current->lesson], 1);
        setMovieRate(30);
        movieFullScreen = 0;
        buildSprite(&current->art.viewport, &tutorialViewport);
        prepareSprite(&current->art.viewport, 2);
        ++current->phase;
        // Fall through.
    case 1:
        ++current->phase;
        break;
    case 2:
        if ((sharedPressed & cancelButton) || (sharedPressed & (ButtonB | Back))) {
            closeMovie();
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            current->focus = 1;
            current->phase = 1;
            current->update = runTutorial;
        }
        break;
    }

    uploadResultPage(current->art.pages[1], 0);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    for (i = 0; i < 5; ++i) {
        packetCursor = setPacketTexture(packetCursor, current->art.frame[i].texture);
        packetCursor = submitSprite(packetCursor, &current->art.frame[i]);
    }
    packetCursor = packetState(packetCursor, 0);
    part = &current->art.caption;
    uploadResultPage(current->legacySlots[part->texture], 0);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, part->texture);
    packetCursor = submitSprite(packetCursor, part);
    packetCursor = packetState(packetCursor, 0);
    setPacketBlend(0, PacketClamped);
    packetCursor = setPacketTexture(packetCursor, tutorialDiagrams[current->category][current->lesson]);
    packetCursor = submitSprite(packetCursor, &current->art.diagram);
    setPacketBlend(0, PacketTranslucent);
    part = &current->art.frame[5];
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 7);
    packetCursor = submitSprite(packetCursor, part);
    packetCursor = packetState(packetCursor, 0);
    advanceMovie();
    // Convert from fixed-point menu coordinates and include the 16-line Xbox inset.
    movieRect[0] = (float)((current->art.viewport.corners[0].x >> 4) - 1728);
    movieRect[1] = (float)(((current->art.viewport.corners[0].y >> 4) - 1936) * 2 + 16);
    movieRect[2] = (float)((current->art.viewport.corners[1].x >> 4) - 1728);
    movieRect[3] = (float)(((current->art.viewport.corners[1].y >> 4) - 1936) * 2 + 16);
}
