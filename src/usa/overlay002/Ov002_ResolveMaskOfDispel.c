#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);

/* Links the target to this card, if this card is still in its slot. */
int Ov002_ResolveMaskOfDispel(Ov002Effect *effect) {
    u32 slot, player;

    slot = effect->slot;
    player = effect->player;
    if (effect->copy != COPY(DUEL.players[player & 1].slots[slot].card)) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        u32 target = Ov002_GetTargetSlot(effect, 0);
        int targetPlayer = target & 0xff;
        int targetSlot = ((u16)target >> 8) & 0xff;

        if (Ov002_EffectStillFitsSlot(effect, targetPlayer, targetSlot) != 0) {
            Ov002_QueueAddSlotEffect(targetPlayer, targetSlot,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), FIRST_LINK_KIND, 0);
            return 0;
        }
    }
    return 0;
}
