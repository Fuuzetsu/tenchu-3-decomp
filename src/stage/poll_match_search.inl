    int status;
    if (state == SearchIdle)
        return 0;
    if (state == SearchFinished)
        return result;
    if (state == MeasuringQuality) {
        for (unsigned i = 0; i < size(); ++i) {
            if (!at(i)->quality && (checks->replies[i].flags & 1))
                at(i)->quality = &checks->replies[i];
        }
        if (!checks->pending) {
            state = SearchFinished;
            return result;
        }
        return 0;
    }
    if (state == CheckingHosts) {
        if (!checks->pending) {
            unsigned checked = size();
            unsigned destination = 0;
            for (unsigned probe = 0; probe < checked; ++probe) {
                if ((checks->replies[probe].flags & 2) && !(checks->replies[probe].flags & 4)) {
                    at(destination)->quality = &checks->replies[probe];
                    ++destination;
                } else
                    erase(destination);
            }
            state = SearchFinished;
            return result;
        }
        return 0;
    }

    status = XOnlineTaskContinue(handle);
    if (status) {
        result = status;
        state = SearchFinished;
        if (status >= 0) {
            MatchResult **matches;
            unsigned available;
            status = XOnlineMatchSearchGetResults(handle, &matches, &available);
            if (status >= 0) {
                resize(available);
                for (unsigned i = 0; i < available; ++i) {
                    MatchResult *match = matches[i];
                    entries[i].id = match->id;
                    entries[i].key = match->key;
                    entries[i].address = match->address;
                    entries[i].publicUsed = match->publicUsed;
                    entries[i].publicFree = match->publicFree;
                    entries[i].privateUsed = match->privateUsed;
                    entries[i].privateFree = match->privateFree;
#ifdef PUBLIC_SEARCH
                    status = XOnlineMatchSearchParse(matches[i], 3, matchColumns, &entries[i]);
#endif
                    entries[i].quality = 0;
                    addresses[i] = &entries[i].address;
                    ids[i] = &entries[i].id;
                    keys[i] = &entries[i].key;
                }
                if (available) {
                    int error = XNetQosLookup(available, addresses, ids, keys, 0, 0, 0, 0,
                                              64000, 0, 0, &checks);
                    if (!error)
                        state = CheckingHosts;
                }
            }
        }
        XOnlineTaskClose(handle);
        handle = 0;
    }
    return status;
