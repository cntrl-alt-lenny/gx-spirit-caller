#include "../game/ov002_effect_steps.h"

#define TYPE_SPELLCASTER 0x12       /* Inferred from the cards that ask for it. */

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

/* Add this card's effect to the target with value 1, and to the player's other face-up
 * Spellcasters in attack position with value 0. Ov002_TryAddSlotEffect skips immune monsters. */
int Ov002_ResolveMagiciansUnite(Ov002Effect *effect) {
    int targetPlayer, i, targetSlot;
    int target;
    Ov002Player *own;

    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov002_GetTargetSlot(effect, 0);
        targetPlayer = (u8)target;
        targetSlot = (u8)((int)(u16)target >> 8);
        if (Ov002_EffectStillFitsSlot(effect, targetPlayer, targetSlot) != 0) {
            Ov002_TryAddSlotEffect(effect, targetPlayer, targetSlot, effect->id, 2, 1);
            for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                if (i != targetSlot) {
                    own = &DUEL.players[effect->player & 1];
                    if (own->slots[i].card.id != 0 && own->slots[i].faceUp != 0 &&
                            own->slots[i].battlePosition == 0) {
                        if (Ov002_GetSlotType(effect->player, i) == TYPE_SPELLCASTER) {
                            Ov002_TryAddSlotEffect(effect, effect->player, i, effect->id, 2, 0);
                        }
                    }
                }
            }
        }
    }
    return 0;
}
