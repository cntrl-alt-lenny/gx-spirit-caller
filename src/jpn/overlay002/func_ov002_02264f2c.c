#include "../game/ov002_duel.h"

extern int Ov002_GetSlotEffectValue(int a, int b, int c);
extern void Ov002_QueueCommand(unsigned short a, unsigned short b,
                               unsigned short c, unsigned short d);
extern void Ov002_AddPlayerEffect(int a, int b, int c, int d);

int func_ov002_02264f2c(int side) {
    int i;
    int r;
    int v;

    for (i = 0; i < 2; i++) {
        r = Ov002_GetSlotEffectValue(side, 0xb, 0x169c);
        if (r >= 0) {
            v = data_ov002_022cf08c.turnCount + 1 - r;
            Ov002_QueueCommand((side != 0 ? 0x8000 : 0) | 0x3b, 0x169c, 1, v);
            if (v >= 0x14) {
                Ov002_AddPlayerEffect(side, 0x169c, 1, 1);
            }
        }
        side ^= 1;
    }
    return 1;
}
