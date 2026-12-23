#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern void func_ov002_02253370(int player, int area, int index);

void func_ov002_0224a244(int player) {
    u32 i = 0;
    Ov002CardWord *card;

    if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
        card = data_ov002_022cf08c.players[player & 1].grave;
        do {
            if (func_0202b824(card->id) == 0x16 && card->unk18 && !card->unk20) {
                func_ov002_02253370(player, 14, i);
            }
            i++;
            card++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
