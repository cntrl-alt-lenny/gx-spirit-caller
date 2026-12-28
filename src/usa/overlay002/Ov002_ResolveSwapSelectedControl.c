#include "../game/ov002_effect_steps.h"

extern int Ov002_CanChangeControl(int player, int slot, int cardId);
extern void Ov002_QueueSwapSlots(int player, u16 first, u16 second);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);

/* Swaps control of this monster and one the other player picks. targetIndex keeps the picked
 * slot. */
int Ov002_ResolveSwapSelectedControl(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        Ov002CardWord *card = &DUEL.players[effect->player & 1].slots[effect->slot].card;

        if (effect->copy != card->index * 2 + card->player) {
            return 0;
        }
        if (SLOT(effect->player, effect->slot).faceUp == 0) {
            return 0;
        }
        if (Ov002_CountFittingSlotsOf(effect, 1 - effect->player) == 0) {
            return 0;
        }
        Ov002_RequestChooseEffectTarget(1 - effect->player, effect->id, effect->player);
        return 0x7d;
    }
    case 0x7d:
        EFFECTS.targetIndex = (DUEL.replyValues[0] >> 8) & 0xff;
        return 0x7c;
    case 0x7c:
        if (Ov002_IsSlotUnaffectedByEffect(effect, effect->player, effect->slot) != 0) {
            return 0;
        }
        if (Ov002_CanChangeControl(effect->player, effect->slot, effect->id) == 0) {
            return 0;
        }
        if (Ov002_IsSlotUnaffectedByEffect(effect, 1 - effect->player, EFFECTS.targetIndex) != 0) {
            return 0;
        }
        if (Ov002_CanChangeControl(1 - effect->player, EFFECTS.targetIndex, effect->id) == 0) {
            return 0;
        }
        Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 5,
                (u16)(1 - effect->player));
        Ov002_QueueAddSlotEffect(1 - effect->player, EFFECTS.targetIndex, effect->id, 5,
                effect->player);
        Ov002_QueueSwapSlots(effect->player,
                (u16)((u8)effect->player | ((u8)effect->slot << 8)),
                (u16)((u8)(1 - effect->player) | ((u8)EFFECTS.targetIndex << 8)));
        return 0;
    default:
        return 0;
    }
}
