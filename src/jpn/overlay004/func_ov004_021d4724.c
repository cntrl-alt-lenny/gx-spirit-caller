#include "../game/ov004_core.h"

extern char *func_ov004_021c9c80(int a, int b);
extern int func_ov004_021d86ac(void *ctx, char *value, int flags);
extern void func_ov004_021d3f24(void *rec);
extern int data_ov004_02291388;

static inline int take_pending(Ov004State *p) {
    if (p->entered != 0) {
        p->entered = 0;
        return 1;
    }
    return 0;
}

static inline unsigned int is_busy(void) {
    int result; if (data_ov004_02291388 != 0) result = 1; else result = 0; return result;
}

void func_ov004_021d4724(Ov004State *p) {
    if (take_pending(p)) {
        func_ov004_021d86ac(&data_ov004_02291388, func_ov004_021c9c80(0, 0x10), 2);
    }
    if (is_busy() != 0) return;
    func_ov004_021d3f24(p);
}
