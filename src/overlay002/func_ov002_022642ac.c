#include "game/ov002_duel.h"

extern int func_ov002_021bb068(int a);
extern int func_ov002_021bae7c(int a, int b, int c);
extern int func_ov002_021c84e0(int player, int slot);
extern void func_ov002_021df680(int arg0, int arg1);
extern void func_ov002_021de41c(int a, int b, int c);
int func_ov002_022642ac(int a)
{
    int side, slot, bits;
    if (data_ov002_022cf16c.scanIndex != 0) return 1;
    if (func_ov002_021bb068(0x13f8) != 0) {
        bits = 0;
        for (side = 0; side < 2; side++) {
            for (slot = 0; slot < 5; slot++) {
                if (data_ov002_022cf16c.players[side & 1].slots[slot].card.id != 0 &&
                    data_ov002_022cf16c.players[side & 1].slots[slot].active != 0 &&
                    func_ov002_021c84e0(side, slot) <= 3 &&
                    (data_ov002_022cf16c.players[side & 1].slots[slot].flags >> 16 & 1 ||
                     data_ov002_022cf16c.players[side & 1].slots[slot].flags >> 17 & 1))
                    bits |= 1 << (slot + side * 16);
            }
        }
        if (bits != 0) {
            int target = 1 - a;
            if (func_ov002_021bae7c(target, 0x13f8, -1) == 0) target = a;
            func_ov002_021df680(-1, 0x13f8);
            func_ov002_021de41c(target, 0x13f8, bits);
            data_ov002_022cf16c.scanIndex++;
            return 0;
        }
    }
    return 1;
}
