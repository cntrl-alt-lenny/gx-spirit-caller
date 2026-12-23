/* OS_Init: 15 sequential no-arg subsystem-init/update calls. */

#include <nitro/pxi.h>

extern void OS_InitArena(void);
extern void func_02090b54(void);
extern void OS_InitArenaEx(void);
extern void OS_InitIrqTable(void);
extern void OS_SetIrqStackChecker(void);
extern void OS_InitException(void);
extern void func_02094c70(void);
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
    func_02090b54();
    OS_InitArenaEx();
    OS_InitIrqTable();
    OS_SetIrqStackChecker();
    OS_InitException();
    func_02094c70();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    OS_InitThread();
    OS_InitReset();
    CTRDG_Init();
    CARD_Init();
    PM_Init();
}
