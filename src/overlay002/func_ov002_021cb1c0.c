#include "game/ov002_duel.h"

typedef struct { char pad[0x80c]; int value; } DuelAux;

extern DuelAux data_ov002_022ce950;
extern void func_ov002_021b218c(int idx, int arg1, int arg2, int arg3);
extern void func_ov002_021b2ab4(void);
void func_ov002_021cb1c0(void)
{
    if (data_ov002_022cf16c.flags & 1) {
        func_ov002_021b218c(data_ov002_022cf16c.players[0].slots[11].chain, 0x19b8, 1, 1);
        func_ov002_021b218c(data_ov002_022cf16c.players[1].slots[11].chain, 0x19b8, 1, 1);
    }
    data_ov002_022cf16c.flags &= ~1;
    func_ov002_021b2ab4();
    data_ov002_022ce950.value = 0;
}
