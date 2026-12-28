#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int IsValue12D3Or147E(int card);
extern unsigned int Card_GetType(int id);

/* Returns 2 if the discard cost can be paid and the previous link is a Trap, other than 0x12d3 and
 * 0x147e, whose only target is a face-up monster of type 1. Otherwise 1 for an effect of category 0
 * and 0 for the others. */
int Ov002_CanActivateTheDragonsBead(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateWithDiscardCost(effect, previous) && previous &&
            previous->targetCount == 1 && !IsValue12D3Or147E(previous->id) &&
            Card_GetType(previous->id) == CARD_TYPE_TRAP) {
        int target = Ov002_GetTargetSlot(previous, 0);
        int slot = (u8)((u16)target >> 8);
        int player = (u8)target;
        if (slot <= LAST_MONSTER_SLOT) {
            int faceUp = ACTIVE(PLAYER_OFFSET(player), slot);
            if (faceUp && Ov002_GetSlotType(player, slot) == 1) {
                return 2;
            }
        }
    }
    return effect->category == 0;
}
