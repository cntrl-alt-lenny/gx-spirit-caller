#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int area, int index);

void func_ov002_0224a32c(int player, int unused1, int unused2) {
    u32 i = 0;
    Ov002CardWord *card;

    if (data_ov002_022cf16c.players[player & 1].graveCount > i) {
        card = data_ov002_022cf16c.players[player & 1].grave;
        do {
            if (Card_GetType(card->id) == 0x16 && card->unk18 && !card->unk20) {
                Ov002_AddToCardList(player, 14, i);
            }
            i++;
            card++;
        } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
    }
}
