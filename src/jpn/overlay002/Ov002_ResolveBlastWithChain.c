#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueEquipLink(int player, int packedSource, int packedTarget);

/* Equips the target with this card. If it cannot, the card goes to the grave; nothing happens if
 * its slot no longer holds this copy. */
int Ov002_ResolveBlastWithChain(Ov002Effect *effect) {
    int target;
    Ov002Slot *slots = DUEL.players[effect->player & 1].slots;

    if (effect->copy != COPY(slots[effect->slot].card)) {
        return 0;
    }
    if (effect->effectNegated) {
        effect->sendToGrave = 1;
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        target = Ov002_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            Ov002_QueueEquipLink(effect->player,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), target & 0xffff);
            return 0;
        }
    }
    effect->sendToGrave = 1;
    return 0;
}
