/* OS_GiveWramToArm7AndStopDma0: StyleA thunk — two void helper calls. (.legacy.c sp2p3) */
#include <nitro/mi.h>

extern void func_02093c10(unsigned int a);
void OS_GiveWramToArm7AndStopDma0(void) {
    func_02093c10(3);
    MI_StopDma(0);
}
