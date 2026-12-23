#include "../game/match_record.h"

extern int func_0204bd18(void);
extern void func_0204520c(int a0, int a1);
extern void func_02048fc4(int a0, void *a1, int a2);
extern int func_020490ac(int v);
extern void func_0204f20c(void);
extern int data_020ff8e4;

typedef void (*FnPtr)(int, int, int, int, int, int);

void func_0204ffe0(int a0, int a1) {
    MatchRecord *obj;
    int r7, r8;
    void *saved;
    int r5v;

    obj = func_0204987c();
    if (obj == 0) {
        return;
    }
    if (a0 == 0) {
        return;
    }
    func_0204bd18();
    func_0204520c(a0, a1);
    func_02048fc4(1, &data_020ff8e4, 0);
    obj = func_0204987c();
    r7 = (obj->mode == 2) ? 1 : 0;
    obj = func_0204987c();
    r8 = (obj->unk204 == 0) ? 1 : 0;
    saved = func_0204987c();
    obj = func_0204987c();
    r5v = func_020490ac(obj->unk204);
    obj = func_0204987c();
    ((FnPtr)(*(void **)((char *)saved + 0x45c)))(a0, 0, r8, r7, r5v, obj->unk460);
    func_0204f20c();
}
