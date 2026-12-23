#include "../game/ov002_duel.h"

typedef struct {
    char pad0[2];
    u16 half;
    char pad1[0x80c - 4];
    int v80c;
} DuelAux;

extern DuelAux data_ov002_022ce870;
extern int data_ov002_022cd664[];

extern void func_ov002_021b204c(int a, int b, int c);
extern void func_ov002_021b29d4(void);
extern int func_ov002_0229acd0(int cmd, int a, int b, int c);

void func_ov002_021cafcc(void)
{
    u16 h = data_ov002_022ce870.half;
    if (data_ov002_022cf08c.linked == 0 || data_ov002_022cd664[data_ov002_022cf08c.turnPlayer] != 2) {
        if (h != 0) {
            func_ov002_021b204c(data_ov002_022cf08c.players[data_ov002_022cf08c.turnPlayer & 1].slots[11].chain, 0x11ed, 1);
        }
        data_ov002_022cf08c.battleStep = 12;
        data_ov002_022cf08c.battleStepState = 0;
    }
    data_ov002_022cf08c.flags &= ~2;
    data_ov002_022cf08c.flags &= ~1;
    func_ov002_021b29d4();
    func_ov002_0229acd0(0x24, 0, 0, 0);
    data_ov002_022ce870.v80c = 0;
}
