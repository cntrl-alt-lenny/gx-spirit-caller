#include "../game/ov002_effect_steps.h"

extern int Ov002_IsTrapMonster(int player, int slot);

/* Any occupied slot of the opponent; a monster zone only when it holds a Trap Monster. */
int Ov002_FitsSlotOpposingSpellTrap(Ov002Effect *effect, int player, int slot) {
    Ov002CardWord *card;

    if (player == effect->player) {
        return 0;
    }
    if (slot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    card = &SLOT(player, slot).card;
    if (card->id == 0) {
        return 0;
    } else {
        return 1;
    }
}
