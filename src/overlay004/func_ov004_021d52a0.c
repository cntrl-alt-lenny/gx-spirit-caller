#include "game/ov004_core.h"

extern void *func_0203268c(void);
extern int func_020337b8(void *o, int a);
extern char *func_0202c0c0(int id);
extern void func_ov004_021d8798(void *p, char *a, int b);
extern int func_ov004_021d3f44(Ov004State *p);
extern int data_ov004_022915e8;

void func_ov004_021d52a0(Ov004State *p) {
    int flag;
    if (p->entered != 0) {
        p->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d8798(&data_ov004_022915e8, func_0202c0c0(0x66d), 3);
        p->message = 0;
    }
    if (p->message == 0) {
        p->message = func_020337b8(func_0203268c(), p->unk260);
    }
    func_ov004_021d3f44(p);
}
