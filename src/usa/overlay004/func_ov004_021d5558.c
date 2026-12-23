#include "../game/ov004_core.h"

typedef struct { char p0[0xeac]; unsigned int flags; } Ctx;

extern int data_ov004_02291388[];
extern void *func_02032638(void);
extern int func_02033470(void *p);
extern char *func_ov004_021c9c80(int a, int b);
extern int func_ov004_021d3c4c(void *rec, int flags);
extern int func_ov004_021d86ac(void *rec, char *text, int flags);

void func_ov004_021d5558(Ov004State *self) {
    int flag;
    if (self->entered != 0) {
        self->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d86ac(data_ov004_02291388, func_ov004_021c9c80(0, 0x17), 0);
    }
    if (func_02033470(func_02032638()) == 0) return;
    if (((Ctx *)func_02032638())->flags & 0x100 ? 1 : 0) {
        func_ov004_021d3c4c(self, 2);
        ((Ctx *)func_02032638())->flags &= ~0x100;
    }
    func_ov004_021d86ac(data_ov004_02291388, func_ov004_021c9c80(0, 0x18), 2);
    self->state = 0x29;
    self->entered = 1;
    self->step = 0;
}
