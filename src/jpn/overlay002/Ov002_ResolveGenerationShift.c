#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect_steps.h"

extern int Card_GetDeckLimit(int id);
extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);
extern int Ov002_CountOwnedOnFieldAndInGrave(int player, int id);
extern int Ov002_AddDeckCardToHand(int player, void *card);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_TryDestroyFirstTarget(Ov002Effect *effect);
extern void Ov002_RequestShowOtherDeck(int player);

/* Destroys the target, then adds a card from the Deck; after a Fusion Monster or Token it only
 * destroys. targets[1] keeps the destroyed card's id. With no card to add, the Deck is shown
 * unless every allowed copy is on the field or in the Graveyard. */
int Ov002_ResolveGenerationShift(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int target, slot;
        u8 player;
        if (Ov002_TryDestroyFirstTarget(effect) == 0) {
            return 0;
        }
        target = Ov002_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = (((u16)target) >> 8) & 0xff;
        effect->targets[1] = DUEL.players[player & 1].slots[slot].card.id;
        if (Card_IsFusion(effect->targets[1]) != 0) {
            return 0;
        }
        if (Card_IsToken(effect->targets[1]) != 0) {
            return 0;
        }
        return 127;
    }
    case 127: {
        int filter = Ov002_GetCardListArgument(effect);
        if (Ov002_ListCards(effect->player, effect->id, filter) == 0) {
            Ov002_ShowPrompt(effect->player, MSG_NOTHING_TO_ADD);
            return 120;
        } else {
            Ov002_ShowPrompt(effect->player, MSG_ADD_FROM_DECK);
            return 126;
        }
    }
    case 126: {
        int filter = Ov002_GetCardListArgument(effect);
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, filter);
        return 125;
    }
    case 125: {
        Ov002CardWord *card = Ov002_GetChosenListCard();
        Ov002_AddDeckCardToHand(effect->player, card);
        return 100;
    }
    case 120: {
        int count = Ov002_CountOwnedOnFieldAndInGrave(effect->player, effect->targets[1]);
        if (count < Card_GetDeckLimit(effect->targets[1])) {
            Ov002_RequestShowOtherDeck(1 - effect->player);
        }
        return 100;
    }
    case 100:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    default:
        return 0;
    }
}
