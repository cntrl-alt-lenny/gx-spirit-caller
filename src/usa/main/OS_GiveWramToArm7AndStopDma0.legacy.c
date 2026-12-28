/* OS_GiveWramToArm7AndStopDma0: StyleA thunk — two void helper calls. (.legacy.c sp2p3) */
#include <nitro/mi.h>

extern void OS_SetWramAllocation(unsigned int a);
void OS_GiveWramToArm7AndStopDma0(void) {
    OS_SetWramAllocation(3);
    MI_StopDma(0);
}
