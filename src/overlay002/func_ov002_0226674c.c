#include "game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int func_ov002_021e30b4(int arg0, int arg1, int arg2);
int func_ov002_0226674c(int player, int arg) {
    while (data_ov002_022cf16c.scanIndex <= 5) {
        u32 i = data_ov002_022cf16c.scanIndex + 5;
        if (Ov002_IsCardActiveAt(player, i, arg)) {
            Ov002Slot *rec = &data_ov002_022cf16c.players[player & 1].slots[i];
            if (func_ov002_021e30b4(((u32)player << 31 & 0x80000000) | 0x4200000 | ((i << 16) & 0x1f0000) | (unsigned short)arg,
                (unsigned short)(rec->card.index * 2 + rec->card.player), 0)) {
                data_ov002_022cf16c.scanIndex++;
                return 0;
            }
        }
        ++data_ov002_022cf16c.scanIndex;
    }
    return 1;
}
