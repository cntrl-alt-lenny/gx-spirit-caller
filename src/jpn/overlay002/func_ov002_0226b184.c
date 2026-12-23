/* func_ov002_0226b184: forward to func_ov002_0226ac08 with kind 22, (u16)arg1,
 * and (u16)(arg2-1). Tail-call. */
#include "ov002_core.h"
extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);
void func_ov002_0226b184(int arg0, int arg1, int arg2) {
    func_ov002_0226ac08(arg0, 22, (u16)arg1, (u16)(arg2 - 1));
}
