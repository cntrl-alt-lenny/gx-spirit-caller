#include "../../game/network_text.h"


/* Zero-valued words here live in .data, not .bss. */
#pragma explicit_zero_data on
char gGpiEmptyPeerPayload[4] = "";

char gGpiPeerMessageHeaderFormat[16] = "\\len\\%d\\msg\\\n";
