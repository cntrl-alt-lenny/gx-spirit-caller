#include "../game/ov002_duel.h"

typedef struct { char pad[0x80c]; int value; } DuelAux;

extern DuelAux data_ov002_022ce870;
extern void func_ov002_021b20ac(int idx, int arg1, int arg2, int arg3);
extern void func_ov002_021b29d4(void);
void func_ov002_021cb0e0(void)
{
    if (data_ov002_022cf08c.flags & 1) {
        func_ov002_021b20ac(data_ov002_022cf08c.players[0].slots[11].chain, 0x19b8, 1, 1);
        func_ov002_021b20ac(data_ov002_022cf08c.players[1].slots[11].chain, 0x19b8, 1, 1);
    }
    data_ov002_022cf08c.flags &= ~1;
    func_ov002_021b29d4();
    data_ov002_022ce870.value = 0;
}
