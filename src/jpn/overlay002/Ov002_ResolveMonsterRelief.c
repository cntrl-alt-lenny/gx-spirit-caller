#include "../game/ov002_effect_steps.h"

extern int Ov002_ReturnSlotToHand(Ov002Effect *effect, int player, int slot);
extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_RequestChooseHandCard(int player, int effectId);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveMonsterRelief(Ov002Effect *effect, Ov002Effect *context) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            int player, slot;
            int pair = Ov002_GetTargetSlot(effect, 0);
            player = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
                EFFECTS.targetIndex = DUEL.players[player & 1].slots[slot].card.player;
                Ov002_ReturnSlotToHand(effect, player, slot);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        effect->swapPlayer = (u16)(effect->player != EFFECTS.targetIndex);
        {
            int result = Ov002_CanActivateSummonFromHandList(effect, context);
            effect->swapPlayer = 0;
            if (!result) return 0;
        }
        Ov002_RequestChooseHandCard(EFFECTS.targetIndex, effect->id);
        return 0x7e;
    case 0x7e:
        Ov002_StartSpecialSummonAskPosition(EFFECTS.targetIndex,
                &DUEL.players[EFFECTS.targetIndex & 1].hand[DUEL.replyValues[0]], 1,
                effect->id << 16);
        return 0;
    }
    return 0;
}
