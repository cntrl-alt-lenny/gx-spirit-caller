/* OS_GiveWramToArm7AndStopDma0: StyleA thunk — two void helper calls. (.legacy.c sp2p3) */
#include "../game/system_start.h"
#include <nitro/mi.h>

void OS_GiveWramToArm7AndStopDma0(void) {
    OS_SetWramAllocation(3);
    MI_StopDma(0);
}
