#include "linkage.h"
#include "session_transport.h"

DATA_SECTION SessionSocket discoverySocket(-1);
DATA_SECTION SessionSocket datagramSocket(-1);
DATA_SECTION SessionSocket streamSocket(-1);
