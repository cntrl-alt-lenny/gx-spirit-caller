#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Asks to send the slots in the mask to the grave as the player's Tributes; a card can be removed
 * from play instead. An empty effect of that player stands for the source. */
int Ov002_TributeOwnSlots(int player, int mask) {
    Ov002Effect effect = {0};
    effect.player = (u16)player;
    return Ov002_MoveSlotsByEffect(&effect, mask, GRAVE, 0x1000);
}
