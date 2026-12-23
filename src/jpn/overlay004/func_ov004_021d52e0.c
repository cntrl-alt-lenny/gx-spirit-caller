#include "../game/ov004_core.h"
#include <runtime/string.h>

typedef struct {
    char p0[0xb88];
    int b88;
    char pb8c[0x14];
    int ba0;
    char pba4[0xc];
    int bb0;
    int bb4;
    char pbb8[4];
    int bbc[2];
    int bc4[2];
    char pbcc[0x70];
    int c3c;
    char pc40[8];
    int c48;
} State;
typedef struct { char p0[0xa3c]; unsigned char a3c : 3; } Save;

extern int data_0219b1fc;
extern State data_02103fcc;
extern int data_02104c0c[];
extern char data_02104b9a[][0x1a];
extern Save data_02104e6c;
extern unsigned char data_02104b98[];
extern char data_021058a9[];
extern unsigned char data_0210596c[];
extern int func_02046a58(void);
extern int func_02046a74(void);
extern void func_02012420(int index, unsigned char *src);
extern int func_ov004_021d61cc(int value);
extern void func_ov004_021d3978(Ov004State *p, int a1, int a2);


void func_ov004_021d52e0(Ov004State *self) {
    int flag;
    if (self->entered != 0) {
        self->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        int me;
        data_0219b1fc = 1;
        me = func_02046a58() ? 1 : 0;
        data_02103fcc.c3c = me;
        data_02104c0c[me] = 0;
        data_02104c0c[1 - me] = 2;
        data_02103fcc.ba0 = 0;
        data_02103fcc.b88 = data_ov004_0220b2a0.choices[0];
        data_02103fcc.bb0 = 1;
        data_02103fcc.bb4 = data_02103fcc.b88 == 0 ? -1 : 0x23280;
        data_02103fcc.bc4[0] = 0;
        data_02103fcc.bc4[1] = 0;
        data_02103fcc.bbc[0] = 0;
        data_02103fcc.bbc[1] = 0;
        data_02103fcc.c48 = 2;
        data_02104b98[me] = data_02104e6c.a3c;
        strcpy(data_02104b9a[me], data_021058a9);
        func_02012420(me, data_0210596c);
        if (func_02046a58() != 0) {
            func_ov004_021d61cc(0);
        }
    }
    if (func_02046a74() < 2) {
        self->state = 0x27;
        self->entered = 1;
        self->step = 0;
        return;
    }
    if (data_ov004_0220b2a0.unk78 == 0) return;
    func_ov004_021d3978(self, 0x25, 0x78);
}
