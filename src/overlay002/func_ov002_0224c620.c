/* func_ov002_0224c620: if this hand card has level 7 (func_ov002_021c38c4) and func_ov002_021ca440
 * allows it, start action 11 on it. */
#include "game/ov002_duel.h"

extern int func_ov002_021c38c4(int player, int copy);
extern int func_ov002_021ca440(int player, int id);
extern void func_ov002_02253458(int player, int kind, int index);

void func_ov002_0224c620(int player, int unused, int index) {
    Ov002CardWord *card = &data_ov002_022cf16c.players[player & 1].hand[index];
    int id = card->id;

    if (func_ov002_021c38c4(player, card->index * 2 + card->player) != 7) return;
    if (func_ov002_021ca440(player, id) == 0) return;
    func_ov002_02253458(player, 11, index);
}
