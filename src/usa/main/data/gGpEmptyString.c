#include "../../game/network_text.h"


/* Zero-valued words here live in .data, not .bss. */
#pragma explicit_zero_data on
char gGpEmptyString[4] = "";

char gGpInvalidFunctionError[16] = "Invalid func.";
