extern int data_021a6628;

extern unsigned int func_02092b48(unsigned int idx);
extern void OS_SetArenaHi(unsigned int idx, unsigned int v);
extern unsigned int func_02092a5c(unsigned int area);
extern void OS_SetArenaLo(unsigned int idx, unsigned int v);

void OS_InitArena(void) {
    unsigned int t;

    if (data_021a6628 != 0) {
        return;
    }
    data_021a6628 = 1;

    t = func_02092b48(0);
    OS_SetArenaHi(0, t);
    t = func_02092a5c(0);
    OS_SetArenaLo(0, t);

    OS_SetArenaLo(2, 0);
    OS_SetArenaHi(2, 0);

    t = func_02092b48(3);
    OS_SetArenaHi(3, t);
    t = func_02092a5c(3);
    OS_SetArenaLo(3, t);

    t = func_02092b48(4);
    OS_SetArenaHi(4, t);
    t = func_02092a5c(4);
    OS_SetArenaLo(4, t);

    t = func_02092b48(5);
    OS_SetArenaHi(5, t);
    t = func_02092a5c(5);
    OS_SetArenaLo(5, t);

    t = func_02092b48(6);
    OS_SetArenaHi(6, t);
    t = func_02092a5c(6);
    OS_SetArenaLo(6, t);
}
