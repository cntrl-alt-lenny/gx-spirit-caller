#include "../game/ov002_chain.h"

extern int Card_IsFusion(int id);
extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Requests a move of a slot's card to the Deck, or the Extra Deck for a Fusion Monster, with the
 * destruction checks of flag 2. Returns 1 if any slot changed. */
int Ov002_DestroySlotToDeckOrExtra(Ov002Effect *effect, int player, int slot) {
    Ov002Slot *entry = &gOv002_Duel.players[player & 1].slots[slot];
    int id = entry->card.id;
    int mask = 1 << (slot + player * 16);
    int kind = (Card_IsFusion(id) != 0) ? EXTRA_DECK : DECK;
    return Ov002_MoveSlotsByEffect(effect, mask, kind, 2) != 0;
}
