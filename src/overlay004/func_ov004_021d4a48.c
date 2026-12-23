#include "game/ov004_core.h"

typedef unsigned long long u64;
extern char data_ov004_02209fd0[];
extern void *func_0203268c(void);
extern u64 func_02033308(void *p);
extern void func_ov004_021d3e9c(u32 *out, u64 value);
extern int OS_SNPrintf(char *buffer, int bufsz, const char *format, ...);

static inline int take_flag(Ov004State *p) {
    int result;
    if (p->entered != 0) {
        p->entered = 0;
        result = 1;
    } else result = 0;
    return result;
}

void func_ov004_021d4a48(Ov004State *p) {
    u32 out[3];
    if (take_flag(p) != 0) {
        func_ov004_021d3e9c(out, func_02033308(func_0203268c()));
        OS_SNPrintf(p->text, 0x200, data_ov004_02209fd0, out[0], out[1], out[2]);
    }
    p->state = 0x18;
    p->entered = 1;
    p->step = 0;
}
