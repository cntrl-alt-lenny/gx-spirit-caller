#include "../game/match_record.h"

extern void func_02048fc4(int a0, void *a1, int a2);
extern int func_0204ab14(void);
extern void func_0204f20c(void);
extern int func_020490ac(int v);
extern int data_020ff8e4;

typedef void (*FnPtr)(int, int, int, int, int, int);

void func_0204c0ac(void) {
    MatchRecord *obj;
    int r6, r7;
    void *saved;
    int a4;

    func_02048fc4(1, &data_020ff8e4, 0);
    if (func_0204ab14() != 0) {
        return;
    }
    func_0204f20c();
    obj = func_0204987c();
    if (obj->unk204 != 0) {
        r6 = 1;
    } else {
        obj = func_0204987c();
        if (obj->mode == 2) {
            r6 = 1;
        } else {
            r6 = 0;
        }
    }
    obj = func_0204987c();
    if (obj->unk204 == 0) {
        r7 = 1;
    } else {
        r7 = 0;
    }
    saved = func_0204987c();
    obj = func_0204987c();
    a4 = func_020490ac(obj->unk204);
    obj = func_0204987c();
    ((FnPtr)(*(void **)((char *)saved + 0x45c)))(0, 1, r7, r6, a4, obj->unk460);
    obj = func_0204987c();
    obj->unk1a1 = 0;
}
