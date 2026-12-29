#include "../../game/network_text.h"


/* Zero-valued words here live in .data, not .bss. */
#pragma explicit_zero_data on
char gGt2EmptyString[4] = "";

char gGt2HostNameLengthAssertText[32] = "len < GTI2_STACK_HOSTLEN_MAX";
