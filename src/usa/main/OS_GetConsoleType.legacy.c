#include "../game/system_start.h"
#include "../game/system_values.h"

/* OS_GetConsoleType: set and return the console type. */

unsigned int OS_GetConsoleType(void) {
    gOsConsoleType = 0x82000001;
    return gOsConsoleType;
}
