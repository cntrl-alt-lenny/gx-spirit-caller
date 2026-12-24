#include "game/ov002_duel.h"

extern int Card_GetAttack(int id);

int func_ov002_0228dd28(int arg0, int arg1) {
    Ov002CardWord *slot;
    unsigned id;
    int result;

    slot = &data_ov002_022cf16c.players[arg0 & 1].slots[arg1].card;
    id = slot->id;
    if (id == 0x17de)
        return 0x4e20;
    result = Card_GetAttack(id);
    return 0x2710 - result;
}
