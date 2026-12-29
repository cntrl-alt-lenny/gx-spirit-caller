#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* Asks to send the slots in the mask to the grave as the player's Tributes; a card can be removed
 * from play instead. An empty effect of that player stands for the source. */
int Ov002_TributeOwnSlots(int player, int mask) {
    Ov002Effect effect = {0};
    effect.player = (u16)player;
    return Ov002_MoveSlotsByEffect(&effect, mask, GRAVE, 0x1000);
}
