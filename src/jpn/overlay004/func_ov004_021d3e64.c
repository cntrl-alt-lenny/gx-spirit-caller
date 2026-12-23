#include "../game/ov004_core.h"

extern void *func_02032638(void);
extern int func_020337ac(void *p);
extern int data_ov004_02291388;

static inline int active(void) { return data_ov004_02291388 ? 1 : 0; }
static inline int pressed(unsigned int mask) { return (*(unsigned int *)((char *)func_02032638() + 0xeac) & mask) ? 1 : 0; }
int func_ov004_021d3e64(Ov004State *p) {
    int flag;
    flag = active();
    if (flag == 0) {
        if (func_020337ac(func_02032638()) != 0) return 0;
    }
    if (p->message == 0) return 0;
    flag = pressed(0x1000);
    if (flag == 1) {
        flag = pressed(0x2000);
        if (flag == 1) {
            p->state = 0x20;
            p->entered = 1;
            p->step = 0;
            return 1;
        } else {
            p->state = 0x1f;
            p->entered = 1;
            p->step = 0;
            return 1;
        }
    }
    return 0;
}



