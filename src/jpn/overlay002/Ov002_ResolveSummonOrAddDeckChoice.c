#include "../game/ov002_effect_steps.h"

extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern int Ov002_AddDeckCardToHand(int player, void *card);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* The player picks a card of the deck, then may summon it. Else it goes to the hand. The computer
 * summons only WINGED_KURIBOH. */
int Ov002_ResolveSummonOrAddDeckChoice(Ov002Effect *effect, Ov002Effect *context) {
    int player = effect->player ^ effect->swapPlayer;
    Ov002CardWord *card;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_ListCards(player, effect->id, Ov002_GetCardListArgument(effect)) == 0) {
            Ov002_ShowPrompt(player, MSG_NOTHING_TO_ADD);
            return 0x78;
        } else {
            Ov002_ShowPrompt(player, MSG_LIST_TARGET);
            return 0x7e;
        }
    case 0x7e:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effect->id, Ov002_GetCardListArgument(effect));
        return 0x7d;
    case 0x7d:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) != 0 &&
                Ov002_CanSpecialSummonCard(player, Ov002_GetChosenListCard()->id) != 0) {
            if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = Ov002_GetChosenListCard()->id == WINGED_KURIBOH;
            } else {
                card = Ov002_GetChosenListCard();
                Ov002_AskYesNoAboutCard(MSG_ASK_SUMMON_NAMED,
                        Ov002_GetChosenListCard()->index * 2 + card->player);
            }
            return 0x7c;
        } else {
            DUEL.dialogResult = 0;
            return 0x7c;
        }
    case 0x7c:
        if (DUEL.dialogResult != 0) {
            Ov002_StartSpecialSummonAskPosition(player, Ov002_GetChosenListCard(), 1, (u32)effect->id << 16);
        } else {
            Ov002_AddDeckCardToHand(player, Ov002_GetChosenListCard());
        }
        return 0x64;
    case 0x78:
        Ov002_RequestShowOtherDeck(1 - player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
