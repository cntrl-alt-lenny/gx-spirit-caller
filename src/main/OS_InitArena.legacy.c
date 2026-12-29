extern int gOsArenaInitialized;

extern unsigned int Os_GetInitialArenaHigh(unsigned int idx);
extern void OS_SetArenaHi(unsigned int idx, unsigned int v);
extern void *Os_GetInitialArenaLow(unsigned int area);
extern void OS_SetArenaLo(unsigned int idx, unsigned int v);

void OS_InitArena(void) {
    unsigned int t;

    if (gOsArenaInitialized != 0) {
        return;
    }
    gOsArenaInitialized = 1;

    t = Os_GetInitialArenaHigh(0);
    OS_SetArenaHi(0, t);
    t = (unsigned int)Os_GetInitialArenaLow(0);
    OS_SetArenaLo(0, t);

    OS_SetArenaLo(2, 0);
    OS_SetArenaHi(2, 0);

    t = Os_GetInitialArenaHigh(3);
    OS_SetArenaHi(3, t);
    t = (unsigned int)Os_GetInitialArenaLow(3);
    OS_SetArenaLo(3, t);

    t = Os_GetInitialArenaHigh(4);
    OS_SetArenaHi(4, t);
    t = (unsigned int)Os_GetInitialArenaLow(4);
    OS_SetArenaLo(4, t);

    t = Os_GetInitialArenaHigh(5);
    OS_SetArenaHi(5, t);
    t = (unsigned int)Os_GetInitialArenaLow(5);
    OS_SetArenaLo(5, t);

    t = Os_GetInitialArenaHigh(6);
    OS_SetArenaHi(6, t);
    t = (unsigned int)Os_GetInitialArenaLow(6);
    OS_SetArenaLo(6, t);
}
