#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_ReturnSlotToDeck(Ov002Effect *effect, int player, int slot);
extern int Ov002_ReturnSlotToHand(Ov002Effect *effect, int player, int slot);

/* The first target goes to the deck, the second to the hand. */
int Ov002_ResolveReturnTargetToHandOrDeck(Ov002Effect *effect) {
    int target;
    int player, slot;

    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        target = Ov002_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            Ov002_ReturnSlotToDeck(effect, player, slot);
        }
    }
    if (Ov002_IsTargetStillThere(effect, 1, 0)) {
        target = Ov002_GetTargetSlot(effect, 1);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            Ov002_ReturnSlotToHand(effect, player, slot);
        }
    }
    return 0;
}
