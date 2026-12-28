#include "../game/ov002_duel.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect_steps.h"

extern int gOv002_PlayerTypes[];
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_CanDestroyOtherFaceUpSpellTrap(Ov002Effect *effect, int player, int slot);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_GetEffectOptionMessage(int id, int index);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_FindFreeMonsterZone(int player);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card,
        int faceUp, int sourceAndFlags);

/* targets[2] holds the chosen option plus one. */
int Ov002_ResolveMarkTargetDestroyOrSummon(Ov002Effect *effect, Ov002Effect *context) {
    int location;
    int targetPlayer, targetSlot;
    int flags;
    int first, second, third;

    location = Ov002_GetTargetSlot(effect, 0);
    targetPlayer = (u8)location;
    targetSlot = (u8)((u16)location >> 8);
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
            return 0;
        }
        if (Ov002_EffectStillFitsSlot(effect, targetPlayer, targetSlot) == 0) {
            return 0;
        }
        flags = 1;
        if (Ov002_CountSlotsWhere(effect,
                (Ov002SlotTest)Ov002_CanDestroyOtherFaceUpSpellTrap) != 0) {
            flags |= 2;
        }
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) != 0) {
            if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, 0x19ed) != 0) {
                flags |= 4;
            }
        }
        if (gOv002_PlayerTypes[effect->player] == 1) {
            if (flags & 4) {
                DUEL.dialogResult = 2;
            } else if (flags & 2) {
                DUEL.dialogResult = 1;
            } else {
                DUEL.dialogResult = 0;
            }
        } else {
            first = Ov002_GetEffectOptionMessage(effect->id, 0);
            second = Ov002_GetEffectOptionMessage(effect->id, 1);
            third = Ov002_GetEffectOptionMessage(effect->id, 2);
            Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT, first, second, third, 0, flags);
        }
        return 0x7f;
    case 0x7f:
        effect->targets[2] = DUEL.dialogResult + 1;
        Ov002_RequestShowSelection(1 - effect->player, effect->id, DUEL.dialogResult);
        return 0x7e;
    }
    switch (effect->targets[2]) {
    case 1:
        Ov002_TryAddSlotEffect(effect, targetPlayer, targetSlot, effect->id, 3, 0);
        return 0;
    case 2:
        switch (EFFECTS.resolveResult) {
        case 0x7e:
            Ov002_ShowPrompt(effect->player, 0x8e);
            Ov002_StartSlotSelection(effect->player, effect->id,
                    (int)Ov002_CanDestroyOtherFaceUpSpellTrap);
            return 0x7d;
        case 0x7d:
            if (Ov002_IsTargetPicked() == 0) {
                return 0x7e;
            }
            Ov002_DestroySlot(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            return 0;
        }
        return 0;
    case 3:
        switch (EFFECTS.resolveResult) {
        case 0x7e: {
            Ov002CardWord card = {0};
            card.id = 0x19ed;
            card.player = effect->player;
            EFFECTS.targetIndex = Ov002_FindFreeMonsterZone(effect->player);
            Ov002_StartSpecialSummonAskPosition(effect->player, &card, 1, (effect->id << 16) | 1);
            return 0x7d;
        }
        case 0x7d:
            Ov002_QueueAddSlotEffect(targetPlayer, targetSlot,
                    (u16)((u8)effect->player | ((u8)EFFECTS.targetIndex << 8)), 6, 0);
        }
        return 0;
    }
    return 0;
}
