#include "../game/ov004_core.h"

extern void *func_02032638(void);
extern int func_02033768(void *o, int a);
extern char *func_0202c06c(int id);
extern void func_ov004_021d86ac(void *p, char *a, int b);
extern int func_ov004_021d3e64(Ov004State *p);
extern int data_ov004_02291388;

void func_ov004_021d51c0(Ov004State *p) {
    int flag;
    if (p->entered != 0) {
        p->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d86ac(&data_ov004_02291388, func_0202c06c(0x66d), 3);
        p->message = 0;
    }
    if (p->message == 0) {
        p->message = func_02033768(func_02032638(), p->unk260);
    }
    func_ov004_021d3e64(p);
}
