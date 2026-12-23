#include "../game/ov004_core.h"

struct func_02033488_struct;
extern void *func_02032638(void);
extern int func_02033438(struct func_02033488_struct *p);
extern char *func_ov004_021c9c80(int a, int b);
extern int func_ov004_021d86ac(void *s, char *text, int flags);
extern void func_ov004_021d7b14(int arg0);
extern int data_ov004_02291388[];

static inline int entered(Ov004State *self) {
    if (self->entered != 0) {
        self->entered = 0;
        return 1;
    }
    return 0;
}
static inline unsigned int busy(void) {
    int result;
    if (data_ov004_02291388[0] != 0) result = 1; else result = 0;
    return result;
}
static inline void state(Ov004State *self, int value) {
    self->state = value;
    self->entered = 1;
    self->step = 0;
}

void func_ov004_021d5658(Ov004State *self) {
    int flag;
    flag = entered(self);
    if (flag) {
        func_ov004_021d86ac(data_ov004_02291388, func_ov004_021c9c80(0, 0x16), 4);
    }
    flag = busy();
    if (flag) return;
    if (1 - data_ov004_02291388[2]) {
        func_02033438(func_02032638());
        state(self, 0x22);
        func_ov004_021d7b14(0);
    } else {
        state(self, 0x18);
    }
}
