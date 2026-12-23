#include "../game/match_record.h"

extern int func_02046948(void);
extern void func_02049868(int x);
extern int func_0204bdcc(void);
extern void func_0204bed0(int x);
extern void func_0204ffe0(void *a0, void *a1);
extern int func_020624bc(int *p);
/* This caller passes a handle although the current callee C ignores it. */
extern void func_02065714(int handle);
extern unsigned long long OS_GetTick(void);

int func_0204fc4c(void *a, int b, int unused2) {
    if (func_02046948() != 5) return 0;
    if (func_0204987c()->mode == 2) return 1;
    if (a != 0) {
        func_0204ffe0(a, (void *)(b + 0xfffec780));
        return 1;
    }
    func_0204987c()->unk2c8[0] = 0;
    if (func_0204987c()->unk1a1 == 1 || func_0204987c()->unk1a0 == 1 || func_0204987c()->unk1a0 == 2) return 1;
    if (func_0204987c()->unk194 != 0) {
        func_02065714(func_0204987c()->unk194);
        func_0204987c()->unk194 = 0;
    }
    if (func_0204987c()->count != 0) {
        if (func_0204987c()->unk1a0 == 0) {
            func_0204987c()->unk1a0 = 3;
            func_020624bc(**(int ***)((char *)func_0204987c() + 4));
        }
    } else if (func_0204987c()->mode == 3) {
        func_0204ffe0((void *)6, (void *)0xfffec5d2);
    } else if (func_0204987c()->unk200 != 0) {
        func_0204bdcc();
    } else if (func_0204987c()->state == 1) {
        unsigned long long t;
        void *p;
        func_02049868(0x12);
        p = func_0204987c();
        t = OS_GetTick();
        *(int *)((char *)p + 0x1e8) = (int)t;
        *(int *)((char *)p + 0x1ec) = (int)(t >> 32);
    } else {
        func_0204bed0(1);
    }
    return 1;
}
