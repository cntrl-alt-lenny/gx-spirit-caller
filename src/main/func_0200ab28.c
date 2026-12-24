/* func_0200ab28: shape-clone of func_0200aae4 — same flag-dispatch but
 * calls func_020085e4 instead of func_02008548 on the bit-3 path.
 * See func_0200aae4.c for full asm/shape notes.
 */

#include <nitro/types.h>

typedef struct {
    u8  _pad[0x54];
    u16 flags;
} state_0200ab28_t;

extern state_0200ab28_t data_02104bac;
extern int func_020085e4(void);
extern void func_0200aa60(void);

int func_0200ab28(void) {
    if (data_02104bac.flags & 0x8) {
        func_020085e4();
        return 1;
    }
    if (data_02104bac.flags & 0x2f07) {
        return 1;
    }
    func_0200aa60();
    return 0;
}
