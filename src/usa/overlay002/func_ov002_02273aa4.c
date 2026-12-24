#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

struct Cd318Local {
    unsigned int low_byte : 8;
};
extern struct Cd318Local data_ov002_022cd238;

extern int  data_ov002_022cd664[];

extern int  func_ov002_022719c4(void);
extern void func_ov002_021ae320(int a, int b);
extern int  Ov002_IsTargetPicked(void);
extern void func_ov002_021d792c(int a, int b);
extern int func_ov002_022715b8(unsigned int player, int kind, int idx);
extern void Ov002_AiPickTarget(int player, int field, void *cb);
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
            Ov002_AiPickTarget((int)player, data_ov002_022cd220.card, (void *)func_ov002_022715b8);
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
    if (Ov002_IsTargetPicked() == 0) goto L_c0;
    func_ov002_021d792c(data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedIndex);
    goto L_ec;
L_c0:
    data_ov002_022cd238.low_byte = data_ov002_022cd238.low_byte - 1;
    return 0;

L_ec:
    return 1;

L_f4:
    return func_ov002_022719c4();
}
