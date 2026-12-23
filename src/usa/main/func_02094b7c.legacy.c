/* func_02094b7c: StyleA thunk — two void helper calls. (.legacy.c sp2p3) */
#include <nitro/mi.h>

extern void func_02093b1c(int a);
void func_02094b7c(void) {
    func_02093b1c(3);
    MI_StopDma(0);
}
