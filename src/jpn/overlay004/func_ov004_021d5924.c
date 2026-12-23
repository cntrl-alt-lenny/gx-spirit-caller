#include "../game/ov004_core.h"

extern void *func_02032638(void);
extern int func_020334f4(void *p);
extern int func_020334fc(void *p);
extern int func_020340c4(int p, int b);
extern char *func_0202c06c(int id);
extern void func_ov004_021d3a94(void *rec, int arg1, int arg2, int arg3, char *arg5);

void func_ov004_021d5924(Ov004State *self) {
    int a, b, flag;
    if (self->entered != 0) {
        self->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        a = func_020334fc(func_02032638());
        b = func_020334f4(func_02032638());
        self->unk48 = func_020340c4(a, b);
        func_ov004_021d3a94(self, b, 0, self->unk48, func_0202c06c(0x675));
    }
}
