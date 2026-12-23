#include "../game/ov004_core.h"


extern void *func_02032638(void);
extern int func_02033720(void *p, int a);
extern int func_020337ac(void *p);
extern int func_020337b8(void *p, int set);

static inline int pressed(unsigned int mask) { return (*(unsigned int *)((char *)func_02032638() + 0xeac) & mask) ? 1 : 0; }


void func_ov004_021d4f24(Ov004State *p) {
    int flag;
    Ov004Scene *s;
    if (p->entered) { p->entered = 0; flag = 1; } else flag = 0;
    if (flag) p->message = 0;
    if (p->message == 0) p->message = func_02033720(func_02032638(), 2);
    s = &data_ov004_0220b2a0;
    if ((data_ov004_0220b2a0.unk3c90 == 0 || s->nextScreen == 1) &&
        func_020337ac(func_02032638()) != 0) return;
    if (p->message == 0) return;
    if (pressed(0x1000) != 1) return;
    if (pressed(0x2000) == 1) {
        func_020337b8(func_02032638(), 1);
        p->state = 0x20;
        p->entered = 1;
        p->step = 0;
    } else if (s->nextScreen == 1) {
        p->state = 0x18;
        p->entered = 1;
        p->step = 0;
    } else {
        p->state = 0x1d;
        p->entered = 1;
        p->step = 0;
    }
}
