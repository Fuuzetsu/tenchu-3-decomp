// Tests of consumers only need the current ID. The queue and service
// lifecycle have their own harness in hosted_match.cpp.
#include "hosted_match.h"

HostedMatch hostedMatch;
MatchProbe::MatchProbe() {}
RetiredSessions::RetiredSessions() {}
HostedMatch::HostedMatch() {}
HostedMatch::~HostedMatch() {}
