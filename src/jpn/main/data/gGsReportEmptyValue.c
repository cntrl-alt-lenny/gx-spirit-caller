#include "../../game/network_text.h"


/* Zero-valued words here live in .data, not .bss. */
#pragma explicit_zero_data on
char gGsReportEmptyValue[4] = "";

char gGsReportIndexedKeyFormat[8] = "%s%d";
