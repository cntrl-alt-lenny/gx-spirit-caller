/* func_ov002_0224e96c: if this hand card has level 7 or higher (func_ov002_021c37e4), start action
 * 11 on it. */
#include "../game/ov002_duel.h"

extern int func_ov002_021c37e4(int player, int copy);
extern void func_ov002_02253370(int player, int kind, int index);

void func_ov002_0224e96c(int player, int unused, int index) {
    Ov002CardWord *card = &data_ov002_022cf08c.players[player & 1].hand[index];

    if (func_ov002_021c37e4(player, card->index * 2 + card->player) < 7) return;
    func_ov002_02253370(player, 11, index);
}
