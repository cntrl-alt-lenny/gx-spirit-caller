#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(u32 player, u32 kind, u32 index);

void func_ov002_02248a74(int playerArg, int unused1, int unused2)
{
    u32 player = playerArg;
    u32 side = player & 1;
    u32 i = 0;
    if (data_ov002_022cf08c.players[side].extraCount > i) {
        do {
            Ov002_AddToCardList(player, 0xc, i);
            i++;
        } while (i < data_ov002_022cf08c.players[side].extraCount);
    }
}
