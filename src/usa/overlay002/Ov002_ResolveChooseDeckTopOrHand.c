#include "../game/ov002_effect_steps.h"

extern int Ov002_AskYesNo(int text);
extern int Ov002_CountFaceUpCards(int cardId);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov002_AddDeckCardToHand(int player, void *card);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_QueueWait(int threshold);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);

int Ov002_ResolveChooseDeckTopOrHand(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
            return 120;
        } else {
            Ov002_ShowPrompt(effect->player, MSG_LIST_TARGET);
            return 127;
        }
    case 127:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        return 126;
    case 126:
        Ov002_RequestShowSelection(1 - effect->player, effect->id,
                Ov002_GetChosenListCard()->id);
        return 125;
    case 125:
        if (Ov002_CountFaceUpCards(NECROVALLEY)) {
            if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                TURN.dialogResult = 1;
            } else {
                Ov002_AskYesNo(MSG_ASK_ADD);
            }
        } else {
            TURN.dialogResult = 0;
        }
        return 124;
    case 124:
        if (TURN.dialogResult) {
            Ov002_AddDeckCardToHand(effect->player, Ov002_GetChosenListCard());
        } else {
            int playerBit;
            Ov002CardWord *card;
            Ov002_QueueDeckShuffle(effect->player);
            playerBit = effect->player ? DUEL_CMD_PLAYER_BIT : 0;
            card = Ov002_GetChosenListCard();
            Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_REORDER_DECK_CARD), DECK,
                    (u16)(Ov002_GetChosenListCard()->index * 2 + card->player), 0);
            Ov002_QueueFlipDeckTopDisplay(effect->player);
            Ov002_QueueWait(30);
            Ov002_QueueFlipDeckTopDisplay(effect->player);
            return 0;
        }
        return 100;
    case 120:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(effect->player);
        return 1;
    default:
        return 0;
    }
}
