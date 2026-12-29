#include "../game/ov002_battle.h"
#include "../game/ov002_slot_stats.h"

/* gOv002_Battle.savedSlots[0] and [1]. */
extern Ov002Slot gOv002_SavedBattleSlots[];
extern Ov002Slot gOv002_SavedTargetSlot[];

/* The copy number of the card at a place. For a field place (area + index) past the Field Spell
 * it is the card of one of the two saved battle slots. */
int Ov002_GetCardCopyAt(int player, int area, int index) {
    int slot;
    Ov002CardWord *card;

    switch (area) {
    case EXTRA_DECK:
        card = DUEL.players[player & 1].extra + index;
        return COPY_AT(card);
    case DECK:
        card = DUEL.players[player & 1].deck + index;
        return COPY_AT(card);
    case GRAVE:
        card = DUEL.players[player & 1].grave + index;
        return COPY_AT(card);
    case REMOVED:
        card = DUEL.players[player & 1].removed + index;
        return COPY_AT(card);
    case HAND:
        card = DUEL.players[player & 1].hand + index;
        return COPY_AT(card);
    }
    slot = area + index;
    if (slot > FIELD_SLOT) {
        if (player == gOv002_Battle.player && area == gOv002_Battle.slot) {
            card = &gOv002_SavedBattleSlots[0].card;
        } else {
            card = &gOv002_SavedTargetSlot[0].card;
        }
        return COPY_AT(card);
    }
    card = &DUEL.players[player & 1].slots[slot].card;
    return COPY_AT(card);
}
