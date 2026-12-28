#include "../game/ov002_effect_steps.h"

enum { OFFERED_CARDS = 5 };

extern char *Card_GetName(int id);
extern void Ov002_ShowOpponentSelection(int player, int selection);
extern void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_AddDeckCardToHand(int player, void *card);
extern void Ov002_SendDeckTopToGrave(int player, int count, int opposing);
extern void Ov002_QueueReorderDeckCardFromList(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_CanActivateWithFiveListableCards(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_RequestChoiceFromSuppliedCards(int player, int effectId, const u16 *cards,
        int count);

/* The player brings five cards to the top of the Deck. The other player picks one of them for the
 * player's hand. The remaining four are sent to the Graveyard, or removed from play if a rule says
 * so, and the Deck is shuffled. */
int Ov002_ResolvePainfulChoice(Ov002Effect *effect, Ov002Effect *previous) {
    u16 cards[OFFERED_CARDS];
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (!Ov002_CanActivateWithFiveListableCards(effect, previous)) {
            return 0;
        }
        Ov002_ShowPrompt(effect->player, 0x2b);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE + OFFERED_CARDS, effect->id, 0);
        return 0x7e;
    case 0x7e:
        Ov002_QueueReorderDeckCardFromList(effect->player);
        return 0x7d;
    case 0x7d:
        for (i = 0; i < OFFERED_CARDS; i++) {
            cards[i] = DUEL.players[effect->player & 1].deck[i].id;
        }
        Ov002_RequestChoiceFromSuppliedCards(1 - effect->player, effect->id, cards, OFFERED_CARDS);
        return 0x7c;
    case 0x7c:
        /* The reply is the ID of the picked card, then its copy. */
        Ov002_ShowOpponentSelection(effect->player, (int)Card_GetName(DUEL.replyValues[0]));
        return 0x7b;
    case 0x7b:
        Ov002_AddDeckCardToHand(effect->player, Ov002_GetCardWordByCopy(DUEL.replyValues[1]));
        return 0x7a;
    case 0x7a:
        Ov002_SendDeckTopToGrave(effect->player, OFFERED_CARDS - 1, 0);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(effect->player);
        return 0x63;
    }
    return 0;
}
