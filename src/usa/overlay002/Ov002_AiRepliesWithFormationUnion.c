#include "../game/ov002_ai.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern int Card_IsUnion(int id);

int Ov002_AiRepliesWithFormationUnion(Ov002Effect *effect, Ov002Effect *previous) {
    int slot;
    int id;

    if (!previous) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (previous->targetCount == 1) {
        int target = Ov002_GetTargetSlot(previous, 0);
        unsigned char targetSlot = (unsigned char)((unsigned short)target >> 8);
        if (targetSlot <= FIELD_SLOT) {
            int attached;
            target = Ov002_GetTargetSlot(previous, 0);
            slot = (unsigned char)((unsigned short)target >> 8);
            if ((target & 0xff) != effect->player) {
                return 0;
            }
            attached = Ov002_FindAttachedUnion(effect->player, slot, 0);
            if (attached != 0xffff && (attached & 0xff) == effect->player) {
                slot = (unsigned char)((unsigned short)attached >> 8);
            }
            id = DUEL.players[effect->player & 1].slots[slot].card.id;
            if (Card_IsUnion(id)) {
                if (slot >= FIRST_BACK_ROW) {
                    effect->targets[2] = 2;
                    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) &&
                            Ov002_EffectFitsSlot(effect, effect->player, slot)) {
                        return 1;
                    }
                } else {
                    effect->targets[2] = 1;
                    if (Ov002_FindFreeSpellZone(effect->player) >= 0 &&
                            Ov002_EffectFitsSlot(effect, effect->player, slot)) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
