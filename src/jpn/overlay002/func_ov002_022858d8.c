/* func_ov002_022858d8 (ov002): for each of 5 slots of player idx: if
 * card.id != 0, run a guard chain
 * (func_ov002_021c9ee4 / Card_GetFlipKind / active clear, value nonzero / Ov002_CanChangeBattlePosition);
 * on the final guard's success, clear value and set active to 1. */
#include "../game/ov002_duel.h"

extern int Card_GetFlipKind(int id);
extern int Ov002_CanChangeBattlePosition(int idx, int i);
extern int func_ov002_021c9ee4(int idx);

void func_ov002_022858d8(int idx)
{
    int i;
    unsigned int id;

    for (i = 0; i < 5; i++) {
        id = data_ov002_022cf08c.players[idx & 1].slots[i].card.id;

        if (id == 0)
            continue;
        if (data_ov002_022cf08c.players[idx & 1].slots[i].active == 0) {
            if (func_ov002_021c9ee4(idx) == 0)
                continue;
        }
        if (data_ov002_022cf08c.players[idx & 1].slots[i].active == 0) {
            if (Card_GetFlipKind(id) != 0)
                continue;
        }
        if (data_ov002_022cf08c.players[idx & 1].slots[i].value == 0)
            continue;
        if (Ov002_CanChangeBattlePosition(idx, i) != 0) {
            data_ov002_022cf08c.players[idx & 1].slots[i].value = 0;
            data_ov002_022cf08c.players[idx & 1].slots[i].active = 1;
        }
    }
}
