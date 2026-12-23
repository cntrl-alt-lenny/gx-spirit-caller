#include "../game/match_record.h"

extern void func_02049868(int x);
extern int func_0204b7dc(int a0, int a1);
extern int func_0204bd50(int a0);
extern void func_0204be8c(void);
extern void func_0204bed0(int a);
extern int func_0204cf08(int a, int b, int c);
extern void func_02065714(int unused0);
typedef struct Mgr Mgr;
extern void func_02067368(Mgr *m);
extern long long OS_GetTick(void);
int func_0204cbac(int a0) {
    int flag;
    MatchRecord *p;
    int i;
    if (func_0204987c()->unk17 != 0 && func_0204987c()->unk20 == func_0204987c()->unk1f8) {
        flag = 0;
    } else {
        flag = 1;
    }
    if (flag != 0) {
        func_0204987c()->unk17 = 0;
        func_0204987c()->unk20 = 0;
        func_02067368(*(Mgr **)((char *)func_0204987c() + 0x10));
    }
    if (func_0204987c()->count < 31) {
        p = func_0204987c();
        *(int *)((char *)p + (func_0204987c()->count + 1) * 4 + 0xf4) = 0;
    }
    func_0204987c()->unk3c4 = 0xff;
    if (func_0204987c()->unk194 != 0) {
        func_02065714(func_0204987c()->unk194);
        func_0204987c()->unk194 = 0;
    }
    p = func_0204987c();
    p->unk14 = func_0204987c()->count;
    func_0204987c()->unk1fc = 0;
    if (flag == 0) {
        if (func_0204987c()->mode != 3) func_0204be8c();
    } else if (func_0204987c()->mode == 0) {
        long long time;
        func_02049868(3);
        func_0204987c()->unke8 = 2;
        p = func_0204987c();
        time = OS_GetTick();
        *(int *)((char *)p + 0xec) = (int)time;
        *(int *)((char *)p + 0xf0) = (int)(time >> 32);
    } else if (func_0204987c()->mode == 1) {
        func_02049868(4);
        func_0204cf08(1, 0, 0);
    } else if (func_0204987c()->mode == 2) {
        func_02049868(14);
        func_0204987c()->unk1d0 = 0;
        func_0204987c()->unk1aa = 0;
        func_0204bd50(a0);
        for (i = 1; i <= func_0204987c()->count; i++) {
            if (func_0204b7dc(func_0204987c()->unkf4[i], 13) == 0) return 0;
        }
        if (func_0204987c()->count == 0) func_0204bed0(2);
    }
    return 1;
}
