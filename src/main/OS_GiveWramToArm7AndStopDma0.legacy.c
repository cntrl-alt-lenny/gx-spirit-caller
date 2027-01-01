#include "game/system_start.h"
#include <nitro/mi.h>

void OS_GiveWramToArm7AndStopDma0(void) {
    OS_SetWramAllocation(3);
    MI_StopDma(0);
}
