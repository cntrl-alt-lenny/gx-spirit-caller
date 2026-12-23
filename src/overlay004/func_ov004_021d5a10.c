#include "game/ov004_core.h"

extern void *func_0203268c(void);
extern int func_02033544(void *p);
extern int func_0203354c(void *p);
extern int func_02034114(int p, int b);
extern char *func_0202c0c0(int id);
extern void func_ov004_021d3b74(void *rec, int arg1, int arg2, int arg3, char *arg5);

void func_ov004_021d5a10(Ov004State *self) {
    int a, b, flag;
    if (self->entered != 0) {
        self->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        a = func_0203354c(func_0203268c());
        b = func_02033544(func_0203268c());
        self->unk48 = func_02034114(a, b);
        func_ov004_021d3b74(self, b, 0, self->unk48, func_0202c0c0(0x675));
    }
}
