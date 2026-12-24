/* func_ov002_021d5af0: guard via func_021b3f74; else arg-pack into func_021d46ac
 * (kind 55) with an arg1/arg3 byte-pack and a 0x100-tagged 4th payload. */
#include "ov002_core.h"
extern int func_ov002_021b3f74(int a, int, int, int);
int func_ov002_021d5af0(int arg0, int arg1, int arg2, int arg3, int arg4) {
    int r = func_ov002_021b3f74(arg0, arg1, arg2, arg3);
    if (r == 0) return r;
    return func_ov002_021d46ac((u16)((arg0 ? 0x8000 : 0) | 55),
                               (u16)((u8)arg1 | ((u8)arg3 << 8)),
                               (u16)arg2, (u16)((u8)arg4 | 0x100));
}
