/* func_ov002_0224bcec: if this hand card has level 4 (func_ov002_021c37e4) and func_ov002_021ca360
 * allows it, start action 11 on it. */
#include "../game/ov002_duel.h"

extern int func_ov002_021c37e4(int player, int copy);
extern int func_ov002_021ca360(int player, int id);
extern void func_ov002_02253370(int player, int kind, int index);

void func_ov002_0224bcec(int player, int unused, int index) {
    Ov002CardWord *card = &data_ov002_022cf08c.players[player & 1].hand[index];
    int id = card->id;

    if (func_ov002_021c37e4(player, card->index * 2 + card->player) != 4) return;
    if (func_ov002_021ca360(player, id) == 0) return;
    func_ov002_02253370(player, 11, index);
}
