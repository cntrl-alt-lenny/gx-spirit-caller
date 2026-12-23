#include "game/ov004_core.h"


extern void *func_0203268c(void);
extern int func_02033770(void *p, int a);
extern int func_020337fc(void *p);
extern int func_02033808(void *p, int set);

static inline int pressed(unsigned int mask) { return (*(unsigned int *)((char *)func_0203268c() + 0xeb4) & mask) ? 1 : 0; }


void func_ov004_021d5004(Ov004State *p) {
    int flag;
    Ov004Scene *s;
    if (p->entered) { p->entered = 0; flag = 1; } else flag = 0;
    if (flag) p->message = 0;
    if (p->message == 0) p->message = func_02033770(func_0203268c(), 2);
    s = &data_ov004_0220b500;
    if ((data_ov004_0220b500.unk3c90 == 0 || s->nextScreen == 1) &&
        func_020337fc(func_0203268c()) != 0) return;
    if (p->message == 0) return;
    if (pressed(0x1000) != 1) return;
    if (pressed(0x2000) == 1) {
        func_02033808(func_0203268c(), 1);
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
