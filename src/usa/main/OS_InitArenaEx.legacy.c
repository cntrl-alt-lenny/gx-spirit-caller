extern int func_02092a60(int a);
extern void OS_SetArenaHi(int idx, int b);
extern int func_02092974(int area);
extern void OS_SetArenaLo(int idx, int b);
extern int OS_GetConsoleType(void);
extern void OS_SetProtectionRegion1(unsigned int val);
extern void OS_SetProtectionRegion2(unsigned int val);
extern int data_021a654c;

void OS_InitArenaEx(void) {
    OS_SetArenaHi(2, func_02092a60(2));
    OS_SetArenaLo(2, func_02092974(2));

    if (data_021a654c != 0) {
        if ((OS_GetConsoleType() & 0x3) != 1) {
            return;
        }
    }

    OS_SetProtectionRegion1(0x0200002b);
    OS_SetProtectionRegion2(0x023e0021);
}
