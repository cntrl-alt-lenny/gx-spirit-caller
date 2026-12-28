#include "../game/ov002_field.h"

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_IsCardProhibited(int cardId, int copy);

/* The id of the card in a slot. A monster 0x1a74 stands for the card that its effect value names,
 * if it has one and that card is not prohibited. */
int Ov002_GetSlotCardIdBeforeAliases(int player, int slot) {
    int id = DUEL.players[player & 1].slots[slot].card.id;

    if (slot <= LAST_MONSTER_SLOT && id == 0x1a74) {
        id = Ov002_GetSlotEffectValue(player, slot, id);
        if (id == -1 || Ov002_IsCardProhibited(id, -1) != 0) {
            return 0x1a74;
        }
    }
    return id;
}
