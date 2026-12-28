#include "../game/ov002_effect_steps.h"

extern u32 Card_GetType(int id);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CanRemoveSlotFromPlay(int player, int slot, int unused);

/* Whether the effect can move the card in the slot to the area `destination`. `destroys` says that the
 * move is a destruction, which more cards can prevent. */
int Ov002_CanMoveSlotByEffect(Ov002Effect *effect, int player, int slot, int destination,
        int destroys) {
    int id = SLOT(player, slot).card.id;

    if (id == 0) {
        return 0;
    }
    if (DUEL.leavingSlots & (1 << (slot + (player << 4)))) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (destroys != 0) {
        if (Ov002_CanEffectDestroySlot(effect, player, slot, 0) == 0) {
            return 0;
        }
    }
    if (destination == REMOVED) {
        if (Ov002_CanRemoveSlotFromPlay(player, slot, effect->id) == 0) {
            return 0;
        }
    }
    if (destroys != 0 && id == PANDEMONIUM && SLOT(player, slot).faceUp != 0 &&
            player == 1 - (effect->player ^ effect->swapPlayer)) {
        if (Ov002_CountActiveCardsOf(player, 0x1683, -1) != 0) {
            return 0;
        }
    }
    if (effect->unk4 && destroys != 0 && player == 1 - (effect->player ^ effect->swapPlayer) &&
            slot >= FIRST_BACK_ROW && Card_GetType(id) == CARD_TYPE_TRAP) {
        if (id != 0x1258 || !((SLOT(player, slot).flags >> 3) & 1)) {
            return 0;
        }
    }
    return 1;
}
