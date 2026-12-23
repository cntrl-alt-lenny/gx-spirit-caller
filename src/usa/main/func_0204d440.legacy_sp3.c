/* func_0204d440: make player `a` (address b, port c) the current connection
 * attempt: remember it, append it to the three tables behind the current
 * count, and tell every player already in the tables about it. */
#include "../game/match_record.h"

typedef struct Mgr Mgr;

typedef struct {
    char pad0[0x10];
    Mgr *mgr;
    unsigned char count;
    char pad15[2];
    unsigned char f17;
    char pad18[8];
    int f20;
    int f24[32];
    unsigned short fa4[40];
    int ff4[46];
    unsigned short f1ac;
    int f1b0;
    int f1b4;
    char pad1b8[8];
    int f1c0;
    char pad1c4[0x38];
    int f1fc;
    char pad200[0xc8];
    unsigned char f2c8[32];
} State;

extern void func_0204afc0(int keep_start);
extern int func_0204b28c(void);
extern int func_0204ea5c(unsigned char type, void *arg1, int arg2, int arg3, const int *values, int count);
extern void func_02067368(Mgr *m);

int func_0204d440(int a, int b, int c) {
    int args[2];
    int i;
    int result;

    if (func_0204987c()->unk17 != 0 && a == func_0204987c()->unk20) return 0;
    func_0204987c()->unk17 = 1;
    func_0204987c()->unk20 = a;
    func_0204987c()->unk1b4 = 0;
    func_0204987c()->unk1c0 = 0;
    func_02067368(((State *)func_0204987c())->mgr);
    func_0204987c()->unk1fc = 0;
    func_0204987c()->unkf4[func_0204987c()->unk14 + 1] = a;
    func_0204987c()->unk24[func_0204987c()->unk14 + 1] = b;
    func_0204987c()->unka4[func_0204987c()->unk14 + 1] = c;
    func_0204987c()->unk1b0 = b;
    func_0204987c()->unk1ac = c;
    func_0204987c()->unk2c8[func_0204987c()->unk14 + 1] = func_0204b28c();
    args[0] = a;
    args[1] = func_0204987c()->unk2c8[func_0204987c()->unk14 + 1];
    for (i = 1; i <= func_0204987c()->unk14; i++) {
        result = func_0204ea5c(7, (void *)func_0204987c()->unkf4[i], func_0204987c()->unk24[i],
            func_0204987c()->unka4[i], args, 2);
        if (result != 0) return result;
    }
    func_0204afc0(1);
    return 0;
}
