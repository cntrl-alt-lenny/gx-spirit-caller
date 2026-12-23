#include "game/ov004_core.h"

struct func_02033488_struct;
extern void *func_0203268c(void);
extern int func_02033488(struct func_02033488_struct *p);
extern char *func_ov004_021c9d60(int a, int b);
extern int func_ov004_021d8798(void *s, char *text, int flags);
extern void func_ov004_021d7c00(int arg0);
extern int data_ov004_022915e8[];

static inline int entered(Ov004State *self) {
    if (self->entered != 0) {
        self->entered = 0;
        return 1;
    }
    return 0;
}
static inline unsigned int busy(void) {
    int result;
    if (data_ov004_022915e8[0] != 0) result = 1; else result = 0;
    return result;
}
static inline void state(Ov004State *self, int value) {
    self->state = value;
    self->entered = 1;
    self->step = 0;
}

void func_ov004_021d5738(Ov004State *self) {
    int flag;
    flag = entered(self);
    if (flag) {
        func_ov004_021d8798(data_ov004_022915e8, func_ov004_021c9d60(0, 0x16), 4);
    }
    flag = busy();
    if (flag) return;
    if (1 - data_ov004_022915e8[2]) {
        func_02033488(func_0203268c());
        state(self, 0x22);
        func_ov004_021d7c00(0);
    } else {
        state(self, 0x18);
    }
}
