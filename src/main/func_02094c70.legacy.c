/* func_02094c70: StyleA thunk — two void helper calls. (.legacy.c sp2p3) */
#include <nitro/mi.h>

extern void func_02093c10(int a);
void func_02094c70(void) {
    func_02093c10(3);
    MI_StopDma(0);
}
