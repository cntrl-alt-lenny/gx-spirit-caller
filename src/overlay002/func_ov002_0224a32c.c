#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int area, int index);

void func_ov002_0224a32c(int player) {
    u32 i = 0;
    Ov002CardWord *card;

    if (data_ov002_022cf16c.players[player & 1].graveCount > i) {
        card = data_ov002_022cf16c.players[player & 1].grave;
        do {
            if (func_0202b878(card->id) == 0x16 && card->unk18 && !card->unk20) {
                func_ov002_02253458(player, 14, i);
            }
            i++;
            card++;
        } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
    }
}
