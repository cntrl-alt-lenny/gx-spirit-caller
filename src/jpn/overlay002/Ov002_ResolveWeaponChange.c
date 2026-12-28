#include "../game/ov002_effect_steps.h"
#include "game/ov002_core.h"

enum { MAX_EFFECT_VALUE = 0xffff };

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);

/* Links this card to the target with the turn count as value, then stores the target's current DEF
 * and ATK, in that order, as two effects of kind 2 with parameter 1. */
int Ov002_ResolveWeaponChange(Ov002Effect *effect) {
    int target;
    Ov002CardStats stats;

    if (Ov002_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        int slot = (u8)((u16)target >> 8);

        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            int value;

            Ov002_ComputeCardStats(player, slot, &stats);
            Ov002_QueueAddSlotEffect(player, slot,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), 7, (u16)TURN.turnCount);
            value = stats.defense;
            if (value > MAX_EFFECT_VALUE) {
                value = MAX_EFFECT_VALUE;
            }
            Ov002_QueueAddSlotEffect(player, slot, effect->id, 0x12, (u16)value);
            value = stats.attack;
            if (value > MAX_EFFECT_VALUE) {
                value = MAX_EFFECT_VALUE;
            }
            Ov002_QueueAddSlotEffect(player, slot, effect->id, 0x12, (u16)value);
        }
    }
    return 0;
}
