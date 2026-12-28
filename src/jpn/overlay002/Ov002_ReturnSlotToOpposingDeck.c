#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Like Ov002_ReturnSlotToDeck, with flag 0x40000 if the card belongs to the player of the slot. */
int Ov002_ReturnSlotToOpposingDeck(Ov002Effect *effect, int player, int slot) {
    Ov002Slot *entry = &gOv002_Duel.players[player & 1].slots[slot];
    int owner = entry->card.player;
    int shift = slot + player * 16;
    u32 mask = 1u << shift;
    u32 flags = (player == owner) ? 0x40000 : 0;
    return (Ov002_MoveSlotsByEffect(effect, mask, DECK, flags) & mask) ? 1 : 0;
}
