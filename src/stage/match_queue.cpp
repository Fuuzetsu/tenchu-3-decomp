#include "hosted_match.h"

extern "C" int memcmp(const void *first, const void *second, unsigned size);

RetiredSessions::RetiredSessions()
{
    last = 0;
    first = 0;
}

RetiredSession *RetiredSessions::front()
{
    return first;
}

void RetiredSessions::add(const NetworkSessionId *id, unsigned now)
{
    RetiredSession *entry = new RetiredSession;
    entry->id = *id;
    entry->stopped = now;
    entry->next = 0;
    if (last)
        last->next = entry;
    last = entry;
    if (!first)
        first = entry;
}

void RetiredSessions::remove(const NetworkSessionId *id)
{
    RetiredSession *previous = 0;
    for (RetiredSession *entry = first; entry; entry = entry->next) {
        if (!memcmp(&entry->id, id, sizeof(*id))) {
            if (previous)
                previous->next = entry->next;
            else
                first = entry->next;
            if (entry == last)
                last = previous;
            delete entry;
            break;
        }
        previous = entry;
    }
}

void RetiredSessions::pop()
{
    RetiredSession *entry = first;
    if (entry) {
        first = entry->next;
        delete entry;
        if (!first)
            last = 0;
    }
}

MatchProbe::MatchProbe()
{
    bytes = 0;
    payload = 0;
}

void *MatchProbe::data() { return payload; }
unsigned short MatchProbe::size() { return bytes; }
