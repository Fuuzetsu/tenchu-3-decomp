#include "audio.h"
#include "file_api.h"

TrackEntry::TrackEntry(unsigned short id, unsigned short count)
{
    track = id;
    plays = count;
}

bool TrackEntry::operator==(const TrackEntry &other) const
{
    return track == other.track;
}

int GameAudio::openTrack(unsigned short id)
{
    if (id >= 66)
        id = 0;
    track = id;
    path = AudioPath("z:\\BGM\\") + trackNames[track];
    musicState = MusicLoading;

    TrackIterator cached = findTrack(tracks.begin(), tracks.end(), TrackEntry(track, 0));
    unsigned short plays = 0;
    if (cached != tracks.end()) {
        loadState = 1;
        plays = (*cached).plays + 1;
        // Force a fresh extraction on the sixth request.
        if (plays > 5) {
            DeleteFileA((AudioPath("z:\\BGM\\") + trackNames[track]).c_str());
            loadState = 0;
            plays = 1;
        }
        tracks.erase(cached);
    } else {
        loadState = 0;
        plays = 1;
    }

    // Oldest request first. A cache hit moves its entry to the back.
    while (tracks.size() >= 10) {
        DeleteFileA((AudioPath("z:\\BGM\\") + trackNames[tracks[0].track]).c_str());
        tracks.erase(tracks.begin());
    }
    tracks.push_back(TrackEntry(track, plays));
    return 0;
}
