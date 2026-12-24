#include "ov002_core.h"

typedef struct {
    unsigned int cardId;
    void *handler;
} Ov002CardHandlerRecord;

struct Arg1 {
    u16 f0;
    u16 bit0   : 1;
    u16 _pad1  : 13;
    u16 bit14  : 1;
    u16 _pad2  : 1;
};

extern const Ov002CardHandlerRecord data_ov002_022c86b8[93];
extern int data_ov002_022cd524;
extern int func_ov002_0228bcd0(int player, const Ov002CardHandlerRecord *rec, void *arg1);
extern int Card_IsMonster(int id);
extern int func_ov002_0228c1d0(int player, void *arg1);

int func_ov002_0228c330(int player, struct Arg1 *arg1) {
    unsigned int i;
    const Ov002CardHandlerRecord *p;

    data_ov002_022cd524 = player;

    p = data_ov002_022c86b8;
    for (i = 0; i < 0x5d; i++, p++) {
        if (func_ov002_0228bcd0(player, p, arg1) != 0)
            return 1;
    }

    if (player == (int)(arg1->bit0 ^ arg1->bit14)
        && Card_IsMonster(arg1->f0) == 0 && arg1->f0 != 0x13f9) {
        return 0;
    }
    return func_ov002_0228c1d0(player, arg1);
}
