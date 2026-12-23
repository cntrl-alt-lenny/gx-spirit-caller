#include "../game/match_record.h"

extern void func_0204bd18(void);
extern void func_0204ffe0(int a, int b);
extern void func_02065714(int a);
extern void func_0204be8c(void);
extern void func_02049868(int a);
extern int func_0204ce1c(int a);

int func_0204cae0(int unused0) {
    int ret = 1;
    MatchRecord *p;

    if (func_0204987c()->mode != 3) {
        goto mainwork;
    }

    if (func_0204987c()->count != 0) {
        func_0204bd18();
    }
    func_0204ffe0(6, 0xfffec5d2);
    return 0;

mainwork:
    p = func_0204987c();
    p->unk14 = func_0204987c()->count;
    func_0204987c()->unk200 = 0;
    if (func_0204987c()->unk194 != 0) {
        func_02065714(func_0204987c()->unk194);
        func_0204987c()->unk194 = 0;
    }
    if (func_0204987c()->count != 0) {
        func_0204be8c();
    } else {
        func_02049868(4);
        ret = func_0204ce1c(0);
    }
    return ret;
}
