#include "../game/ov002_battle.h"
#include "../game/ov002_slot_stats.h"

extern Ov002Slot gOv002_SavedBattleSlots[];     /* BATTLE.savedSlots */
extern Ov002Slot gOv002_SavedTargetSlot;        /* BATTLE.savedSlots[1] */

/* The card id in a pile or slot. Past the last slot, a saved battle card is meant. */
int Ov002_GetRawCardIdAt(int player, int area, int index) {
    int slot;
    Ov002CardWord *card;
    switch (area) {
    case EXTRA_DECK:
        return DUEL.players[player & 1].extra[index].id;
    case DECK:
        return DUEL.players[player & 1].deck[index].id;
    case GRAVE:
        return DUEL.players[player & 1].grave[index].id;
    case REMOVED:
        return DUEL.players[player & 1].removed[index].id;
    case HAND:
        return DUEL.players[player & 1].hand[index].id;
    }
    slot = area + index;
    if (slot > FIELD_SLOT) {
        if (player == BATTLE.player && area == BATTLE.slot)
            card = &gOv002_SavedBattleSlots[0].card;
        else
            card = &gOv002_SavedTargetSlot.card;
        return card->id;
    }
    return DUEL.players[player & 1].slots[slot].card.id;
}
