#include "../game/os_state.h"
#include "../game/stack_layout.h"
#include "../game/system_start.h"

/* The end of a memory area at the start of the program; Os_GetInitialArenaLow has the other end.
 * Area 4 is DTCM, up to where the stack of the main thread begins.
 * Exception allowed by the owner: the two stack sizes are constants of the linker, because the
 * original loads them as addresses and subtracts them at run time; it also tests the main one. */
unsigned int Os_GetInitialArenaHigh(unsigned int area) {
    switch (area) {
    case 0:
        return 0x023e0000;
    case 2:
        if (!gOsExtendedArenaEnabled || (OS_GetConsoleType() & 3) == 1) {
            return 0;
        }
        return 0x02700000;
    case 3:
        return 0x02000000;
    case 4: {
        unsigned int dtcm = (unsigned int)gDtcmStart;
        unsigned int stackTop = MAIN_STACK_TOP;

        if (MAIN_STACK_SIZE == 0) {
            return dtcm < DTCM_FREE_START ? DTCM_FREE_START : dtcm;
        }
        if (MAIN_STACK_SIZE < 0) {
            return DTCM_FREE_START - MAIN_STACK_SIZE;
        }
        return stackTop - MAIN_STACK_SIZE;
    }
    case 5:
        return 0x027ff680;
    case 6:
        return 0x037f8000;
    default:
        return 0;
    }
}
