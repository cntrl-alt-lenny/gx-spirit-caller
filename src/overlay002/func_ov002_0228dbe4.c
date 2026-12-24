#include "game/ov002_duel.h"

extern int Card_IsLvMonster(int id);
extern int func_0202f620(int id, int *out);
extern int Ov002_FindInDeckById(int player, int arg1);
extern int Ov002_FindInHandById(int player, int arg1);

int func_ov002_0228dbe4(int player, int idx) {
    int out[2];
    int id = data_ov002_022cf16c.players[player & 1].slots[idx].card.id;
    int last;
    if (Card_IsLvMonster(id) != 0) {
        last = func_0202f620(id, out) - 1;
        if (id < out[last]) {
            if (Ov002_FindInHandById(player, out[last]) >= 0 || Ov002_FindInDeckById(player, out[last]) >= 0)
                return out[last];
        }
    }
    return 0;
}
