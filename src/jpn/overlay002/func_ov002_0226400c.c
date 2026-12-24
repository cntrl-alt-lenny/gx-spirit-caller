#include "../game/ov002_duel.h"

extern int Ov002_DestroySlotByCardId(u32 a, u32 b, u32 c, u32 d);

int func_ov002_0226400c(u32 a)
{
    while (data_ov002_022cf08c.scanIndex < 10) {
        u32 i = data_ov002_022cf08c.scanIndex;
        u32 side = a ^ (i / 5);
        if (data_ov002_022cf08c.players[side & 1].slots[i % 5].card.id == 0x1608) {
            Ov002_DestroySlotByCardId(side, i % 5, 0, 0);
            data_ov002_022cf08c.scanIndex++;
            return 0;
        }
        data_ov002_022cf08c.scanIndex++;
    }
    return 1;
}
