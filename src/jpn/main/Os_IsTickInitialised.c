/* Os_IsTickInitialised: read u16 at gOSi_IsTickInitialised+0x0. */

#include "../game/system_start.h"

extern char gOSi_IsTickInitialised[];

unsigned int Os_IsTickInitialised(void) {
    return *(unsigned short *)gOSi_IsTickInitialised;
}
