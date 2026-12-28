#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_GetSlotBaseAttack(int player, int slot);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

/* Deals half of the target's base ATK to the opponent, if it is still there and fits. The player is
 * marked either way, except on EVENT_USE_SPELL_TRAP_TABLE. */
int Ov002_ResolveMisfortune(Ov002Effect *effect) {
    int player, slot;
    int packed;

    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        packed = Ov002_GetTargetSlot(effect, 0);
        player = (u8)packed;
        packed = (u16)packed;
        slot = (u8)(packed >> 8);
        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            Ov002_DealEffectDamage(
                    effect, 1 - effect->player, Ov002_GetSlotBaseAttack(player, slot) / 2);
        }
    }
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
    }
    return 0;
}
