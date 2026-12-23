/* func_ov002_0226b13c: pack (arg2, arg3) low bytes into one halfword and submit a
 * kind-21 request via func_0226ac08. */
#include "ov002_core.h"
extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);
void func_ov002_0226b13c(int arg0, int arg1, int arg2, int arg3) {
    func_ov002_0226ac08(arg0, 21, arg1, (u8)arg2 | ((u8)arg3 << 8));
}
