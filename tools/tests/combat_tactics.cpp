#include "combat_tactics.h"
#include <cassert>

static CombatTactics *const profiles[] = {
    &bs00Tactics, &bs16Tactics, &bs17Tactics,
    &bs01Tactics, &bs02Tactics1, &bs02Tactics2,
    &bs02Tactics3, &bs03Tactics1, &bs03Tactics2,
    &bs04Tactics, &bs05Tactics, &bs05AlternateTactics1,
    &bs05AlternateTactics2, &bs06Tactics1, &bs06Tactics2,
    &bs18Tactics, &bs08Tactics1, &bs08Tactics2,
    &bs10Tactics, &bs11Tactics, &pl20Tactics,
    &pl01Tactics, &pl02Tactics, &bs13Tactics,
    &bs19Tactics, &bs21Tactics, &bs22Tactics,
    &em00SentryTactics, &em00Type47Tactics, &em00Type48Tactics,
    &em00VariantTactics, &em00Type49Tactics, &em00Type50Tactics,
    &em00Type51Tactics, &em02Type52Tactics, &em02Type53Tactics,
    &em02Variant52Tactics, &em02Variant53Tactics, &em03Tactics,
    &em03VariantTactics, &em04Type55Tactics, &em04Type56Tactics,
    &em04Variant55Tactics, &em04Variant56Tactics, &em05Type57Tactics,
    &em05Type58Tactics, &em06Tactics, &em07Tactics,
    &em17Tactics, &em08Tactics, &em09Tactics,
    &em10Tactics, &em11Type65Tactics, &em11Type66Tactics,
    &em12Type67Tactics, &em12Type68Tactics, &em15Tactics,
    &em28Tactics, &em28VariantTactics, &em18Type73Tactics,
    &em18Type74Tactics, &em18Type75Tactics, &em22Tactics,
    &em23Tactics, &em24Tactics, &em25Tactics,
    &em29Tactics, &em00Type109Tactics, &em00Type110Tactics,
    &em30Tactics,
};

static int sample, calls;

int randomBelow(int limit)
{
    assert(limit == 100);
    ++calls;
    return sample;
}

static void checkRow(TacticWeights *row, int count)
{
    assert(row->count == count);
    int hits[18] = {};
    int skipped = 0;
    for (sample = 0; sample < 100; ++sample) {
        int result = rollTactic(row);
        assert(result >= -1 && result < count);
        if (result < 0)
            ++skipped;
        else
            ++hits[result];
    }
    for (int i = 0; i < 18; ++i) {
        int expected = row->weights[i];
        if (row == &em04Variant56Tactics.movement.near && (i == 9 || i == 11))
            expected = 0;
        if (row == &bs22Tactics.movement.far && i == 15)
            expected = 0;
        assert(hits[i] == expected);
    }
    assert(skipped == (row == &bs22Tactics.movement.far ? 10 : 0));
}

static void checkRange(RangeTactics *tactics, int count)
{
    checkRow(&tactics->contact, count);
    checkRow(&tactics->near, count);
    checkRow(&tactics->far, count);
}

int main()
{
    for (unsigned i = 0; i < sizeof(profiles) / sizeof(*profiles); ++i) {
        CombatTactics *profile = profiles[i];
        for (unsigned j = 0; j < i; ++j)
            assert(profiles[j] != profile);
        checkRange(&profile->choice, 2);
        checkRange(&profile->movement, 13);
        checkRange(&profile->attack, 18);
    }
    assert(calls == 63000);
}
