#include "../game/ov004_core.h"

extern int data_ov004_02291388;

extern int func_02020418(void);
extern void func_0201d310(void);
extern void func_0201cffc(int x);
extern void func_0201d330(void);
extern void func_020371b8(int a, int b, int c, int d);
extern void *func_0208dfb8(void);
extern void func_02094410(int a, void *b, int c);

void func_ov004_021cc89c(void) {
    Ov004Scene *t = &data_ov004_0220b2a0;
    void *p;

    t->unk9c = 0;
    t->unka0 = 0;

    if (func_02020418() != 0) {
        func_0201d310();
        func_0201cffc(0);
    } else {
        func_0201d330();
    }

    int flag = data_ov004_02291388 ? 1 : 0;
    if (flag == 0) {
        if (func_02020418() != 0) {
            t->step = 1;
        } else {
            t->nextScreen = 0xb;
        }
        func_020371b8(0x42, -1, 0, 1);
    }

    if (t->unk94 == 0) {
        return;
    }

    p = func_0208dfb8();
    func_02094410(0, (char *)p + 0x200, 0x280);
    t->unk94 = 0;
    t->unk74 = 0;
}
