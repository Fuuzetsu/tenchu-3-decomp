// Hosts and guests store the two displayed choices in adjacent but
// different slots. Both columns show the same connection rating.
offset = 28;
if (sessionQuality == 0)
    offset = 26;
else if (sessionQuality == 2)
    offset = 28;
else
    offset = 27;
if (isSessionHost()) {
    i = current->rankFilter;
    j = current->rule;
} else {
    i = current->rule;
    j = current->access;
}
