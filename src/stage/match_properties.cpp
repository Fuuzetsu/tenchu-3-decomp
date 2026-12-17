#include "hosted_match.h"

extern "C" void *memset(void *out, int value, unsigned size);
extern "C" unsigned short *wcscpy(unsigned short *out, const unsigned short *text);

enum MatchField { ModeField, NameField, RankFilterField, RuleField, RankField };

void HostedMatch::resetProperties()
{
    memset(properties, 0, sizeof(properties));
    properties[ModeField].id = 1;
    properties[NameField].id = 0x100002;
    properties[NameField].text = name;
    name[0] = 0;
    properties[RankFilterField].id = 3;
    properties[RuleField].id = 4;
    properties[RankField].id = 6;
}

void HostedMatch::setMode(long long mode)
{
    properties[ModeField].number = mode;
    properties[ModeField].changed = 1;
}

void HostedMatch::setName(const unsigned short *text)
{
    wcscpy(name, text);
    properties[NameField].changed = 1;
}

void HostedMatch::setRankFilter(long long filter)
{
    properties[RankFilterField].number = filter;
    properties[RankFilterField].changed = 1;
}

void HostedMatch::setRule(long long rule)
{
    properties[RuleField].number = rule;
    properties[RuleField].changed = 1;
}

void HostedMatch::setRank(long long rank)
{
    properties[RankField].number = rank;
    properties[RankField].changed = 1;
}
