/* OS_Init: 15 sequential no-arg subsystem-init/update calls. */

#include "../game/alarm_ops.h"
#include "../game/cartridge_slot.h"
#include "../game/irq_control.h"
#include "../game/power.h"
#include "../game/system_start.h"
#include <nitro/pxi.h>

extern void OS_SetIrqStackChecker(void);
extern void OS_InitThread(void);
extern void CARD_Init(void);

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
