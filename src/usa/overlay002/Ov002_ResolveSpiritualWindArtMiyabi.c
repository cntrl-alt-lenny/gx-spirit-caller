#include "../game/ov002_effect_steps.h"

/* Asks to move a slot's card to the deck, or to the Extra Deck if it is a Fusion. */
extern int Ov002_ReturnSlotToDeckBottom(Ov002Effect *effect, int player, int slot);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);

/* Asks for that move if the target is still there and still fits. */
int Ov002_ResolveSpiritualWindArtMiyabi(Ov002Effect *effect) {
    int target;
    int player, slot;

    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        target = Ov002_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            Ov002_ReturnSlotToDeckBottom(effect, player, slot);
        }
    }
    return 0;
}
