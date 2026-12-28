#include "../game/ov002_effect_steps.h"

extern char *Card_GetName(int id);
extern int Ov002_AskYesNo(int text);
extern int Ov002_AskForCoinChoice(int text);
extern u32 Ov002_Random(u32 upperBound);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_AddDeckCardToHand(int player, void *card);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern void Ov002_TributeOwnSlot(int player, int slot);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int player, int amount);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_FitsDarkMagicianTribute(Ov002Effect *effect, int player, int slot);
extern int Ov002_ListCards(int player, int card, int filter);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);

/* A right call tries to destroy the other player's monsters. Then DARK_MAGICIAN may be tributed to
 * summon DARK_SAGE, which adds a card of the deck to the hand. A wrong call adds up the ATK of all
 * the player's own monsters, tries to destroy them and deals half the sum as damage, also for those
 * that stay. */
int Ov002_ResolveTimeWizard(Ov002Effect *effect) {
    char question[256], halfQuestion[256], prompt[256];
    int i, attack;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(effect->player, effect->slot, 1, DUEL.dialogResult);
        return 0x7e;
    case 0x7e:
        if (DUEL.replyValues[1]) {
            Ov002_DestroySlots(effect, 0x1f << ((1 - effect->player) * 16));
            if (Ov002_CountListableCards(effect->player, effect->id, 0) > 0 &&
                    Ov002_CanSpecialSummon(effect->player) &&
                    Ov002_CountSlotsWhere(effect, Ov002_FitsDarkMagicianTribute)) {
                return 0x78;
            }
        } else {
            attack = 0;
            for (i = 0; i < MONSTER_SLOTS; i++) {
                if (DUEL.players[effect->player & 1].slots[i].card.id) {
                    attack += Ov002_GetSlotAttack(effect->player, i);
                }
            }
            Ov002_DestroySlots(effect, 0x1f << (effect->player * 16));
            Ov002_DealEffectDamage(effect, effect->player, attack >> 1);
        }
        return 0xa;
    case 0x78:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 0;
        } else {
            Ov002_FormatText(halfQuestion, 0x39, Card_GetName(DARK_MAGICIAN));
            Ov002_FormatText(question, (int)halfQuestion, Card_GetName(DARK_SAGE));
            Ov002_AskYesNo((int)question);
        }
        return 0x77;
    case 0x77:
        if (DUEL.dialogResult == 0) {
            return 0xa;
        }
        Ov002_FormatText(prompt, MSG_CHOOSE_NAMED_TRIBUTE, Card_GetName(DARK_MAGICIAN));
        Ov002_ShowPrompt(effect->player, (int)prompt);
        Ov002_StartSlotSelection(effect->player, 1, (int)Ov002_FitsDarkMagicianTribute);
        return 0x6d;
    case 0x6d:
        if (Ov002_IsTargetPicked() == 0) {
            return 0x77;
        }
        Ov002_TributeOwnSlot(DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
        return 0x64;
    case 0x64:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        return 0x63;
    case 0x63:
        Ov002_StartSpecialSummonAskPosition(effect->player, Ov002_GetChosenListCard(), 1, 1);
        return 0x61;
    case 0x61:
        if (Ov002_ListCards(effect->player, DARK_SAGE, 0) <= 0) {
            return 0xa;
        }
        Ov002_ShowPrompt(effect->player, 0x3c);
        return 0x60;
    case 0x60:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, DARK_SAGE, 0);
        return 0x5f;
    case 0x5f:
        if (Ov002_AddDeckCardToHand(effect->player, Ov002_GetChosenListCard())) {
            Ov002_QueueDeckShuffle(effect->player);
        }
        return 0xa;
    }
    return 0;
}
