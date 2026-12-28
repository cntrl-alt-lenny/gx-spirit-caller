#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

extern void Ov002_AddToDuelRecord(int id, int amount);
extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_FindFreeSpellZone(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_QueueLinkSlots(int player, u16 source, u16 target, int kind);
extern int Ov002_MoveSlotByEffect(Ov002Effect *effect, int player, int slot, int otherPlayer,
        int kind);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

/* targets[2] holds the chosen option. 1 or 3 moves the first target to a spell zone and
 * links it to the second; 2 Special Summons the first target. */
int Ov002_ResolveFormationUnion(Ov002Effect *effect) {
    int target, player, slot, otherPlayer, otherSlot;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        switch (effect->targets[2]) {
        case 1:
        case 3:
            if (Ov002_IsTargetStillThere(effect, 0, 0) != 0 &&
                    Ov002_IsTargetStillThere(effect, 1, 0) != 0) {
                target = Ov002_GetTargetSlot(effect, 0);
                player = (u8)target;
                slot = ((int)(u16)target >> 8) & 0xff;
                target = Ov002_GetTargetSlot(effect, 1);
                otherPlayer = (u8)target;
                otherSlot = ((int)(u16)target >> 8) & 0xff;
                /* the slot test reads the option: test each target under its own */
                effect->targets[2] = 1;
                if (Ov002_EffectStillFitsSlot(effect, player, slot) == 0) {
                    return 0;
                }
                effect->targets[2] = 3;
                if (Ov002_EffectStillFitsSlot(effect, otherPlayer, otherSlot) == 0) {
                    return 0;
                }
                /* from here these two chain fields keep a flag and the destination slot */
                EFFECTS.dieAttempt = Ov002_SlotHasEffect(player, slot, 0xfb6);
                EFFECTS.targetIndex = Ov002_FindFreeSpellZone(effect->player);
                if (EFFECTS.targetIndex >= 0) {
                    Ov002_MoveSlotByEffect(effect, player, slot, player, EFFECTS.targetIndex);
                    Ov002_QueueLinkSlots(effect->player,
                            (u16)((u8)player | ((u8)EFFECTS.targetIndex << 8)),
                            (u16)((u8)otherPlayer | ((u8)otherSlot << 8)), 11);
                    if (effect->player == DUEL_INFO.localPlayer) {
                        Ov002_AddToDuelRecord(0x30, 1);
                    }
                    return 0x7f;
                }
            }
            break;
        case 2:
            if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
                target = Ov002_GetTargetSlot(effect, 0);
                player = (u8)target;
                slot = ((int)(u16)target >> 8) & 0xff;
                if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                    EFFECTS.dieAttempt = Ov002_SlotHasEffect(player, slot, 0xfb6);
                    EFFECTS.targetIndex = Ov002_FindFreeMonsterZone(effect->player);
                    if (EFFECTS.targetIndex >= 0 && Ov002_CanSpecialSummon(effect->player) != 0) {
                        Ov002_StartSpecialSummon(effect->player,
                                &DUEL.players[player & 1].slots[slot].card, 1, 0, 0);
                        return 0x7f;
                    }
                }
            }
            break;
        }
        return 0;
    case 0x7f:
        if (EFFECTS.dieAttempt != 0) {
            Ov002_QueueAddSlotEffect(effect->player, EFFECTS.targetIndex, 0xfb6, 2, 0);
        }
        return 0;
    }
    return 0;
}
