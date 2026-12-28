#include "game/card_ids.h"
#include "../game/ov002_field.h"

extern int Ov002_GetSlotAttributeWithPriority(int player, int slot, int *serialOut);
extern int Ov002_GetSlotCardId(int player, int slot);

/* Returns the slot's attribute as a bit mask. Card 0x18c7 and Erikshieler, with their effect on
   and priority 0, also count as attributes 3 to 6. */
unsigned int Ov002_GetSlotAttributeMask(unsigned int player, unsigned int slot)
{
    int priority;
    int attribute = Ov002_GetSlotAttributeWithPriority(player, slot, &priority);
    if (priority == 0) {
        int id = Ov002_GetSlotCardId(player, slot);
        if (id == 0x18c7 || id == ELEMENTAL_HERO_ERIKSHIELER) {
            if (EFFECT_ACTIVE(SLOT(player, slot).faceUp, SLOT(player, slot).flags)) {
                return (1 << attribute) | 0x78;
            }
        }
    }
    return 1 << attribute;
}
