/* Differs from Europe: area 0 starts at 0x022d28a0; in Europe it starts 0xe0 bytes later. */
#include "../game/os_state.h"
#include "../game/system_start.h"

void *Os_GetInitialArenaLow(unsigned int area) {
    switch (area) {
    case 0:
        return (void *)0x022d28a0;
    case 2:
        if (!gOsExtendedArenaEnabled || (OS_GetConsoleType() & 3) == 1) {
            return 0;
        }
        return (void *)0x023e0000;
    case 3:
        return (void *)0x01ff8880;
    case 4:
        return (void *)0x027e0620;
    case 5:
        return (void *)0x027ff000;
    case 6:
        return (void *)0x037f8000;
    default:
        return 0;
    }
}
