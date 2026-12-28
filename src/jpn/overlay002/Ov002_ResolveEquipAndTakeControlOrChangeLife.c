#include "../game/ov002_effect_steps.h"

extern int Ov002_FindFreeSpellZone(int player);
extern int Ov002_CanChangeControl(int player, int slot, int cardId);
extern int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect);
/* Attach the source slot's card to the target slot (link kind 10). */
extern void Ov002_QueueEquipLink(int player, int packedSource, int packedTarget);
extern void Ov002_QueueMoveSlot(u16 source, u16 destination);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_RequestChangeControl(int player, int slot);

/* In the Standby Phase, change life points. Otherwise move this card to a free Spell zone, attach
 * it to the target and, if the target is the opponent's, take control of it when that is allowed.
 * With no free zone, destroy this card. */
int Ov002_ResolveEquipAndTakeControlOrChangeLife(Ov002Effect *effect, Ov002Effect *previous) {
    int targetPlayer, targetSlot, freeZone;
    int target;

    if (effect->event == EVENT_STANDBY) {
        return Ov002_ResolveLifePointChanges(effect, previous);
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        target = Ov002_GetTargetSlot(effect, 0);
        targetPlayer = (u8)target;
        targetSlot = ((int)(u16)target >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, targetPlayer, targetSlot)) {
            freeZone = Ov002_FindFreeSpellZone(effect->player);
            if (freeZone >= 0) {
                u8 zone = freeZone;

                Ov002_QueueMoveSlot((u16)((u8)effect->player | ((u8)effect->slot << 8)),
                        (u16)((u8)effect->player | (zone << 8)));
                Ov002_QueueEquipLink(effect->player, (u16)((u8)effect->player | (zone << 8)),
                        (u16)((u8)targetPlayer | ((u8)targetSlot << 8)));
                if (targetPlayer != effect->player) {
                    if (Ov002_IsUnaffectedBySpell(targetPlayer, targetSlot,
                            targetPlayer != effect->player) == 0) {
                        if (Ov002_CanChangeControl(targetPlayer, targetSlot, effect->id)) {
                            Ov002_RequestChangeControl(targetPlayer, targetSlot);
                        }
                    }
                }
            } else {
                Ov002_DestroySlotByCardId(effect->player, effect->slot, 0, effect->id);
            }
        }
    }
    return 0;
}
