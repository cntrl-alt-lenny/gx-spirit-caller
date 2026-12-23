#include "../game/ov002_selection.h"

struct D016cLocal {
    char _pad[0xd70];
    int f_d70;
    char _pad2[4];
    int f_d78;
};
extern struct D016cLocal data_ov002_022d008c;

struct Cd318Local {
    unsigned int low_byte : 8;
};
extern struct Cd318Local data_ov002_022cd238;

extern int  data_ov002_022cd664[];

extern int  func_ov002_022719c4(void);
extern void func_ov002_021ae320(int a, int b);
extern int  func_ov002_0225930c(void);
extern void func_ov002_021d792c(int a, int b);
extern void func_ov002_022715b8(void);
extern void func_ov002_022903f0(int player, int field, void *cb);
extern void func_ov002_02259204(void *cb);

int func_ov002_02273aa4(void) {
    unsigned int bit1 = data_ov002_022cd220.flag1;
    if (bit1 == 0) goto L_f4;
    {
        unsigned int low_byte = data_ov002_022cd220.phase;
        if (low_byte == 0) goto L_34;
        if (low_byte != 1) goto L_ec;
        goto L_a0;
    }

L_34: {
        u32 player = data_ov002_022cd220.player;
        int tableval = data_ov002_022cd664[player];
        if (tableval != 1) goto L_64;
        {
            func_ov002_022903f0((int)player, data_ov002_022cd220.card, (void *)func_ov002_022715b8);
        }
        goto L_74;
L_64:
        func_ov002_021ae320((int)player, 0xeb);
        func_ov002_02259204((void *)func_ov002_022715b8);
        /* fallthrough */
    }
L_74:
    data_ov002_022cd238.low_byte = data_ov002_022cd238.low_byte + 1;
    return 0;

L_a0:
    if (func_ov002_0225930c() == 0) goto L_c0;
    func_ov002_021d792c(data_ov002_022d008c.f_d70, data_ov002_022d008c.f_d78);
    goto L_ec;
L_c0:
    data_ov002_022cd238.low_byte = data_ov002_022cd238.low_byte - 1;
    return 0;

L_ec:
    return 1;

L_f4:
    return func_ov002_022719c4();
}
