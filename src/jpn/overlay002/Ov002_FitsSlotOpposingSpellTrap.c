/* Ov002_FitsSlotOpposingSpellTrap: bail if arg1 == self->b0; if arg2<5, gate on the
 * accessor-guard sink; else fall through to report whether the
 * slot's card.id is nonzero. */
#include "../game/ov002_duel.h"

extern int Ov002_IsTrapMonster(int player, int idx);
struct Ov002Self { unsigned short f0; unsigned short b0 : 1; };

int Ov002_FitsSlotOpposingSpellTrap(struct Ov002Self *arg0, int arg1, int arg2) {
    Ov002CardWord *slot;
    if (arg1 == arg0->b0)
        return 0;
    if (arg2 < 5) {
        if (Ov002_IsTrapMonster(arg1, arg2) == 0)
            return 0;
    }
    slot = &data_ov002_022cf08c.players[arg1 & 1].slots[arg2].card;
    if (slot->id == 0)
        return 0;
    else
        return 1;
}
