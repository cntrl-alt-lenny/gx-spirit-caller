#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

int Ov002_ResolveSummonFilteredDeckChoice(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int filter;
    Ov002CardWord *chosen;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (effect->id == INSECT_IMITATION || effect->id == 0x1a98) {
            if (Ov002_GetCardListArgument(effect) == 0) {
                return 0;
            }
        }
        filter = Ov002_GetCardListArgument(effect);
        if (Ov002_ListCards(effect->player, effect->id, filter) == 0) {
            Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
            return 0x6e;
        } else {
            Ov002_ShowPrompt(effect->player, MSG_SUMMON_FROM_DECK);
            return 0x7f;
        }
    case 0x7f:
        filter = Ov002_GetCardListArgument(effect);
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, filter);
        return 0x7e;
    case 0x7e:
        chosen = Ov002_GetChosenListCard();
        Ov002_StartSpecialSummonAskPosition(effect->player, chosen, 1, effect->id << 16);
        return 0x64;
    case 0x6e:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
