#include "../game/ov002_field.h"

extern int Card_GetFrame(int id);
extern int Ov002_IsEffectMonsterInSlot(int player, int slot);

/* Card frames 0 and 7 always count; a card with frame 8 only while it is not an Effect Monster
 * in this slot. */
int Ov002_IsNormalMonsterInSlot(int player, int slot) {
    int id = SLOT(player, slot).card.id;
    switch (Card_GetFrame(id)) {
    case 0:
    case 7:
        return 1;
    case 8:
        return Ov002_IsEffectMonsterInSlot(player, slot) == 0;
    default:
        return 0;
    }
}
