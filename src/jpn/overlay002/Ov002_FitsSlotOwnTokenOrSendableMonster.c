#include "../game/ov002_chain.h"

extern int Card_IsToken(int id);
/* Whether the slot's card can go to the Graveyard; 0 for a Token. */
extern int Ov002_CanSlotGoToGrave(int player, int index);

int Ov002_FitsSlotOwnTokenOrSendableMonster(Ov002Effect *effect, int player, int slot) {
    int id;

    if (effect->player != player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    id = SLOT(player, slot).card.id;
    if (id == 0) {
        return 0;
    }
    if (Card_IsToken(id) != 0) {
        return 1;
    }
    return Ov002_CanSlotGoToGrave(player, slot) != 0;
}
