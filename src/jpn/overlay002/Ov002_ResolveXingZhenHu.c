#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

/* Tries to link this card to each target that is still there and still fits (face down). */
int Ov002_ResolveXingZhenHu(Ov002Effect *effect) {
    int target;
    int i;
    Ov002Slot *slots = DUEL.players[effect->player & 1].slots;

    if (effect->copy != COPY(slots[effect->slot].card)) {
        return 0;
    }
    for (i = 0; i < effect->choiceCount; i++) {
        if (Ov002_IsTargetStillThere(effect, i, &target) != 0) {
            int player = target & 0xff;
            int slot = ((u16)target >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                Ov002_TryAddSlotEffect(effect, player, slot,
                        (u16)((u8)effect->player | ((u8)effect->slot << 8)), 0x16, 0);
            }
        }
    }
    return 0;
}
