#include "../game/ov002_effect_steps.h"

extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
extern int Ov002_CanChangeControl(int player, int slot, int cardId);
extern void Ov002_QueueSwapSlots(int player, u16 first, u16 second);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

/* targetIndex keeps the slot that the player of the card gives, dieAttempt the one that the other
 * player gives. */
int Ov002_ResolveCreatureSwap(Ov002Effect *effect, Ov002Effect *context) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        return Ov002_CanActivateEffect(effect, context) ? 0x7f : 0;
    case 0x7f:
        Ov002_RequestChooseEffectTarget(effect->player, effect->id, effect->player);
        return 0x7e;
    case 0x7e:
        EFFECTS.targetIndex = (DUEL.replyValues[0] >> 8) & 0xff;
        Ov002_RequestChooseEffectTarget(1 - effect->player, effect->id, effect->player);
        return 0x7d;
    case 0x7d:
        EFFECTS.dieAttempt = (DUEL.replyValues[0] >> 8) & 0xff;
        return 0x7c;
    case 0x7c:
        if (Ov002_IsSlotUnaffectedByEffect(effect, effect->player, EFFECTS.targetIndex)) {
            return 0;
        }
        if (!Ov002_CanChangeControl(effect->player, EFFECTS.targetIndex, effect->id)) {
            return 0;
        }
        if (Ov002_IsSlotUnaffectedByEffect(effect, 1 - effect->player, EFFECTS.dieAttempt)) {
            return 0;
        }
        if (!Ov002_CanChangeControl(1 - effect->player, EFFECTS.dieAttempt, effect->id)) {
            return 0;
        }
        Ov002_QueueAddSlotEffect(effect->player, EFFECTS.targetIndex, effect->id, 5,
                (u16)(1 - effect->player));
        Ov002_QueueAddSlotEffect(1 - effect->player, EFFECTS.dieAttempt, effect->id, 5,
                effect->player);
        Ov002_QueueSwapSlots(effect->player,
                (u16)((u8)effect->player | ((u8)EFFECTS.targetIndex << 8)),
                (u16)((u8)(1 - effect->player) | ((u8)EFFECTS.dieAttempt << 8)));
        return 0x7b;
    case 0x7b:
        Ov002_QueueSetSlotFlag(effect->player, EFFECTS.targetIndex, 21, 1);
        Ov002_QueueSetSlotFlag(1 - effect->player, EFFECTS.dieAttempt, 21, 1);
        return 0;
    default:
        return 0;
    }
}
