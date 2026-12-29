extern unsigned int Os_GetInitialArenaHigh(unsigned int area);
extern void OS_SetArenaHi(unsigned int idx, unsigned int b);
extern void *Os_GetInitialArenaLow(unsigned int area);
extern void OS_SetArenaLo(unsigned int idx, unsigned int b);
extern unsigned int OS_GetConsoleType(void);
extern void OS_SetProtectionRegion1(unsigned int val);
extern void OS_SetProtectionRegion2(unsigned int val);
extern int gOsExtendedArenaEnabled;

void OS_InitArenaEx(void) {
    OS_SetArenaHi(2, Os_GetInitialArenaHigh(2));
    OS_SetArenaLo(2, (unsigned int)Os_GetInitialArenaLow(2));

    if (gOsExtendedArenaEnabled != 0) {
        if ((OS_GetConsoleType() & 0x3) != 1) {
            return;
        }
    }

    OS_SetProtectionRegion1(0x0200002b);
    OS_SetProtectionRegion2(0x023e0021);
}
