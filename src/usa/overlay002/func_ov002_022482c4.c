#include "../game/ov002_duel.h"

extern u32 Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void func_ov002_022482c4(int player, int unused1, int unused2)
{
    u32 i = 0;

    if (data_ov002_022cf08c.players[player & 1].graveCount <= i) {
        return;
    }
    do {
        if (Card_GetType(data_ov002_022cf08c.players[player & 1].grave[i].id) == 0x17) {
            Ov002_AddToCardList(player, 14, i);
        }
        i++;
    } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
}
