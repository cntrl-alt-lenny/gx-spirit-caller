#include "../game/ov002_battle.h"

/* gOv002_Battle.savedSlots[0] and [1]. */
extern Ov002Slot gOv002_SavedBattleSlots[];
extern Ov002Slot gOv002_SavedTargetSlot[];

/* The battle position of the card at a place: 0 off the field. For a field place (area + index)
 * past the Field Spell it is that of one of the two saved battle slots. */
int Ov002_GetBattlePositionAt(int player, int area, int index) {
    int slot;
    Ov002Slot *saved;

    switch (area) {
    case HAND:
    case EXTRA_DECK:
    case DECK:
    case GRAVE:
    case REMOVED:
        return 0;
    }
    slot = area + index;
    if (slot > FIELD_SLOT) {
        if (player == BATTLE.player && area == BATTLE.slot) {
            saved = gOv002_SavedBattleSlots;
        } else {
            saved = gOv002_SavedTargetSlot;
        }
        return saved->battlePosition;
    }
    return SLOT(player, slot).battlePosition;
}
