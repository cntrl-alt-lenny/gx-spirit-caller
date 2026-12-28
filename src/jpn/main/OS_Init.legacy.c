/* OS_Init: 15 sequential no-arg subsystem-init/update calls. */

#include <nitro/pxi.h>

extern void OS_InitArena(void);
extern void Os_InitLocks(void);
extern void OS_InitArenaEx(void);
extern void OS_InitIrqTable(void);
extern void OS_SetIrqStackChecker(void);
extern void OS_InitException(void);
extern void OS_GiveWramToArm7AndStopDma0(void);
extern void OS_InitVAlarm(void);
extern void OSi_InitVramExclusive(void);
extern void OS_InitThread(void);
extern void OS_InitReset(void);
extern void CTRDG_Init(void);
extern void CARD_Init(void);
extern void PM_Init(void);

void OS_Init(void) {
    OS_InitArena();
    PXI_Init();
    Os_InitLocks();
    OS_InitArenaEx();
    OS_InitIrqTable();
    OS_SetIrqStackChecker();
    OS_InitException();
    OS_GiveWramToArm7AndStopDma0();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    OS_InitThread();
    OS_InitReset();
    CTRDG_Init();
    CARD_Init();
    PM_Init();
}
