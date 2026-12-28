#include "../game/ov002_effect_steps.h"

extern int Card_GetDeckLimit(int id);
extern int Card_IsFusion(int id);
extern int Ov002_CountOwnedOnFieldAndInGrave(int player, int id);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int player, int copy, int opposingEffect);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_RequestShowOtherDeck(int player);

/* targets[1] keeps the id of the target. If the list is empty and the target is no Fusion Monster,
 * the other player sees the deck, unless the copies on the field and in the grave reach the deck
 * limit. */
int Ov002_ResolveNextToBeLost(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int value, player, slot;

        if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
            value = Ov002_GetTargetSlot(effect, 0);
            player = value & 0xff;
            slot = (((u16)value) >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                effect->targets[1] = Ov002_GetSlotCardId(player, slot);
                value = Ov002_GetCardListArgument(effect);
                if (Ov002_ListCards(effect->player, effect->id, value) == 0) {
                    if (Card_IsFusion(effect->targets[1]) != 0) {
                        return 0;
                    }
                    Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
                    return 0x78;
                } else {
                    Ov002_ShowPrompt(effect->player, MSG_SEND_TO_GRAVE);
                    return 0x7e;
                }
            }
        }
        return 0;
    }
    case 0x7e: {
        int filter = Ov002_GetCardListArgument(effect);

        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, filter);
        return 0x7d;
    }
    case 0x7d: {
        Ov002CardWord *chosen = Ov002_GetChosenListCard();
        Ov002CardWord *sameCard = Ov002_GetChosenListCard();

        Ov002_QueueRemoveFromPlayOrSendToGrave(effect->player,
                sameCard->index * 2 + chosen->player, 0);
        return 0x64;
    }
    case 0x78: {
        int count = Ov002_CountOwnedOnFieldAndInGrave(effect->player, effect->targets[1]);

        if (count < Card_GetDeckLimit(effect->targets[1])) {
            Ov002_RequestShowOtherDeck(1 - effect->player);
        }
        return 0x64;
    }
    case 0x64:
        if (Card_IsFusion(effect->targets[1]) == 0) {
            Ov002_QueueDeckShuffle(effect->player);
        }
        return 0;
    default:
        return 0;
    }
}
