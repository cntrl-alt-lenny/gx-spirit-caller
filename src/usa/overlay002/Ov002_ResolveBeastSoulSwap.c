#include "../game/ov002_ai.h"
#include "../game/ov002_effect_steps.h"

extern int Ov002_IsTargetPicked(void);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_ReturnSlotToHand(Ov002Effect *effect, int player, int slot);
extern int Ov002_FindInHand(int player, u32 copy);
extern u32 Card_GetLevel(int id);
extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern int Ov002_GetOwnListableHandAction(int player, int area, int index);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* Returns the target to the hand, then summons a card of the hand. targetIndex keeps the copy
 * of the returned card, targets[2] its Level for the list of cards to choose from. */
int Ov002_ResolveBeastSoulSwap(Ov002Effect *effect, Ov002Effect *context) {
    int player, slot;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
            goto fail;
        }

        {
            int target = Ov002_GetTargetSlot(effect, 0);

            player = (u8)target;
            slot = (u8)((u16)target >> 8);
        }

        if (Ov002_EffectStillFitsSlot(effect, player, slot) == 0) {
            goto fail;
        }

        {
            Ov002CardWord *card = &DUEL.players[player & 1].slots[slot].card;

            EFFECTS.targetIndex = COPY_AT(card);
        }

        Ov002_ReturnSlotToHand(effect, player, slot);
        return 0x7f;

    fail:
        return 0;

    case 0x7f: {
        int handIndex = Ov002_FindInHand(effect->player, EFFECTS.targetIndex);

        if (handIndex < 0) {
            return 0;
        }
        effect->targets[2] = (u16)Card_GetLevel(DUEL.records[EFFECTS.targetIndex].id);
        if (Ov002_CanActivateSummonFromHandList(effect, context) != 0) {
            return 0x7d;
        }
        return 0;
    }

    case 0x7d:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(effect->player, effect->id, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_ShowPrompt(effect->player, MSG_SUMMON_FROM_HAND);
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        return 0x7c;

    case 0x7c:
        if (Ov002_IsTargetPicked() == 0) {
            return 0x7d;
        }
        Ov002_StartSpecialSummonAskPosition(effect->player,
                &DUEL.players[effect->player & 1].hand[DUEL.selectedIndex], 1, effect->id << 16);
        return 0;

    case 0x7e:
    default:
        return 0;
    }
}
