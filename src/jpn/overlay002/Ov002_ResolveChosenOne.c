#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern char *Card_GetName(int id);
extern int Card_IsMonster(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_ShowOpponentSelection(int player, int selection);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern void *Ov002_GetCardWordByCopy(int copy);
extern void Ov002_SendHandCardToGrave(int a, void *b, int c);
extern void Ov002_QueueShowTargetCopy(int player, int area, int copy);
extern int Ov002_CanActivateSummonOneWithTwoNonMonsters(Ov002Effect *effect, Ov002Effect *context);
extern int Ov002_GetHandActionByCardKind(int player, int area, int index);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern void Ov002_StartKind9CardSelection(int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestChoiceFromSuppliedCards(int player, int effectId, const u16 *cards,
        int count);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

/* Shuffle three hand indices. Take the first match for the ID the opponent returns.
 * Save copies before sending the others away. Summon the chosen monster or send
 * the chosen non-monster away too. */
int Ov002_ResolveChosenOne(Ov002Effect *effect, Ov002Effect *context) {
    char text[0x100];
    int i, index;
    u16 swap;
    Ov002CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (!Ov002_CanActivateSummonOneWithTwoNonMonsters(effect, context)) {
            return 0;
        }
        effect->choiceCount = 0;
        Ov002_ShowPrompt(effect->player, 0x49);
        Ov002_StartKind7LocalSelection(Ov002_GetHandActionByCardKind);
        return 0x7f;
    case 0x7f:
        if (!Ov002_IsTargetPicked()) {
            return 0x80;
        }
        index = TURN.selectedIndex;
        card = DUEL.players[effect->player & 1].hand;
        Ov002_QueueShowTargetCopy(
                effect->player, HAND, COPY(card[index]));
        effect->targets[effect->choiceCount] = index;
        effect->choiceCount++;
        return 0x7e;
    case 0x7e:
        Ov002_FormatDialogNumber(text, (const char *)0x4b, 2);
        Ov002_ShowPrompt(effect->player, (int)text);
        Ov002_StartKind7LocalSelection(Ov002_GetHandActionByCardKind);
        return 0x7d;
    case 0x7d:
        if (!Ov002_IsTargetPicked()) {
            return 0x7e;
        }
        index = TURN.selectedIndex;
        card = DUEL.players[effect->player & 1].hand;
        Ov002_QueueShowTargetCopy(
                effect->player, HAND, COPY(card[index]));
        effect->targets[effect->choiceCount] = index;
        effect->choiceCount++;
        return 0x7c;
    case 0x7c:
        Ov002_StartKind9CardSelection((int)Ov002_GetHandActionByCardKind);
        return 0x7b;
    case 0x7b:
        if (!Ov002_IsTargetPicked()) {
            return 0x7c;
        }
        index = TURN.selectedIndex;
        card = DUEL.players[effect->player & 1].hand;
        Ov002_QueueShowTargetCopy(
                effect->player, HAND, COPY(card[index]));
        effect->targets[effect->choiceCount] = index;
        effect->choiceCount++;
        return 0x7a;
    case 0x7a:
        for (i = 2; i > 0; i--) {
            index = Ov002_Random(i + 1);
            swap = effect->targets[index];
            effect->targets[index] = effect->targets[i];
            effect->targets[i] = swap;
        }
        Ov002_RequestChoiceFromSuppliedCards(1 - effect->player, effect->id, effect->targets, 3);
        return 0x79;
    case 0x79:
        card = (Ov002CardWord *)&DUEL.players[effect->player & 1];
        for (i = 0; i < 3; i++) {
            if (DUEL.replyValues[0] == ((Ov002Player *)card)->hand[effect->targets[i]].id) {
                EFFECTS.targetIndex = i;
                break;
            }
        }
        card = DUEL.players[effect->player & 1].hand;
        index = effect->targets[EFFECTS.targetIndex];
        Ov002_QueueShowTargetCopy(
                effect->player, HAND, COPY(card[index]));
        return 0x78;
    case 0x78:
        card = (Ov002CardWord *)&DUEL.players[effect->player & 1];
        Ov002_ShowOpponentSelection(effect->player,
                (int)Card_GetName(((Ov002Player *)card)->hand[effect->targets[EFFECTS.targetIndex]].id));
        return 0x77;
    case 0x77:
        for (i = 0; i < 3; i++) {
            card = DUEL.players[effect->player & 1].hand;
            index = effect->targets[i];
            effect->targets[i] = COPY(card[index]);
        }
        for (i = 0; i < 3; i++) {
            if (i == EFFECTS.targetIndex) {
                continue;
            }
            card = Ov002_GetCardWordByCopy(effect->targets[i]);
            Ov002_SendHandCardToGrave(effect->player, card, 0);
        }
        return 0x76;
    case 0x76:
        card = Ov002_GetCardWordByCopy(effect->targets[EFFECTS.targetIndex]);
        if (Card_IsMonster(card->id)) {
            Ov002_StartSpecialSummonAskPosition(effect->player, card, 1, 0);
        } else {
            Ov002_SendHandCardToGrave(effect->player, card, 0);
        }
        return 0;
    }
    return 0;
}
