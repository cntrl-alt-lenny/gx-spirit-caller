#include "game/card_ids.h"
#include "../game/ov002_field.h"
#include "../game/ov002_slot_stats.h"

/* Slot attribute mask. Elemental Mistress Doriado and Erikshieler, with their effect on
   and priority 0, also count as attributes 3 to 6. */
unsigned int Ov002_GetSlotAttributeMask(int player, int slot)
{
    int priority;
    int attribute = Ov002_GetSlotAttributeWithPriority(player, slot, &priority);
    if (priority == 0) {
        int id = Ov002_GetSlotCardId(player, slot);
        if (id == ELEMENTAL_MISTRESS_DORIADO || id == ELEMENTAL_HERO_ERIKSHIELER) {
            if (EFFECT_ACTIVE(SLOT(player, slot).faceUp, SLOT(player, slot).flags)) {
                return (1 << attribute) | 0x78;
            }
        }
    }
    return 1 << attribute;
}
